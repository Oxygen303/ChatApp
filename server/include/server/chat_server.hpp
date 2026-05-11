#pragma once

#include <boost/asio.hpp>
#include <cstdint>
#include <memory>

namespace chat::server {

class ChatState;
class Router;

class ChatServer {
 public:
  ChatServer(boost::asio::io_context& io, std::uint16_t port);
  void start();

  ChatState& state();
  Router& router();

 private:
  boost::asio::io_context& io_;
  boost::asio::ip::tcp::acceptor acceptor_;

  std::shared_ptr<ChatState> state_;
  std::shared_ptr<Router> router_;

  void do_accept();
};

}  // namespace chat::server

