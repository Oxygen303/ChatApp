#pragma once

#include <QWidget>

class QLineEdit;
class QSpinBox;
class QPushButton;
class QLabel;

namespace chat::client {

struct AppConfig;

class SettingsView final : public QWidget {
  Q_OBJECT

 public:
  explicit SettingsView(QWidget* parent = nullptr);

  void set_config(QString host, int port);
  QString host() const;
  int port() const;

 signals:
  void save_clicked(QString host, int port);
  void back_clicked();

 private:
  QLineEdit* hostEdit_{nullptr};
  QSpinBox* portSpin_{nullptr};
};

}  // namespace chat::client

