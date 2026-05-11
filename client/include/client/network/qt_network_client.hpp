#pragma once

#include "client/inetwork_client.hpp"

#include <QTcpSocket>

namespace chat::client {

class QtNetworkClient final : public INetworkClient {
  Q_OBJECT

 public:
  explicit QtNetworkClient(QObject* parent = nullptr);

  void connect_to_server(const QString& host, int port) override;
  void disconnect_from_server() override;
  void send_json_object(const QString& jsonObject) override;

 private slots:
  void on_connected();
  void on_disconnected();
  void on_error(QAbstractSocket::SocketError);
  void on_ready_read();

 private:
  QTcpSocket socket_;
  QByteArray buffer_;
};

}  // namespace chat::client

