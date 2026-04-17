#include <QObject>
#include <QTcpSocket>
#include <qcorotask.h>

class NetworkManager : public QObject {
	Q_OBJECT
public:
	QCoro::Task<void> sendNetworkMessage(QString host, quint16 port, QByteArray jsonPayload);
signals:
	void loginResult(bool success);
	void newMessage(QString sender, QString content);
private slots:
	void onReadyRead();
private:
	QTcpSocket * my_socket;
};
