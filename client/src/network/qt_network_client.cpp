#include "client/network/qt_network_client.hpp"

namespace chat::client {

QtNetworkClient::QtNetworkClient(QObject* parent) : INetworkClient(parent) {
  connect(&socket_, &QTcpSocket::connected, this, &QtNetworkClient::on_connected);
  connect(&socket_, &QTcpSocket::disconnected, this, &QtNetworkClient::on_disconnected);
  connect(&socket_, &QTcpSocket::readyRead, this, &QtNetworkClient::on_ready_read);
  connect(&socket_, &QTcpSocket::errorOccurred, this, &QtNetworkClient::on_error);
}

void QtNetworkClient::connect_to_server(const QString& host, int port) {
  buffer_.clear();
  socket_.connectToHost(host, static_cast<quint16>(port));
}

void QtNetworkClient::disconnect_from_server() {
  socket_.disconnectFromHost();
}

void QtNetworkClient::send_json_object(const QString& jsonObject) {
  if (socket_.state() != QAbstractSocket::ConnectedState) return;
  const auto bytes = jsonObject.toUtf8() + '\n';
  socket_.write(bytes);
}

void QtNetworkClient::on_connected() {
  emit connected();
}

void QtNetworkClient::on_disconnected() {
  emit disconnected();
}

void QtNetworkClient::on_error(QAbstractSocket::SocketError) {
  emit connection_error(socket_.errorString());
}

void QtNetworkClient::on_ready_read() {
  buffer_ += socket_.readAll();
  while (true) {
    const int idx = buffer_.indexOf('\n');
    if (idx < 0) break;
    const auto line = buffer_.left(idx);
    buffer_ = buffer_.mid(idx + 1);
    if (!line.isEmpty()) emit message_received(QString::fromUtf8(line));
  }
}

}  // namespace chat::client

