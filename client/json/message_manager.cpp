#include "message_manager.h"
#include <QJsonObject>
#include <QJsonDocument>

MessageManager::MessageManager(QObject *parent)
{
    Q_UNUSED(parent)
}

QByteArray MessageManager::createChatMessage(QString sender, QString text){
	return buildJSON("chat", sender, text);
}

QByteArray MessageManager::createLoginMessage(QString username, QString password){
	return buildJSON("login", username, password);
}

QByteArray MessageManager::createStatusMessage(QString sender, QString statusUpdate){
	return buildJSON("status", sender, statusUpdate);
}

QByteArray MessageManager::createLogoutMessage(QString sender){
	return buildJSON("logout", sender, "User Disconnected");
}

QByteArray MessageManager::buildJSON(QString type, QString sender, QString payload){
	QJsonObject JSONobj;
	JSONobj["type"] = type;
	JSONobj["sender"] = sender;
	JSONobj["payload"] = payload;
    QJsonDocument doc(JSONobj);
	return doc.toJson(QJsonDocument::Compact);
}

bool MessageManager::isLoginSuccessful(const QString& jsonResponse) {
    return jsonResponse.contains("\"success\":true");
}

QString MessageManager::getMessageText(const QString& jsonResponse) {
    if (jsonResponse.contains("\"message\":\"")) {
        int start = jsonResponse.indexOf("\"message\":\"") + 11;
        int end = jsonResponse.indexOf("\"", start);
        return jsonResponse.mid(start, end - start);
    }
    return "";
}
