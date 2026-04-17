/********************************************************************************
** Form generated from reading UI file 'chat.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHAT_H
#define UI_CHAT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>

QT_BEGIN_NAMESPACE

class Ui_Chat
{
public:
    QTextEdit *Chat_Display;
    QLineEdit *message_typing;
    QPushButton *Send_Button;
    QLabel *Status_Label;
    QPushButton *Settings_Button;

    void setupUi(QDialog *Chat)
    {
        if (Chat->objectName().isEmpty())
            Chat->setObjectName("Chat");
        Chat->resize(400, 300);
        Chat_Display = new QTextEdit(Chat);
        Chat_Display->setObjectName("Chat_Display");
        Chat_Display->setGeometry(QRect(30, 30, 104, 74));
        message_typing = new QLineEdit(Chat);
        message_typing->setObjectName("message_typing");
        message_typing->setGeometry(QRect(40, 140, 113, 21));
        Send_Button = new QPushButton(Chat);
        Send_Button->setObjectName("Send_Button");
        Send_Button->setGeometry(QRect(40, 180, 100, 32));
        Status_Label = new QLabel(Chat);
        Status_Label->setObjectName("Status_Label");
        Status_Label->setGeometry(QRect(40, 230, 81, 16));
        Settings_Button = new QPushButton(Chat);
        Settings_Button->setObjectName("Settings_Button");
        Settings_Button->setGeometry(QRect(290, 260, 100, 32));

        retranslateUi(Chat);

        QMetaObject::connectSlotsByName(Chat);
    } // setupUi

    void retranslateUi(QDialog *Chat)
    {
        Chat->setWindowTitle(QCoreApplication::translate("Chat", "Dialog", nullptr));
        Chat_Display->setHtml(QCoreApplication::translate("Chat", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'.AppleSystemUIFont'; font-size:13pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Chat Display</p></body></html>", nullptr));
        message_typing->setText(QCoreApplication::translate("Chat", "message typing", nullptr));
        Send_Button->setText(QCoreApplication::translate("Chat", "Send Button", nullptr));
        Status_Label->setText(QCoreApplication::translate("Chat", "Status Label", nullptr));
        Settings_Button->setText(QCoreApplication::translate("Chat", "Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Chat: public Ui_Chat {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHAT_H
