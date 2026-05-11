#pragma once

#include "client/inetwork_client.hpp"

#include <QObject>
#include <QJsonObject>
#include <QString>

namespace chat::client {

struct AppConfig {
  QString host{"127.0.0.1"};
  int port{5555};
};

class AppController final : public QObject {
  Q_OBJECT

 public:
  explicit AppController(INetworkClient& net, QObject* parent = nullptr);

  void set_config(AppConfig cfg);
  AppConfig config() const;

  bool is_logged_in() const;
  QString username() const;

 public slots:
  void connect_and_login(QString username);
  void logout();

  void send_public_message(QString text);
  void send_private_message(QString targetUser, QString text);

  void create_group(QString groupName);
  void join_group(QString groupName);
  void leave_group(QString groupName);
  void send_group_message(QString groupName, QString text);

 signals:
  // State/UI events (no GUI dependencies)
  void status_changed(QString text);
  void login_succeeded(QString username);
  void login_failed(QString message);
  void user_list_updated(QStringList users);

  void public_message_received(QString sender, QString text, QString timestampIso);
  void private_message_received(QString sender, QString target, QString text, QString timestampIso);
  void group_message_received(QString sender, QString group, QString text, QString timestampIso);

 private slots:
  void on_connected();
  void on_disconnected();
  void on_connection_error(QString message);
  void on_message_received(QString jsonObject);

 private:
  INetworkClient& net_;
  AppConfig cfg_;

  bool loggedIn_{false};
  QString username_;

  QString new_request_id() const;
  void send_envelope(const QString& type, const QString& requestId, const QString& target, const QJsonObject& payload);
};

}  // namespace chat::client

