#pragma once

#include "chat/protocol.hpp"

#include <boost/asio.hpp>
#include <deque>
#include <memory>
#include <string>

namespace chat::server {

class Router;

class Session : public std::enable_shared_from_this<Session> {
 public:
  Session(boost::asio::ip::tcp::socket socket, Router& router);

  void start();
  void stop();

  // Called by Router.
  void send(const chat::proto::Envelope& env);

  // Session identity set after login.
  std::string username() const;
  void set_username(std::string u);

 private:
  boost::asio::ip::tcp::socket socket_;
  Router& router_;

  std::string username_;
  boost::asio::streambuf readBuf_;
  std::deque<std::string> writeQueue_;
  bool stopped_{false};

  void do_read_line();
  void on_read_line(const boost::system::error_code& ec, std::size_t bytes);

  void do_write();
  void on_write(const boost::system::error_code& ec, std::size_t bytes);
};

}  // namespace chat::server

