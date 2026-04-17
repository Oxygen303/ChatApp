#include "chat.h"
#include "settings.h"
#include "ui_chat.h"

Chat::Chat(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Chat)
{
    ui->setupUi(this);
}

Chat::~Chat()
{
    delete ui;
}

void Chat::on_Settings_Button_clicked()
{
    hide();

    Settings* s= new Settings(this);

    s->show();
}


void Chat::on_Status_Label_linkActivated(const QString &link)
{

}

