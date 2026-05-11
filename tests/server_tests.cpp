#include <gtest/gtest.h>
#include "../server/server_logic.h"
#include "../server/server_state.h"

class ServerTest : public ::testing::Test {
protected:
    ServerLogic logic;
    ServerState state;
};

TEST_F(ServerTest, LoginTest) {
    std::string res = logic.processMessage("{\"type\":\"login\",\"sender\":\"Dido\"}", state, nullptr);
    EXPECT_TRUE(res.find("true") != std::string::npos);
}

TEST_F(ServerTest, UserTrackingTest) {
    logic.processMessage("{\"type\":\"login\",\"sender\":\"Dido\"}", state, nullptr);
    EXPECT_EQ(state.online_users.count("Dido"), 1);
}

TEST_F(ServerTest, ChatRoutingTest) {
    std::string res = logic.processMessage("{\"type\":\"chat\",\"sender\":\"Dido\",\"message\":\"Hi\"}", state, nullptr);
    EXPECT_EQ(res, ""); // Empty because it's a broadcast
}

TEST_F(ServerTest, InvalidTypeTest) {
    std::string res = logic.processMessage("{\"type\":\"unknown\"}", state, nullptr);
    EXPECT_TRUE(res.find("error") != std::string::npos);
}

TEST_F(ServerTest, LogoutLogicTest) {
    // Basic verification that processing a message doesn't crash state
    EXPECT_NO_THROW(logic.processMessage("{}", state, nullptr));
}
