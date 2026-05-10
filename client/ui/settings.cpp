#include "settings.h"
#include "ui_settings.h"

Settings::Settings(QString username, QString ip, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Settings)
    , username(username)
    , ip(ip)
{
    ui->setupUi(this);
    networkManager = new NetworkManager(this);
    messageManager = new MessageManager(this);
    ui -> Server_IP_Input -> setText(ip);
    ui -> Status_Label -> setText(username + "'s settings");
    connect(networkManager, &NetworkManager::loginResult, this, &Settings::updateStatus);
}

Settings::~Settings()
{
    delete ui;
}

void Settings::on_Connect_Button_clicked()
{
    QString newIP = ui -> Server_IP_Input -> text();
    if(ip.isEmpty()){
        ui -> Status_Label -> setText("Please enter IP");
        return;
    }

    QByteArray joinMessage = messageManager -> createStatusMessage(username, "joined");
    networkManager -> sendNetworkMessage(newIP, 54321, joinMessage);
    ui -> Status_Label -> setText(username + "(You) joined IP: " + newIP);
}


void Settings::on_Disconnect_Button_clicked()
{
    QByteArray leaveMessage = messageManager->createLogoutMessage(username);
    networkManager->sendNetworkMessage(ui->Server_IP_Input->text(), 54321, leaveMessage);
    ui->Status_Label->setText(username + "(You) disconnected from IP: " + newIP);
}

void Settings::updateStatus(bool connected)
{
    if (connected) {
        ui->Status_Label->setText("Connected");
    } else {
        ui->Status_Label->setText("Disconnected");
    }
}

