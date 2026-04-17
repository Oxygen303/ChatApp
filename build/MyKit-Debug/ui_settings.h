/********************************************************************************
** Form generated from reading UI file 'settings.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SETTINGS_H
#define UI_SETTINGS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_Settings
{
public:
    QLineEdit *Server_IP_Input;
    QPushButton *Connect_Button;
    QPushButton *Disconnect_Button;
    QLabel *Status_Label;

    void setupUi(QDialog *Settings)
    {
        if (Settings->objectName().isEmpty())
            Settings->setObjectName("Settings");
        Settings->resize(400, 300);
        Server_IP_Input = new QLineEdit(Settings);
        Server_IP_Input->setObjectName("Server_IP_Input");
        Server_IP_Input->setGeometry(QRect(50, 50, 113, 21));
        Connect_Button = new QPushButton(Settings);
        Connect_Button->setObjectName("Connect_Button");
        Connect_Button->setGeometry(QRect(50, 90, 121, 32));
        Disconnect_Button = new QPushButton(Settings);
        Disconnect_Button->setObjectName("Disconnect_Button");
        Disconnect_Button->setGeometry(QRect(50, 130, 131, 32));
        Status_Label = new QLabel(Settings);
        Status_Label->setObjectName("Status_Label");
        Status_Label->setGeometry(QRect(50, 180, 58, 16));

        retranslateUi(Settings);

        QMetaObject::connectSlotsByName(Settings);
    } // setupUi

    void retranslateUi(QDialog *Settings)
    {
        Settings->setWindowTitle(QCoreApplication::translate("Settings", "Dialog", nullptr));
        Server_IP_Input->setText(QCoreApplication::translate("Settings", "Server IP Input", nullptr));
        Connect_Button->setText(QCoreApplication::translate("Settings", "Connect Button", nullptr));
        Disconnect_Button->setText(QCoreApplication::translate("Settings", "Disconnect Button", nullptr));
        Status_Label->setText(QCoreApplication::translate("Settings", "Status", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Settings: public Ui_Settings {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SETTINGS_H
