#include "client/ui/settings_view.hpp"

#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

namespace chat::client {

SettingsView::SettingsView(QWidget* parent) : QWidget(parent) {
  auto* root = new QVBoxLayout(this);
  auto* form = new QFormLayout();

  hostEdit_ = new QLineEdit();
  portSpin_ = new QSpinBox();
  portSpin_->setRange(1, 65535);

  form->addRow("Server host", hostEdit_);
  form->addRow("Server port", portSpin_);

  auto* btnRow = new QHBoxLayout();
  auto* backBtn = new QPushButton("Back");
  auto* saveBtn = new QPushButton("Save");
  btnRow->addWidget(backBtn);
  btnRow->addStretch(1);
  btnRow->addWidget(saveBtn);

  root->addLayout(form);
  root->addStretch(1);
  root->addLayout(btnRow);

  connect(backBtn, &QPushButton::clicked, this, &SettingsView::back_clicked);
  connect(saveBtn, &QPushButton::clicked, this, [this]() { emit save_clicked(host(), port()); });
}

void SettingsView::set_config(QString host, int port) {
  hostEdit_->setText(std::move(host));
  portSpin_->setValue(port);
}

QString SettingsView::host() const {
  return hostEdit_->text().trimmed();
}

int SettingsView::port() const {
  return portSpin_->value();
}

}  // namespace chat::client

