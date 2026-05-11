#include "client/app_controller.hpp"

#include <QJsonArray>
#include <QJsonDocument>
#include <QUuid>

namespace chat::client {

AppController::AppController(INetworkClient& net, QObject* parent) : QObject(parent), net_(net) {
  connect(&net_, &INetworkClient::connected, this, &AppController::on_connected);
  connect(&net_, &INetworkClient::disconnected, this, &AppController::on_disconnected);
  connect(&net_, &INetworkClient::connection_error, this, &AppController::on_connection_error);
  connect(&net_, &INetworkClient::message_received, this, &AppController::on_message_received);
}

void AppController::set_config(AppConfig cfg) {
  cfg_ = std::move(cfg);
}

AppConfig AppController::config() const {
  return cfg_;
}

bool AppController::is_logged_in() const {
  return loggedIn_;
}

QString AppController::username() const {
  return username_;
}

QString AppController::new_request_id() const {
  return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

void AppController::connect_and_login(QString username) {
  username = username.trimmed();
  if (username.isEmpty()) {
    emit login_failed("Username is required");
    return;
  }

  username_ = username;
  loggedIn_ = false;
  emit status_changed("Connecting...");
  net_.connect_to_server(cfg_.host, cfg_.port);
}

void AppController::logout() {
  loggedIn_ = false;
  username_.clear();
  net_.disconnect_from_server();
  emit status_changed("Disconnected");
}

void AppController::send_envelope(const QString& type, const QString& requestId, const QString& target, const QJsonObject& payload) {
  QJsonObject env;
  env["type"] = type;
  if (!requestId.isEmpty()) env["requestId"] = requestId;
  if (!target.isEmpty()) env["target"] = target;
  env["payload"] = payload;
  const auto bytes = QJsonDocument(env).toJson(QJsonDocument::Compact);
  net_.send_json_object(QString::fromUtf8(bytes));
}

void AppController::send_public_message(QString text) {
  if (!loggedIn_) return;
  text = text.trimmed();
  if (text.isEmpty()) return;
  QJsonObject payload;
  payload["text"] = text;
  send_envelope("public_message", new_request_id(), "", payload);
}

void AppController::send_private_message(QString targetUser, QString text) {
  if (!loggedIn_) return;
  targetUser = targetUser.trimmed();
  text = text.trimmed();
  if (targetUser.isEmpty() || text.isEmpty()) return;
  QJsonObject payload;
  payload["text"] = text;
  send_envelope("private_message", new_request_id(), targetUser, payload);
}

void AppController::create_group(QString groupName) {
  if (!loggedIn_) return;
  groupName = groupName.trimmed();
  if (groupName.isEmpty()) return;
  send_envelope("group_create", new_request_id(), groupName, QJsonObject{});
}

void AppController::join_group(QString groupName) {
  if (!loggedIn_) return;
  groupName = groupName.trimmed();
  if (groupName.isEmpty()) return;
  send_envelope("group_join", new_request_id(), groupName, QJsonObject{});
}

void AppController::leave_group(QString groupName) {
  if (!loggedIn_) return;
  groupName = groupName.trimmed();
  if (groupName.isEmpty()) return;
  send_envelope("group_leave", new_request_id(), groupName, QJsonObject{});
}

void AppController::send_group_message(QString groupName, QString text) {
  if (!loggedIn_) return;
  groupName = groupName.trimmed();
  text = text.trimmed();
  if (groupName.isEmpty() || text.isEmpty()) return;
  QJsonObject payload;
  payload["text"] = text;
  send_envelope("group_message", new_request_id(), groupName, payload);
}

void AppController::on_connected() {
  emit status_changed("Connected. Logging in...");
  QJsonObject payload;
  payload["username"] = username_;
  send_envelope("login", new_request_id(), "", payload);
}

void AppController::on_disconnected() {
  loggedIn_ = false;
  emit status_changed("Disconnected");
}

void AppController::on_connection_error(QString message) {
  loggedIn_ = false;
  emit login_failed(message);
  emit status_changed("Connection error: " + message);
}

void AppController::on_message_received(QString jsonObject) {
  const auto doc = QJsonDocument::fromJson(jsonObject.toUtf8());
  if (!doc.isObject()) return;
  const auto obj = doc.object();

  const auto type = obj.value("type").toString();
  const auto sender = obj.value("sender").toString();
  const auto target = obj.value("target").toString();
  const auto ts = obj.value("timestamp").toString();
  const auto payload = obj.value("payload").toObject();

  if (type == "login_ok") {
    loggedIn_ = true;
    emit login_succeeded(username_);
    emit status_changed("Logged in as " + username_);
    return;
  }
  if (type == "login_error") {
    loggedIn_ = false;
    emit login_failed(payload.value("message").toString("Login failed"));
    return;
  }
  if (type == "user_list") {
    QStringList users;
    const auto arr = payload.value("users").toArray();
    for (const auto& v : arr) users.push_back(v.toString());
    emit user_list_updated(users);
    return;
  }
  if (type == "public_message") {
    emit public_message_received(sender, payload.value("text").toString(), ts);
    return;
  }
  if (type == "private_message") {
    emit private_message_received(sender, target, payload.value("text").toString(), ts);
    return;
  }
  if (type == "group_message") {
    emit group_message_received(sender, target, payload.value("text").toString(), ts);
    return;
  }
  if (type == "error") {
    emit status_changed("Server error: " + payload.value("message").toString());
    return;
  }
}

}  // namespace chat::client

