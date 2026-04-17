#include <QObject>
#include <QTcpSocket>
#include <qcorotask.h>

class NetworkManager : public QObject {
public:
	QCoro::Task<void> sendNetworkMessage(QString host, quint16 port, QByteArray jsonPayload);
private:
	QTcpSocket * my_socket;
};
