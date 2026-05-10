#include "network_manager.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QCoroNetwork>

using namespace QCoro;

NetworkManager::NetworkManager(QObject *parent) : QObject(parent) {
    my_socket = new QTcpSocket(this);
    connect(my_socket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyRead);
}

QCoro::Task<void> NetworkManager::sendNetworkMessage(QString host, quint16 port, QByteArray jsonPayload) {
    if (jsonPayload.isEmpty()) {
        qDebug() << "Message cannot be empty";
        co_return;
    }

    bool connected = co_await qCoro(my_socket).connectToHost(host, port);

    if (!connected) {
        QMessageBox::critical(nullptr, "Connection Error", "The connection failed: " + my_socket->errorString());
        co_return;
    }

    my_socket->write(jsonPayload);
    my_socket->flush();

    QMessageBox::information(nullptr, "Success", "Message sent successfully");
}

void NetworkManager::onReadyRead() {
    QByteArray data = my_socket->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (doc.isNull() || !doc.isObject()) {
        return;
    }

    QJsonObject jsonObj = doc.object();
    QString sender = jsonObj["sender"].toString();
    QString message = jsonObj["message"].toString();

    emit newMessage(sender, message);
}