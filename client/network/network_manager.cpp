#include "network_manager.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QDebug>
#include <QtNetwork/QTcpSocket>

NetworkManager::NetworkManager(QObject *parent) 
    : QObject(parent), m_socket(new QTcpSocket(this)) {
    connect(m_socket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, [this]() {
        qDebug() << "Disconnected from server.";
    });
}

void NetworkManager::connectToServer(const QString &host, quint16 port, const QString &user, const QString &pass) {
    m_username = user;
    m_socket->connectToHost(host, port);

    if (m_socket->waitForConnected(3000)) {
        qDebug() << "Connected to" << host;
        
        emit loginSuccessful(); // <--- THIS LINE TRIGGERS THE PAGE SWITCH
    } else {
        emit loginFailed("Could not connect to server. Is it running?");
    }
}

void NetworkManager::sendMessage(const QString &text) {
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        QJsonObject msgObj;
        msgObj["type"] = "message";
        msgObj["sender"] = m_username;
        msgObj["content"] = text;

        sendJson(msgObj);
    }
}

void NetworkManager::sendJson(const QJsonObject &obj) {
    QJsonDocument doc(obj);
    QByteArray data = doc.toJson(QJsonDocument::Compact) + "\n";
    m_socket->write(data);
}

void NetworkManager::onReadyRead() {
    while (m_socket->canReadLine()) {
        QByteArray line = m_socket->readLine().trimmed();
        QJsonDocument doc = QJsonDocument::fromJson(line);
        
        if (doc.isNull()) continue;

        QJsonObject obj = doc.object();
        QString type = obj["type"].toString();

        if (type == "login_success") {
            emit loginSuccessful();
        } else if (type == "login_failure") {
            emit loginFailed(obj["reason"].toString());
        } else if (type == "new_message") {
            emit messageReceived(obj["sender"].toString(), obj["content"].toString());
        }
    }
}
