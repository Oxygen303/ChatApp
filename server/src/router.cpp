#include "server/router.hpp"

#include "chat/time.hpp"
#include "server/session.hpp"
#include "server/state.hpp"

#include <sstream>

namespace chat::server {
namespace {

std::string json_escape(const std::string& s) {
  std::string out;
  out.reserve(s.size() + 8);
  for (char c : s) {
    if (c == '\\' || c == '"') {
      out.push_back('\\');
      out.push_back(c);
    } else if (c == '\n') {
      out += "\\n";
    } else if (c == '\r') {
      out += "\\r";
    } else if (c == '\t') {
      out += "\\t";
    } else {
      out.push_back(c);
    }
  }
  return out;
}

std::optional<std::string> extract_payload_string(const chat::proto::Envelope& env, std::string_view key) {
  // env.payloadJson is a raw JSON object string. We use the shared minimal extractor by
  // wrapping it into a fake envelope JSON and re-parsing is too expensive; instead, we
  // do a minimal key lookup for "key":"value" inside payload.
  const std::string needle = "\"" + std::string(key) + "\"";
  const auto pos = env.payloadJson.find(needle);
  if (pos == std::string::npos) return std::nullopt;
  auto i = pos + needle.size();
  auto is_ws = [](char c) { return c == ' ' || c == '\n' || c == '\r' || c == '\t'; };
  while (i < env.payloadJson.size() && is_ws(env.payloadJson[i])) ++i;
  if (i >= env.payloadJson.size() || env.payloadJson[i] != ':') return std::nullopt;
  ++i;
  while (i < env.payloadJson.size() && is_ws(env.payloadJson[i])) ++i;
  if (i >= env.payloadJson.size() || env.payloadJson[i] != '"') return std::nullopt;
  ++i;
  std::string out;
  bool escape = false;
  for (; i < env.payloadJson.size(); ++i) {
    const char c = env.payloadJson[i];
    if (escape) {
      out.push_back(c);
      escape = false;
      continue;
    }
    if (c == '\\') {
      escape = true;
      continue;
    }
    if (c == '"') return out;
    out.push_back(c);
  }
  return std::nullopt;
}

}  // namespace

Router::Router(ChatState& state) : state_(state) {}

void Router::on_connect(std::shared_ptr<Session> /*session*/) {
  // no-op; wait for login
}

void Router::on_disconnect(std::shared_ptr<Session> session) {
  const auto user = session->username();
  if (!user.empty()) {
    state_.logout(user);
    broadcast_user_list();
  }
}

void Router::send_error(std::shared_ptr<Session> session, std::string_view requestId, std::string_view message) {
  chat::proto::Envelope env;
  env.type = chat::proto::MessageType::Error;
  env.requestId = std::string(requestId);
  env.timestampIso = chat::now_iso_utc();
  env.payloadJson = std::string("{\"message\":\"") + json_escape(std::string(message)) + "\"}";
  session->send(env);
}

void Router::broadcast_user_list() {
  const auto users = state_.online_users();
  std::ostringstream arr;
  arr << "{\"users\":[";
  for (std::size_t i = 0; i < users.size(); ++i) {
    if (i) arr << ",";
    arr << "\"" << json_escape(users[i]) << "\"";
  }
  arr << "]}";

  chat::proto::Envelope env;
  env.type = chat::proto::MessageType::UserList;
  env.timestampIso = chat::now_iso_utc();
  env.payloadJson = arr.str();

  for (const auto& u : users) {
    if (auto s = state_.session_for_user(u)) s->send(env);
  }
}

void Router::on_message(std::shared_ptr<Session> session, const chat::proto::Envelope& env) {
  if (env.type == chat::proto::MessageType::Login) {
    const auto usernameOpt = extract_payload_string(env, "username");
    if (!usernameOpt) {
      chat::proto::Envelope reply;
      reply.type = chat::proto::MessageType::LoginError;
      reply.requestId = env.requestId;
      reply.timestampIso = chat::now_iso_utc();
      reply.payloadJson = "{\"message\":\"Missing username\"}";
      session->send(reply);
      return;
    }

    if (!state_.login(*usernameOpt, session)) {
      chat::proto::Envelope reply;
      reply.type = chat::proto::MessageType::LoginError;
      reply.requestId = env.requestId;
      reply.timestampIso = chat::now_iso_utc();
      reply.payloadJson = "{\"message\":\"Username invalid or already taken\"}";
      session->send(reply);
      return;
    }

    session->set_username(*usernameOpt);
    chat::proto::Envelope reply;
    reply.type = chat::proto::MessageType::LoginOk;
    reply.requestId = env.requestId;
    reply.timestampIso = chat::now_iso_utc();
    reply.payloadJson = "{\"username\":\"" + json_escape(*usernameOpt) + "\"}";
    session->send(reply);

    broadcast_user_list();
    return;
  }

  if (session->username().empty()) {
    send_error(session, env.requestId, "Must login first");
    return;
  }

  if (env.type == chat::proto::MessageType::PublicMessage) {
    const auto textOpt = extract_payload_string(env, "text");
    if (!textOpt) {
      send_error(session, env.requestId, "Missing message text");
      return;
    }

    chat::proto::Envelope out = env;
    out.sender = session->username();
    out.timestampIso = chat::now_iso_utc();
    out.payloadJson = "{\"text\":\"" + json_escape(*textOpt) + "\"}";

    state_.persist_public_message(out.sender, *textOpt, out.timestampIso);

    for (const auto& u : state_.online_users()) {
      if (auto s = state_.session_for_user(u)) s->send(out);
    }
    return;
  }

  if (env.type == chat::proto::MessageType::PrivateMessage) {
    const auto textOpt = extract_payload_string(env, "text");
    if (!textOpt || env.target.empty()) {
      send_error(session, env.requestId, "Private message requires target and text");
      return;
    }
    auto targetSession = state_.session_for_user(env.target);
    if (!targetSession) {
      send_error(session, env.requestId, "Target user is offline");
      return;
    }

    chat::proto::Envelope out = env;
    out.sender = session->username();
    out.timestampIso = chat::now_iso_utc();
    out.payloadJson = "{\"text\":\"" + json_escape(*textOpt) + "\"}";

    state_.persist_private_message(out.sender, env.target, *textOpt, out.timestampIso);

    targetSession->send(out);
    session->send(out);  // echo to sender for UI consistency
    return;
  }

  if (env.type == chat::proto::MessageType::GroupCreate) {
    if (env.target.empty()) {
      send_error(session, env.requestId, "Group create requires target=groupName");
      return;
    }
    if (!state_.create_group(env.target)) {
      send_error(session, env.requestId, "Group name invalid or already exists");
      return;
    }
    state_.join_group(env.target, session->username());
    chat::proto::Envelope ok;
    ok.type = chat::proto::MessageType::GroupCreate;
    ok.requestId = env.requestId;
    ok.sender = "server";
    ok.target = env.target;
    ok.timestampIso = chat::now_iso_utc();
    ok.payloadJson = "{\"status\":\"created\"}";
    session->send(ok);
    return;
  }

  if (env.type == chat::proto::MessageType::GroupJoin) {
    if (env.target.empty()) {
      send_error(session, env.requestId, "Group join requires target=groupName");
      return;
    }
    if (!state_.join_group(env.target, session->username())) {
      send_error(session, env.requestId, "Group does not exist");
      return;
    }
    chat::proto::Envelope ok;
    ok.type = chat::proto::MessageType::GroupJoin;
    ok.requestId = env.requestId;
    ok.sender = "server";
    ok.target = env.target;
    ok.timestampIso = chat::now_iso_utc();
    ok.payloadJson = "{\"status\":\"joined\"}";
    session->send(ok);
    return;
  }

  if (env.type == chat::proto::MessageType::GroupLeave) {
    if (env.target.empty()) {
      send_error(session, env.requestId, "Group leave requires target=groupName");
      return;
    }
    state_.leave_group(env.target, session->username());
    chat::proto::Envelope ok;
    ok.type = chat::proto::MessageType::GroupLeave;
    ok.requestId = env.requestId;
    ok.sender = "server";
    ok.target = env.target;
    ok.timestampIso = chat::now_iso_utc();
    ok.payloadJson = "{\"status\":\"left\"}";
    session->send(ok);
    return;
  }

  if (env.type == chat::proto::MessageType::GroupMessage) {
    const auto textOpt = extract_payload_string(env, "text");
    if (!textOpt || env.target.empty()) {
      send_error(session, env.requestId, "Group message requires target=groupName and text");
      return;
    }
    const auto members = state_.members_of_group(env.target);
    if (std::find(members.begin(), members.end(), session->username()) == members.end()) {
      send_error(session, env.requestId, "You are not a member of this group");
      return;
    }

    chat::proto::Envelope out = env;
    out.sender = session->username();
    out.timestampIso = chat::now_iso_utc();
    out.payloadJson = "{\"text\":\"" + json_escape(*textOpt) + "\"}";

    state_.persist_group_message(out.sender, env.target, *textOpt, out.timestampIso);

    for (const auto& u : members) {
      if (auto s = state_.session_for_user(u)) s->send(out);
    }
    return;
  }

  send_error(session, env.requestId, "Unsupported message type");
}

}  // namespace chat::server

