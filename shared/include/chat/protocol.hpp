#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace chat::proto {

// Newline-delimited JSON framing (NDJSON).
// Each payload is a single JSON object with a required "type".
//
// Example:
// {"type":"login","requestId":"...","payload":{"username":"alice"}}\n

enum class MessageType : std::uint8_t {
  Unknown = 0,
  Hello,
  Login,
  LoginOk,
  LoginError,
  UserList,
  PublicMessage,
  PrivateMessage,
  GroupCreate,
  GroupJoin,
  GroupLeave,
  GroupMessage,
  Error
};

struct Envelope {
  MessageType type{MessageType::Unknown};
  std::string requestId;     // client-generated; may be empty
  std::string sender;        // server-filled for incoming messages
  std::string target;        // user or group name for directed messages
  std::string timestampIso;  // server time in ISO-8601
  std::string payloadJson;   // raw JSON object string (no framing)
};

// Parses a single JSON object string into Envelope (no trailing '\n').
// Returns nullopt on invalid JSON or missing/invalid "type".
std::optional<Envelope> parse_envelope(std::string_view json);

// Serializes an Envelope into a JSON object string (no trailing '\n').
std::string to_json(const Envelope& env);

// Converts between enum and wire string.
MessageType message_type_from_string(std::string_view s);
std::string_view message_type_to_string(MessageType t);

// NDJSON helpers
std::string frame_ndjson(const std::string& json_object);
bool is_complete_frame(std::string_view buffer);

}  // namespace chat::proto

