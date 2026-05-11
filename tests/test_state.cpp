#include "server/state.hpp"

#include <gtest/gtest.h>

namespace {
struct DummySession : public std::enable_shared_from_this<DummySession> {};
}  // namespace

TEST(ServerState, LoginPolicy) {
  chat::server::ChatState s;
  EXPECT_FALSE(s.can_login(""));
  EXPECT_FALSE(s.can_login("has space"));
  EXPECT_TRUE(s.can_login("alice_1"));
}

TEST(ServerState, LoginTracksOnlineUsers) {
  chat::server::ChatState s;
  auto fake = std::shared_ptr<chat::server::Session>();  // nullptr okay: only stored
  EXPECT_TRUE(s.login("alice", fake));
  EXPECT_FALSE(s.can_login("alice"));
  const auto users = s.online_users();
  ASSERT_EQ(users.size(), 1u);
  EXPECT_EQ(users[0], "alice");
  s.logout("alice");
  EXPECT_TRUE(s.can_login("alice"));
}

TEST(ServerState, GroupsCreateJoinLeave) {
  chat::server::ChatState s;
  EXPECT_TRUE(s.create_group("team"));
  EXPECT_FALSE(s.create_group("team"));
  EXPECT_TRUE(s.join_group("team", "alice"));
  EXPECT_TRUE(s.join_group("team", "bob"));
  auto members = s.members_of_group("team");
  ASSERT_EQ(members.size(), 2u);
  s.leave_group("team", "bob");
  members = s.members_of_group("team");
  ASSERT_EQ(members.size(), 1u);
  EXPECT_EQ(members[0], "alice");
}

