#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H
#include <QObject>
#include <QTcpSocket>
#include <QCoroCore>

class NetworkManager : public QObject {
	Q_OBJECT
public:
    void sendNetworkMessage(QString host, quint16 port, QByteArray jsonPayload);
    explicit NetworkManager(QObject *parent = nullptr);
signals:
	void loginResult(bool success);
	void newMessage(QString sender, QString content);
private slots:
	void onReadyRead();
private:
	QTcpSocket * my_socket;
};

#endif
