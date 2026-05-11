#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QDialog(parent), ui(new Ui::MainWindow), m_network(new NetworkManager(this)) {
    ui->setupUi(this);

    ui->stackedWidget->setCurrentIndex(0);
    connect(ui->settings, &QPushButton::clicked, this, &MainWindow::on_settings_clicked);
    connect(m_network, &NetworkManager::loginSuccessful, this, &MainWindow::handleLoginSuccess);
    connect(m_network, &NetworkManager::loginFailed, this, &MainWindow::handleLoginFailure);
    connect(m_network, &NetworkManager::messageReceived, this, &MainWindow::handleIncomingMessage);
}

MainWindow::~MainWindow() { 
    delete ui; 
}

void MainWindow::on_connectButton_clicked() {
    m_network->connectToServer(
        ui->ipInput->text(), 
        ui->portInput->text().toUShort(), 
        ui->userInput->text(), 
        ui->passInput->text()
    );
}

void MainWindow::handleLoginSuccess() {
    ui->stackedWidget->setCurrentIndex(1); 
}

void MainWindow::handleLoginFailure(const QString &reason) {
    QMessageBox::warning(this, "Login Failed", reason);
}

void MainWindow::on_sendButton_clicked() {
    QString text = ui->messageInput->text();
    if (!text.isEmpty()) {
        m_network->sendMessage(text); 
        ui->messageInput->clear();
    }
}

void MainWindow::handleIncomingMessage(const QString &sender, const QString &message) {
    ui->chatDisplay->append("<b>" + sender + ":</b> " + message);
}

void MainWindow::on_settings_clicked() {
    ui->settingsUserInput->setText(ui->userInput->text());
    ui->settingsIpInput->setText(ui->ipInput->text());
    ui->settingsPortInput->setText(ui->portInput->text());
    ui->stackedWidget->setCurrentIndex(2); 
}

void MainWindow::on_applySettingsButton_clicked() {
    ui->userInput->setText(ui->settingsUserInput->text());
    ui->ipInput->setText(ui->settingsIpInput->text());
    ui->portInput->setText(ui->settingsPortInput->text());
    QMessageBox::information(this, "Settings", "Settings updated for your next login!");
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_backToChatButton_clicked() {
    ui->stackedWidget->setCurrentIndex(1); 
}
