#include "chat/protocol.hpp"

#include <algorithm>
#include <cctype>
#include <string>

// Minimal JSON handling without external dependencies:
// - For this course project, we keep payloadJson as raw string and only parse the
//   top-level string fields we need in the Envelope.
// - Server and client both use Qt's JSON classes in their respective layers for
//   constructing payload objects. Shared layer stays dependency-free.
//
// IMPORTANT: This parser is intentionally strict and minimal. It expects a
// single JSON object and extracts a small set of string fields.

namespace chat::proto {
namespace {

bool is_ws(char c) {
  return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

std::string_view trim(std::string_view v) {
  while (!v.empty() && is_ws(v.front())) v.remove_prefix(1);
  while (!v.empty() && is_ws(v.back())) v.remove_suffix(1);
  return v;
}

// Extracts a top-level string property value for a key.
// Supports: {"key":"value", ...} with escaped quotes minimally handled.
std::optional<std::string> extract_top_level_string(std::string_view json, std::string_view key) {
  json = trim(json);
  if (json.size() < 2 || json.front() != '{' || json.back() != '}') return std::nullopt;

  const std::string needle = "\"" + std::string(key) + "\"";
  const auto pos = json.find(needle);
  if (pos == std::string_view::npos) return std::nullopt;

  auto i = pos + needle.size();
  // skip ws and ':'
  while (i < json.size() && is_ws(json[i])) ++i;
  if (i >= json.size() || json[i] != ':') return std::nullopt;
  ++i;
  while (i < json.size() && is_ws(json[i])) ++i;
  if (i >= json.size() || json[i] != '"') return std::nullopt;
  ++i;

  std::string out;
  out.reserve(32);
  bool escape = false;
  for (; i < json.size(); ++i) {
    const char c = json[i];
    if (escape) {
      out.push_back(c);
      escape = false;
      continue;
    }
    if (c == '\\') {
      escape = true;
      continue;
    }
    if (c == '"') {
      return out;
    }
    out.push_back(c);
  }
  return std::nullopt;
}

std::optional<std::string> extract_top_level_object_raw(std::string_view json, std::string_view key) {
  json = trim(json);
  if (json.size() < 2 || json.front() != '{' || json.back() != '}') return std::nullopt;
  const std::string needle = "\"" + std::string(key) + "\"";
  const auto pos = json.find(needle);
  if (pos == std::string_view::npos) return std::nullopt;
  auto i = pos + needle.size();
  while (i < json.size() && is_ws(json[i])) ++i;
  if (i >= json.size() || json[i] != ':') return std::nullopt;
  ++i;
  while (i < json.size() && is_ws(json[i])) ++i;
  if (i >= json.size() || json[i] != '{') return std::nullopt;

  const auto start = i;
  int depth = 0;
  bool in_string = false;
  bool escape = false;
  for (; i < json.size(); ++i) {
    const char c = json[i];
    if (in_string) {
      if (escape) {
        escape = false;
      } else if (c == '\\') {
        escape = true;
      } else if (c == '"') {
        in_string = false;
      }
      continue;
    }
    if (c == '"') {
      in_string = true;
      continue;
    }
    if (c == '{') ++depth;
    if (c == '}') {
      --depth;
      if (depth == 0) {
        const auto end = i;
        return std::string(json.substr(start, (end - start + 1)));
      }
    }
  }
  return std::nullopt;
}

}  // namespace

MessageType message_type_from_string(std::string_view s) {
  if (s == "hello") return MessageType::Hello;
  if (s == "login") return MessageType::Login;
  if (s == "login_ok") return MessageType::LoginOk;
  if (s == "login_error") return MessageType::LoginError;
  if (s == "user_list") return MessageType::UserList;
  if (s == "public_message") return MessageType::PublicMessage;
  if (s == "private_message") return MessageType::PrivateMessage;
  if (s == "group_create") return MessageType::GroupCreate;
  if (s == "group_join") return MessageType::GroupJoin;
  if (s == "group_leave") return MessageType::GroupLeave;
  if (s == "group_message") return MessageType::GroupMessage;
  if (s == "error") return MessageType::Error;
  return MessageType::Unknown;
}

std::string_view message_type_to_string(MessageType t) {
  switch (t) {
    case MessageType::Hello: return "hello";
    case MessageType::Login: return "login";
    case MessageType::LoginOk: return "login_ok";
    case MessageType::LoginError: return "login_error";
    case MessageType::UserList: return "user_list";
    case MessageType::PublicMessage: return "public_message";
    case MessageType::PrivateMessage: return "private_message";
    case MessageType::GroupCreate: return "group_create";
    case MessageType::GroupJoin: return "group_join";
    case MessageType::GroupLeave: return "group_leave";
    case MessageType::GroupMessage: return "group_message";
    case MessageType::Error: return "error";
    default: return "unknown";
  }
}

std::optional<Envelope> parse_envelope(std::string_view json) {
  json = trim(json);
  const auto typeStr = extract_top_level_string(json, "type");
  if (!typeStr) return std::nullopt;

  Envelope env;
  env.type = message_type_from_string(*typeStr);
  if (env.type == MessageType::Unknown) return std::nullopt;

  if (const auto v = extract_top_level_string(json, "requestId")) env.requestId = *v;
  if (const auto v = extract_top_level_string(json, "sender")) env.sender = *v;
  if (const auto v = extract_top_level_string(json, "target")) env.target = *v;
  if (const auto v = extract_top_level_string(json, "timestamp")) env.timestampIso = *v;
  if (const auto v = extract_top_level_object_raw(json, "payload")) env.payloadJson = *v;
  return env;
}

std::string to_json(const Envelope& env) {
  std::string s;
  s.reserve(256);
  s += "{";
  s += "\"type\":\"";
  s += std::string(message_type_to_string(env.type));
  s += "\"";

  if (!env.requestId.empty()) {
    s += ",\"requestId\":\"" + env.requestId + "\"";
  }
  if (!env.sender.empty()) {
    s += ",\"sender\":\"" + env.sender + "\"";
  }
  if (!env.target.empty()) {
    s += ",\"target\":\"" + env.target + "\"";
  }
  if (!env.timestampIso.empty()) {
    s += ",\"timestamp\":\"" + env.timestampIso + "\"";
  }
  s += ",\"payload\":";
  s += (env.payloadJson.empty() ? std::string("{}") : env.payloadJson);
  s += "}";
  return s;
}

std::string frame_ndjson(const std::string& json_object) {
  std::string out = json_object;
  out.push_back('\n');
  return out;
}

bool is_complete_frame(std::string_view buffer) {
  return buffer.find('\n') != std::string_view::npos;
}

}  // namespace chat::proto

