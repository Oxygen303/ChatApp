#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>
#include "client/network/network_manager.h"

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

private:
    Ui::Login *ui;
    NetworkManager * networkManager;
};

#endif // LOGIN_H
