#pragma once

#include <QObject>
#include <QString>

namespace chat::client {

// Network interface lives outside the GUI and can be mocked in unit tests.
class INetworkClient : public QObject {
  Q_OBJECT

 public:
  explicit INetworkClient(QObject* parent = nullptr) : QObject(parent) {}
  ~INetworkClient() override = default;

  virtual void connect_to_server(const QString& host, int port) = 0;
  virtual void disconnect_from_server() = 0;
  virtual void send_json_object(const QString& jsonObject) = 0;  // must be a single JSON object (no '\n')

  // UI reads connection state from signals only.
 signals:
  void connected();
  void disconnected();
  void connection_error(QString message);
  void message_received(QString jsonObject);  // single JSON object (no '\n')
};

}  // namespace chat::client

