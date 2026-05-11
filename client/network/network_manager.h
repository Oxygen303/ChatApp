#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <QObject>
#include <QString>
#include <QTcpSocket>

class NetworkManager : public QObject {
    Q_OBJECT
public:
    explicit NetworkManager(QObject *parent = nullptr);
    void connectToServer(const QString &host, quint16 port, const QString &user, const QString &pass);
    void sendMessage(const QString &text);

signals:
    void loginSuccessful();
    void loginFailed(const QString &reason);
    void messageReceived(const QString &sender, const QString &message);

private slots:
    void onReadyRead();

private:
    QTcpSocket *m_socket; 
    QString m_username;
    void sendJson(const QJsonObject &obj);
};

#endif
