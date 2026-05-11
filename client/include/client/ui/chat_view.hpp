#pragma once

#include <QWidget>

class QListWidget;
class QLineEdit;
class QPushButton;
class QLabel;
class QTabWidget;

namespace chat::client {

class ChatView final : public QWidget {
  Q_OBJECT

 public:
  explicit ChatView(QWidget* parent = nullptr);

  void set_username(QString username);
  void set_status(QString text);
  void set_users(QStringList users);

  void add_public_message(QString line);
  void add_private_message(QString line);
  void add_group_message(QString group, QString line);

 signals:
  void send_public(QString text);
  void send_private(QString target, QString text);
  void create_group(QString group);
  void join_group(QString group);
  void leave_group(QString group);
  void send_group(QString group, QString text);
  void open_settings();
  void logout();

 private:
  QString username_;

  QLabel* statusLabel_{nullptr};
  QListWidget* usersList_{nullptr};

  // Public
  QListWidget* publicLog_{nullptr};
  QLineEdit* publicInput_{nullptr};
  QPushButton* publicSend_{nullptr};

  // Private
  QListWidget* privateLog_{nullptr};
  QLineEdit* privateTarget_{nullptr};
  QLineEdit* privateInput_{nullptr};
  QPushButton* privateSend_{nullptr};

  // Groups
  QListWidget* groupLog_{nullptr};
  QLineEdit* groupName_{nullptr};
  QLineEdit* groupInput_{nullptr};
  QPushButton* groupSend_{nullptr};
  QPushButton* groupCreate_{nullptr};
  QPushButton* groupJoin_{nullptr};
  QPushButton* groupLeave_{nullptr};

  void wire_actions();
  static QString fmt_line(QString ts, QString who, QString text);
};

}  // namespace chat::client

