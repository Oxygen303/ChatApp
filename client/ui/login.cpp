#include "login.h"
#include "chat.h"
#include "settings.h"
#include "ui_login.h"

Login::Login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);
    networkManager = new NetworkManager(this);
    messageManager = new MessageManager(this);
    connect(ui -> Connect_Button, &QPushButton::clicked, this, &Login::on_Connect_Button_clicked);
}

Login::~Login()
{
    delete ui;
}

void Login::on_Connect_Button_clicked()
{
    QString username = ui -> Username_Input -> text();
    QString password = ui -> Password_Input -> text();
    QString ip = ui -> Server_IP_Input -> text();

    if(username.isEmpty() || password.isEmpty() || ip.isEmpty()){
        ui -> Status_Message -> setText("Fill all fields!");
        return;
    }

    QByteArray loginPacket = messageManager -> createLoginMessage(username, password);
    networkManager -> sendNetworkMessage(ip, 54321, loginPacket);
    ui -> Status_Message -> setText("Connecting to " + ip + "...");


}

void Login::handleLoginResult(bool success){
    if(true){
        ui -> Status_Message -> setText("Login Successful");
        Chat * chatWindow = new Chat(ui -> Username_Input -> text(), ui -> Server_IP_Input -> text());
        chatWindow -> setValues ( ui->Username_Input->text() );
        chatWindow -> show();
        this -> hide();
    } else {
        ui -> Status_Message -> setText("Login Failed");
    }
}
