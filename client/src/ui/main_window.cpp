#include "client/ui/main_window.hpp"

#include "client/app_controller.hpp"
#include "client/ui/chat_view.hpp"
#include "client/ui/login_view.hpp"
#include "client/ui/settings_view.hpp"

#include <QStackedWidget>

namespace chat::client {

MainWindow::MainWindow(AppController& controller, QWidget* parent) : QMainWindow(parent), controller_(controller) {
  setWindowTitle("Capstone Chat");
  resize(980, 640);

  auto* stack = new QStackedWidget(this);
  setCentralWidget(stack);

  login_ = new LoginView();
  chat_ = new ChatView();
  settings_ = new SettingsView();

  stack->addWidget(login_);
  stack->addWidget(chat_);
  stack->addWidget(settings_);

  // GUI -> controller signals
  connect(login_, &LoginView::login_clicked, this, [this](QString u) {
    login_->set_busy(true);
    controller_.connect_and_login(std::move(u));
  });

  connect(chat_, &ChatView::send_public, &controller_, &AppController::send_public_message);
  connect(chat_, &ChatView::send_private, &controller_, &AppController::send_private_message);
  connect(chat_, &ChatView::create_group, &controller_, &AppController::create_group);
  connect(chat_, &ChatView::join_group, &controller_, &AppController::join_group);
  connect(chat_, &ChatView::leave_group, &controller_, &AppController::leave_group);
  connect(chat_, &ChatView::send_group, &controller_, &AppController::send_group_message);
  connect(chat_, &ChatView::open_settings, this, [this]() { show_settings(); });
  connect(chat_, &ChatView::logout, &controller_, &AppController::logout);

  connect(settings_, &SettingsView::back_clicked, this, [this]() { show_chat(); });
  connect(settings_, &SettingsView::save_clicked, this, [this](QString host, int port) {
    auto cfg = controller_.config();
    cfg.host = std::move(host);
    cfg.port = port;
    controller_.set_config(cfg);
    show_chat();
  });

  // controller -> GUI signals
  connect(&controller_, &AppController::status_changed, this, [this](QString text) { chat_->set_status(std::move(text)); });

  connect(&controller_, &AppController::login_succeeded, this, [this](QString u) {
    login_->set_busy(false);
    chat_->set_username(u);
    show_chat();
  });
  connect(&controller_, &AppController::login_failed, this, [this](QString msg) {
    login_->set_busy(false);
    login_->show_error(std::move(msg));
    show_login();
  });
  connect(&controller_, &AppController::user_list_updated, this, [this](QStringList users) { chat_->set_users(std::move(users)); });

  connect(&controller_, &AppController::public_message_received, this, [this](QString sender, QString text, QString ts) {
    chat_->add_public_message("[" + ts + "] " + sender + ": " + text);
  });
  connect(&controller_, &AppController::private_message_received, this, [this](QString sender, QString target, QString text, QString ts) {
    chat_->add_private_message("[" + ts + "] " + sender + " -> " + target + ": " + text);
  });
  connect(&controller_, &AppController::group_message_received, this, [this](QString sender, QString group, QString text, QString ts) {
    chat_->add_group_message(group, "[" + ts + "] (" + group + ") " + sender + ": " + text);
  });

  // Initialize settings view with default config
  settings_->set_config(controller_.config().host, controller_.config().port);
  show_login();
}

void MainWindow::show_login() {
  auto* stack = qobject_cast<QStackedWidget*>(centralWidget());
  if (stack) stack->setCurrentWidget(login_);
}

void MainWindow::show_chat() {
  auto* stack = qobject_cast<QStackedWidget*>(centralWidget());
  if (stack) stack->setCurrentWidget(chat_);
}

void MainWindow::show_settings() {
  settings_->set_config(controller_.config().host, controller_.config().port);
  auto* stack = qobject_cast<QStackedWidget*>(centralWidget());
  if (stack) stack->setCurrentWidget(settings_);
}

}  // namespace chat::client

