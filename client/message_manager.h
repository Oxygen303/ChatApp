#include <QString>
#include <QByteArray>
#include <QJsonObject>
#include <QJsonDocument>

class MessageManager{
public:
	static QByteArray createSerializedMessage(QString type, QString sender, QString payload);
};
