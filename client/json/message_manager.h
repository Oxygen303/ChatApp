#ifndef MESSAGE_MANAGER_H
#define MESSAGE_MANAGER_H
#include <QString>
#include <QJsonDocument>
#include <QJsonObject>

class MessageManager {
public:
    MessageManager() = default;
    QString createLoginMessage(const QString &username, const QString &password);
    QString createChatMessage(const QString &sender, const QString &message);
    bool isLoginSuccessful(const QString &jsonResponse);
    QString getMessageText(const QString &jsonResponse);
};

#endif 
