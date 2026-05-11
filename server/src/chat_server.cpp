#include "server/chat_server.hpp"

#include "server/router.hpp"
#include "server/session.hpp"
#include "server/state.hpp"

#include <boost/asio.hpp>
#include <iostream>

namespace chat::server {

ChatServer::ChatServer(boost::asio::io_context& io, std::uint16_t port)
    : io_(io),
      acceptor_(io_, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)),
      state_(std::make_shared<ChatState>()),
      router_(std::make_shared<Router>(*state_)) {}

void ChatServer::start() {
  do_accept();
}

ChatState& ChatServer::state() {
  return *state_;
}

Router& ChatServer::router() {
  return *router_;
}

void ChatServer::do_accept() {
  acceptor_.async_accept([this](const boost::system::error_code& ec, boost::asio::ip::tcp::socket socket) {
    if (!ec) {
      auto session = std::make_shared<Session>(std::move(socket), *router_);
      router_->on_connect(session);
      session->start();
    } else {
      std::cerr << "Accept error: " << ec.message() << "\n";
    }
    do_accept();
  });
}

}  // namespace chat::server

