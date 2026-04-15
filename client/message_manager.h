#include <QString>
#include <QByteArray>
#include <QJsonObject>
#include <QJsonDocument>

class MessageManager{
public:
	static QByteArray createChatMessage(QString sender, QString text);
	static QByteArray createLoginMessage(QString username, QString password);
	static QByteArray createStatusMessage(QString sender, QString statusUpdate);
	static QByteArray createLogoutMessage(QString sender);
private:
	static QByteArray buildJSON(QString type, QString sender, QString payload);
};
