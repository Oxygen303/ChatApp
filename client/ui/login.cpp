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
    connect(ui -> Connect_Button, &QPushButton::clicked, this, &Login::on_Connect_Button_clicked);
}

Login::~Login()
{
    delete ui;
}

void Login::on_Connect_Button_clicked()
{
    hide();

    Chat* c= new Chat(this);
    c -> show();
}

