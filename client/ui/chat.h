#ifndef CHAT_H
#define CHAT_H

#include <QDialog>
#include "client/network/network_manager.h"
#include "client/json/message_manager.h"
#include "client/ui/settings.h"

namespace Ui {
class Chat;
}

class Chat : public QDialog
{
    Q_OBJECT

public:
    explicit Chat(QString username, QString ip, QWidget *parent = nullptr);
    ~Chat();
    void setValues(QString name);

private slots:
    void on_Settings_Button_clicked();
    void on_Send_Button_clicked();
    void handleIncomingMessage(const QString &sender, const QString &message);

private:
    Ui::Chat *ui;
    QString username;
    QString ip;
    NetworkManager * networkManager;
    MessageManager * messageManager;
};

#endif // CHAT_H
