#include "chat/protocol.hpp"

#include <gtest/gtest.h>

TEST(Protocol, ParsesTypeAndOptionalFields) {
  const std::string json =
      R"({"type":"public_message","requestId":"r1","sender":"alice","target":"","timestamp":"2026-01-01T00:00:00Z","payload":{"text":"hi"}})";
  auto envOpt = chat::proto::parse_envelope(json);
  ASSERT_TRUE(envOpt.has_value());
  EXPECT_EQ(envOpt->type, chat::proto::MessageType::PublicMessage);
  EXPECT_EQ(envOpt->requestId, "r1");
  EXPECT_EQ(envOpt->sender, "alice");
  EXPECT_EQ(envOpt->timestampIso, "2026-01-01T00:00:00Z");
  EXPECT_EQ(envOpt->payloadJson, R"({"text":"hi"})");
}

TEST(Protocol, RejectsUnknownType) {
  const std::string json = R"({"type":"nope","payload":{}})";
  auto envOpt = chat::proto::parse_envelope(json);
  EXPECT_FALSE(envOpt.has_value());
}

TEST(Protocol, SerializesToNdjsonFrame) {
  chat::proto::Envelope env;
  env.type = chat::proto::MessageType::Login;
  env.requestId = "abc";
  env.payloadJson = R"({"username":"bob"})";
  const auto json = chat::proto::to_json(env);
  const auto framed = chat::proto::frame_ndjson(json);
  ASSERT_FALSE(framed.empty());
  EXPECT_EQ(framed.back(), '\n');
  EXPECT_NE(framed.find("\"type\":\"login\""), std::string::npos);
}

