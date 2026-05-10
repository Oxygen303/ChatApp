#ifndef LOGIN_H
#define LOGIN_H
#include "chat.h"

#include <QDialog>
#include "client/network/network_manager.h"
#include "client/json/message_manager.h"

namespace Ui {
class Login;
}

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

private slots:
    void on_Connect_Button_clicked();
    void handleLoginResult(bool success);

private:
    Ui::Login *ui;
    NetworkManager * networkManager;
    MessageManager * messageManager;
};

#endif // LOGIN_H
