#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "../client/json/message_manager.h"

class ClientTest : public ::testing::Test {
protected:
    MessageManager msgManager;
};

TEST_F(ClientTest, CreatesCorrectLoginJson) {
    QString result = msgManager.createLoginMessage("Dido", "password123");
    EXPECT_TRUE(result.contains("\"type\":\"login\""));
    EXPECT_TRUE(result.contains("\"sender\":\"Dido\""));
}

TEST_F(ClientTest, CreatesCorrectChatMessage) {
    QString sender = "Dido";
    QString message = "Hello Server";
    QString result = msgManager.createChatMessage(sender, message);
    QString lowerResult = result.toLower();
    EXPECT_TRUE(lowerResult.contains("chat"));
    EXPECT_TRUE(result.contains(sender));
    EXPECT_TRUE(result.contains(message));
}

TEST_F(ClientTest, ParsesIncomingLoginResponseSuccess) {
    QString fakeServerResponse = "{\"type\":\"login_res\",\"success\":true,\"message\":\"Welcome\"}";
    
    bool success = msgManager.isLoginSuccessful(fakeServerResponse);
    EXPECT_TRUE(success);
}

TEST_F(ClientTest, HandlesFailedLoginResponse) {
    QString fakeServerResponse = "{\"type\":\"login_res\",\"success\":false}";
    
    bool success = msgManager.isLoginSuccessful(fakeServerResponse);
    EXPECT_FALSE(success);
}

TEST_F(ClientTest, ExtractsMessageTextFromRawJson) {
    QString incoming = "{\"type\":\"chat\",\"sender\":\"Server\",\"message\":\"Test Message\"}";
    QString extracted = msgManager.getMessageText(incoming);
    
    EXPECT_EQ(extracted, "Test Message");
}
