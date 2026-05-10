#include "chat.h"
#include "settings.h"
#include "ui_chat.h"
#include "login.h";

Chat::Chat(QString username, QString ip,  QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Chat)
    , username(username)
    , ip(ip)
{
    ui->setupUi(this);
    networkManager = new NetworkManager(this);
    messageManager = new MessageManager(this);
    ui -> Status_Label -> setText("Logged in as: " + username);
    connect(networkManager, &NetworkManager::newMessage, this, &Chat::handleIncomingMessage);
}

Chat::~Chat()
{
    delete ui;
}

void Chat :: setValues(QString name){
    ui -> user_label->setText(name);
}


void Chat::on_Settings_Button_clicked()
{
    hide();

    Settings* s= new Settings(username, ip, this);

    s->show();
}



void Chat::on_Send_Button_clicked()
{
    QString text = ui -> message_typing -> text();
    if(text.isEmpty())
        return;

    QByteArray data = messageManager -> createChatMessage(username, text);
    networkManager -> sendNetworkMessage("127.0.0.1", 54321, data);
    ui -> Chat_Display -> append("<b>" + username + ":</b>" + text);
    ui -> message_typing -> clear();
}

void Chat::handleIncomingMessage(const QString &sender, const QString &message){
    ui -> Chat_Display -> append("<b>" + sender + ":</b>" + message);
}

