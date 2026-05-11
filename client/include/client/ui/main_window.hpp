#pragma once

#include <QMainWindow>

namespace chat::client {

class AppController;
class LoginView;
class ChatView;
class SettingsView;

class MainWindow final : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(AppController& controller, QWidget* parent = nullptr);

 private:
  AppController& controller_;

  LoginView* login_{nullptr};
  ChatView* chat_{nullptr};
  SettingsView* settings_{nullptr};

  void show_login();
  void show_chat();
  void show_settings();
};

}  // namespace chat::client

