#include "message_manager.h"

QByteArray MessageManager::createSerialisedMessage(QString type, QString sender, QString payload){
	QJsonObject messageObject;
	messageObject["type"] = type;
	messageObject["sender"] = sender;
	messageObject["payload"] = payload;

	QJsonDocument doc(messageObject);
	return doc.toJson(QJsonDocument::Compact);
}
