#ifndef MESSAGE_MANAGER_H
#define MESSAGE_MANAGER_H
#include <QString>
#include <QByteArray>
#include <QJsonObject>
#include <QJsonDocument>

class MessageManager{
public:
    explicit MessageManager(QObject *parent = nullptr);
	static QByteArray createChatMessage(QString sender, QString text);
	static QByteArray createLoginMessage(QString username, QString password);
	static QByteArray createStatusMessage(QString sender, QString statusUpdate);
	static QByteArray createLogoutMessage(QString sender);
        bool isLoginSuccessful(const QString& jsonResponse);
        QString getMessageText(const QString& jsonResponse);
private:
	static QByteArray buildJSON(QString type, QString sender, QString payload);
};

#endif
