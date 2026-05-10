#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDialog>
#include "network_manager.h"
#include "message_manager.h"

namespace Ui { class Settings; }

class Settings : public QDialog {
    Q_OBJECT
public:
    explicit Settings(QString username, QString ip, QWidget *parent = nullptr);
    ~Settings();

private slots:
    void on_Connect_Button_clicked();
    void on_Disconnect_Button_clicked();
    void updateStatus(bool success, const QString &message);

private:
    Ui::Settings *ui;
    QString username;
    QString ip;
    NetworkManager *networkManager;
    MessageManager *messageManager;
};

#endif