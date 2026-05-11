#include "client/ui/login_view.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace chat::client {

LoginView::LoginView(QWidget* parent) : QWidget(parent) {
  auto* root = new QVBoxLayout(this);

  auto* title = new QLabel("Chat Login");
  QFont f = title->font();
  f.setPointSize(f.pointSize() + 6);
  f.setBold(true);
  title->setFont(f);

  usernameEdit_ = new QLineEdit();
  usernameEdit_->setPlaceholderText("Username (letters/numbers/underscore)");

  loginBtn_ = new QPushButton("Connect & Login");
  errorLabel_ = new QLabel();
  errorLabel_->setStyleSheet("color:#b00020;");
  errorLabel_->setWordWrap(true);
  errorLabel_->setVisible(false);

  root->addWidget(title);
  root->addSpacing(8);
  root->addWidget(usernameEdit_);
  root->addWidget(loginBtn_);
  root->addWidget(errorLabel_);
  root->addStretch(1);

  connect(loginBtn_, &QPushButton::clicked, this, [this]() { emit login_clicked(username()); });
  connect(usernameEdit_, &QLineEdit::returnPressed, this, [this]() { emit login_clicked(username()); });
}

QString LoginView::username() const {
  return usernameEdit_->text().trimmed();
}

void LoginView::set_busy(bool busy) {
  usernameEdit_->setEnabled(!busy);
  loginBtn_->setEnabled(!busy);
  if (busy) {
    errorLabel_->setVisible(false);
  }
}

void LoginView::show_error(QString message) {
  errorLabel_->setText(message);
  errorLabel_->setVisible(true);
}

}  // namespace chat::client

