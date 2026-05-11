#pragma once

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace chat::server {

class Session;
class Persistence;

struct UserInfo {
  std::string username;
};

struct GroupInfo {
  std::string name;
  std::unordered_set<std::string> members;  // usernames
};

class ChatState {
 public:
  ChatState();

  void set_persistence(std::shared_ptr<Persistence> p);

  // Users
  bool can_login(std::string_view username) const;
  bool login(const std::string& username, std::shared_ptr<Session> session);
  void logout(const std::string& username);
  std::vector<std::string> online_users() const;
  std::shared_ptr<Session> session_for_user(const std::string& username) const;

  // Groups
  bool create_group(const std::string& groupName);
  bool join_group(const std::string& groupName, const std::string& username);
  void leave_group(const std::string& groupName, const std::string& username);
  std::vector<std::string> groups_for_user(const std::string& username) const;
  std::vector<std::string> all_groups() const;
  std::vector<std::string> members_of_group(const std::string& groupName) const;

  // Persistence (bonus)
  void persist_public_message(const std::string& sender, const std::string& text, const std::string& timestampIso);
  void persist_private_message(const std::string& sender, const std::string& target, const std::string& text, const std::string& timestampIso);
  void persist_group_message(const std::string& sender, const std::string& group, const std::string& text, const std::string& timestampIso);

 private:
  std::unordered_map<std::string, std::shared_ptr<Session>> sessionsByUser_;
  std::unordered_map<std::string, GroupInfo> groups_;

  std::shared_ptr<Persistence> persistence_;
};

// Bonus persistence interface (kept separate from Asio code to stay unit-testable).
class Persistence {
 public:
  virtual ~Persistence() = default;
  virtual void init() = 0;
  virtual void add_public_message(const std::string& sender, const std::string& text, const std::string& timestampIso) = 0;
  virtual void add_private_message(const std::string& sender, const std::string& target, const std::string& text, const std::string& timestampIso) = 0;
  virtual void add_group_message(const std::string& sender, const std::string& group, const std::string& text, const std::string& timestampIso) = 0;
};

}  // namespace chat::server

