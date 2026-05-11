#include "server/state.hpp"

#include "server/session.hpp"

#include <algorithm>

namespace chat::server {

ChatState::ChatState() = default;

void ChatState::set_persistence(std::shared_ptr<Persistence> p) {
  persistence_ = std::move(p);
}

bool ChatState::can_login(std::string_view username) const {
  if (username.empty()) return false;
  if (username.size() > 24) return false;
  // simple policy: alnum + underscore
  for (char c : username) {
    const bool ok = (c == '_') || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    if (!ok) return false;
  }
  return sessionsByUser_.find(std::string(username)) == sessionsByUser_.end();
}

bool ChatState::login(const std::string& username, std::shared_ptr<Session> session) {
  if (!can_login(username)) return false;
  sessionsByUser_[username] = std::move(session);
  return true;
}

void ChatState::logout(const std::string& username) {
  sessionsByUser_.erase(username);
  for (auto& [_, g] : groups_) g.members.erase(username);
}

std::vector<std::string> ChatState::online_users() const {
  std::vector<std::string> users;
  users.reserve(sessionsByUser_.size());
  for (const auto& [u, _] : sessionsByUser_) users.push_back(u);
  std::sort(users.begin(), users.end());
  return users;
}

std::shared_ptr<Session> ChatState::session_for_user(const std::string& username) const {
  const auto it = sessionsByUser_.find(username);
  if (it == sessionsByUser_.end()) return nullptr;
  return it->second;
}

bool ChatState::create_group(const std::string& groupName) {
  if (groupName.empty() || groupName.size() > 24) return false;
  if (groups_.find(groupName) != groups_.end()) return false;
  groups_.emplace(groupName, GroupInfo{groupName, {}});
  return true;
}

bool ChatState::join_group(const std::string& groupName, const std::string& username) {
  auto it = groups_.find(groupName);
  if (it == groups_.end()) return false;
  it->second.members.insert(username);
  return true;
}

void ChatState::leave_group(const std::string& groupName, const std::string& username) {
  auto it = groups_.find(groupName);
  if (it == groups_.end()) return;
  it->second.members.erase(username);
}

std::vector<std::string> ChatState::groups_for_user(const std::string& username) const {
  std::vector<std::string> out;
  for (const auto& [name, g] : groups_) {
    if (g.members.count(username) != 0U) out.push_back(name);
  }
  std::sort(out.begin(), out.end());
  return out;
}

std::vector<std::string> ChatState::all_groups() const {
  std::vector<std::string> out;
  out.reserve(groups_.size());
  for (const auto& [name, _] : groups_) out.push_back(name);
  std::sort(out.begin(), out.end());
  return out;
}

std::vector<std::string> ChatState::members_of_group(const std::string& groupName) const {
  const auto it = groups_.find(groupName);
  if (it == groups_.end()) return {};
  std::vector<std::string> out;
  out.reserve(it->second.members.size());
  for (const auto& u : it->second.members) out.push_back(u);
  std::sort(out.begin(), out.end());
  return out;
}

void ChatState::persist_public_message(const std::string& sender, const std::string& text, const std::string& timestampIso) {
  if (persistence_) persistence_->add_public_message(sender, text, timestampIso);
}

void ChatState::persist_private_message(const std::string& sender, const std::string& target, const std::string& text, const std::string& timestampIso) {
  if (persistence_) persistence_->add_private_message(sender, target, text, timestampIso);
}

void ChatState::persist_group_message(const std::string& sender, const std::string& group, const std::string& text, const std::string& timestampIso) {
  if (persistence_) persistence_->add_group_message(sender, group, text, timestampIso);
}

}  // namespace chat::server

