#include <QTcpSocket>
#include <QMessageBox>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include "network_manager.h"

NetworkManager::NetworkManager(QObject *parent) : QObject(parent) {
    my_socket = new QTcpSocket(this);
    connect(my_socket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyRead);
}

void NetworkManager::sendNetworkMessage(QString host, quint16 port, QByteArray jsonPayload)
{
    if (jsonPayload.isEmpty()) {
        qDebug() << "Message cannot be empty";
        return;
    }

    qDebug() << "Attempting to connect to" << host << "on port" << port;
    my_socket->connectToHost(host, port);
    if (!my_socket->waitForConnected(5000)) {
        QMessageBox::critical(nullptr, tr("Connection Error"), tr("The connection failed %1").arg(my_socket->errorString()));
        return;
    }

    qDebug() << "Connection Successful";
    my_socket->write(jsonPayload);
    if (!my_socket->waitForBytesWritten(5000)) {
        QMessageBox::critical(nullptr, tr("Write Error"), tr("Failed to send the message %1").arg(my_socket->errorString()));
        return;
    }

    QMessageBox::information(nullptr, tr("Success"), tr("Message sent successfully"));
}

void NetworkManager::onReadyRead()
{
    QByteArray data = my_socket->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull())
        return;

    QJsonObject obj = doc.object();
    QString type = obj["type"].toString();

    if (type == "loginResponse") {
        bool success = obj["success"].toBool();
        emit loginResult(success);
    } else if (type == "chatMessage") {
        QString sender = obj["user"].toString();
        QString text = obj["text"].toString();
        emit newMessage(sender, text);
    }
}
