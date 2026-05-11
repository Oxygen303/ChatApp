#pragma once

#include "chat/protocol.hpp"

#include <memory>
#include <string>

namespace chat::server {

class ChatState;
class Session;

class Router {
 public:
  explicit Router(ChatState& state);

  void on_connect(std::shared_ptr<Session> session);
  void on_disconnect(std::shared_ptr<Session> session);
  void on_message(std::shared_ptr<Session> session, const chat::proto::Envelope& env);

 private:
  ChatState& state_;

  void send_error(std::shared_ptr<Session> session, std::string_view requestId, std::string_view message);
  void broadcast_user_list();
};

}  // namespace chat::server

