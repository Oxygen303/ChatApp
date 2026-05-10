#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QCoroTask>

class NetworkManager : public QObject {
    Q_OBJECT
public:
    explicit NetworkManager(QObject *parent = nullptr);
    QCoro::Task<void> sendNetworkMessage(QString host, quint16 port, QByteArray jsonPayload);

signals:
    void newMessage(const QString &sender, const QString &message);
    void loginResult(bool success, const QString &message);

private slots:
    void onReadyRead();

private:
    QTcpSocket *my_socket;
};

#endif