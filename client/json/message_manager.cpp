#include "message_manager.h"

QString MessageManager::createLoginMessage(const QString &username, const QString &password) {
    QJsonObject obj;
    obj["type"] = "login";
    obj["username"] = username;
    obj["password"] = password;
    return QJsonDocument(obj).toJson(QJsonDocument::Compact);
}

QString MessageManager::createChatMessage(const QString &sender, const QString &message) {
    QJsonObject obj;
    obj["type"] = "chat";
    obj["sender"] = sender;
    obj["message"] = message;
    return QJsonDocument(obj).toJson(QJsonDocument::Compact);
}

bool MessageManager::isLoginSuccessful(const QString &jsonResponse) {
    QJsonDocument doc = QJsonDocument::fromJson(jsonResponse.toUtf8());
    if (!doc.isObject()) return false;
    QJsonObject obj = doc.object();
    return obj.contains("success") && obj["success"].toBool() == true;
}

QString MessageManager::getMessageText(const QString &jsonResponse) {
    QJsonDocument doc = QJsonDocument::fromJson(jsonResponse.toUtf8());
    if (!doc.isObject()) return "";
    QJsonObject obj = doc.object();
    if (obj.contains("message")) return obj["message"].toString();
    if (obj.contains("text")) return obj["text"].toString();
    return "";
}
