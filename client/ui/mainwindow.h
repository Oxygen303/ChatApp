#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDialog>
#include "../network/network_manager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QDialog {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_connectButton_clicked();
    void on_sendButton_clicked();
    void on_settings_clicked();
    void on_applySettingsButton_clicked();
    void on_backToChatButton_clicked();

    void handleLoginSuccess();
    void handleLoginFailure(const QString &reason);
    void handleIncomingMessage(const QString &sender, const QString &message);

private:
    Ui::MainWindow *ui;
    NetworkManager *m_network;
};

#endif
