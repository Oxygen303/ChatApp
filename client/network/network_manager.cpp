#include <QTcpSocket>
#include <QMessageBox>        
#include <QDebug>
#include "network_manager.h"
#include <QCoro/QCoroNetwork>

NetworkManager::NetworkManager(QObject * parent) : QObject(parent){
	my_socket = new QTcpSocket(this);
	connect(my_socket, &QTcpSocket::readyRead, this, &NetworkManager:::onReadyRead);
}

QCoro::Task<void> NetworkManager::sendNetworkMessage(QString host, quint16 port, QByteArray jsonPayload)
{
	if(jsonPayload.isEmpty()){
		qDebug() << "Message cannot be empty";
		co_return;
	}

	qDebug() << "Attempting to connect to" << host << "on port" << port;
	my_socket.connectToHost(host, port);
	bool connected = co_await QCoro(my_socket).waitForConnected();

	if(!connected){
		QMessageBox::critical(this, "Connection Error", "The connection failed " + my_socket.errorString());
        	co_return;
	}

	qDebug() << "Connection Successful";

    my_socket -> write(jsonPayload);
	co_await QCoro(my_socket).waitForBytesWritten();
	QMessageBox::information(this, "Success", "Message sent successfully");
}

void NetworkManager::onReadyRead(){
	QByteArray data = my_socket.readAll();
	QJsonDocument doc = QJsonDocument::fromJson(data);
	if(doc.isNull())
		return;
	
	QJsonObject jsonObj = doc.object();
	QString type = obj["type"].toString();
	
	if(type == "loginResponse"){
		bool success = obj["success"].toBool();
		emit loginResult(success);
	} else if(type == "chatMessage"){
		QString sender = obj["user"].toString();
		emit newMessage(sender, text);
}
