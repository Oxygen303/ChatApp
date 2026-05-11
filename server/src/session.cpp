#include "server/session.hpp"

#include "server/router.hpp"

#include <boost/asio.hpp>
#include <iostream>

namespace chat::server {

Session::Session(boost::asio::ip::tcp::socket socket, Router& router)
    : socket_(std::move(socket)), router_(router) {}

void Session::start() {
  do_read_line();
}

void Session::stop() {
  if (stopped_) return;
  stopped_ = true;
  boost::system::error_code ignore;
  socket_.shutdown(boost::asio::ip::tcp::socket::shutdown_both, ignore);
  socket_.close(ignore);
}

std::string Session::username() const {
  return username_;
}

void Session::set_username(std::string u) {
  username_ = std::move(u);
}

void Session::send(const chat::proto::Envelope& env) {
  const auto json = chat::proto::to_json(env);
  const auto framed = chat::proto::frame_ndjson(json);
  const bool idle = writeQueue_.empty();
  writeQueue_.push_back(framed);
  if (idle) do_write();
}

void Session::do_read_line() {
  auto self = shared_from_this();
  boost::asio::async_read_until(
      socket_, readBuf_, '\n',
      [self](const boost::system::error_code& ec, std::size_t bytes) { self->on_read_line(ec, bytes); });
}

void Session::on_read_line(const boost::system::error_code& ec, std::size_t /*bytes*/) {
  if (ec) {
    router_.on_disconnect(shared_from_this());
    stop();
    return;
  }

  std::istream is(&readBuf_);
  std::string line;
  std::getline(is, line);

  if (line.empty()) {
    do_read_line();
    return;
  }

  const auto envOpt = chat::proto::parse_envelope(line);
  if (!envOpt) {
    chat::proto::Envelope err;
    err.type = chat::proto::MessageType::Error;
    err.timestampIso = "";
    err.payloadJson = "{\"message\":\"Invalid JSON envelope\"}";
    send(err);
    do_read_line();
    return;
  }

  router_.on_message(shared_from_this(), *envOpt);
  do_read_line();
}

void Session::do_write() {
  auto self = shared_from_this();
  boost::asio::async_write(
      socket_, boost::asio::buffer(writeQueue_.front()),
      [self](const boost::system::error_code& ec, std::size_t bytes) { self->on_write(ec, bytes); });
}

void Session::on_write(const boost::system::error_code& ec, std::size_t /*bytes*/) {
  if (ec) {
    router_.on_disconnect(shared_from_this());
    stop();
    return;
  }

  writeQueue_.pop_front();
  if (!writeQueue_.empty()) do_write();
}

}  // namespace chat::server

