#pragma once

#include <QWidget>

class QLineEdit;
class QPushButton;
class QLabel;

namespace chat::client {

class LoginView final : public QWidget {
  Q_OBJECT

 public:
  explicit LoginView(QWidget* parent = nullptr);

  QString username() const;
  void set_busy(bool busy);
  void show_error(QString message);

 signals:
  void login_clicked(QString username);

 private:
  QLineEdit* usernameEdit_{nullptr};
  QPushButton* loginBtn_{nullptr};
  QLabel* errorLabel_{nullptr};
};

}  // namespace chat::client

