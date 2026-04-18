#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDialog>
#include <QWidget>
#include "client/network/network_manager.h"
#include "client/json/message_manager.h"

namespace Ui {
class Settings;
}

class Settings : public QDialog
{
    Q_OBJECT

public:
    explicit Settings(QString username, QString ip, QWidget *parent = nullptr);
    ~Settings();

private slots:
    void on_Connect_Button_clicked();

    void on_Disconnect_Button_clicked();

    void updateStatus(bool connected);

private:
    Ui::Settings *ui;
    NetworkManager * networkManager;
    MessageManager * messageManager;
    QString username;
    QString ip;
    QString newIP;
};

#endif // SETTINGS_H
