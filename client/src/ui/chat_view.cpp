#include "client/ui/chat_view.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>

namespace chat::client {

ChatView::ChatView(QWidget* parent) : QWidget(parent) {
  auto* root = new QHBoxLayout(this);

  // Left: users + actions
  auto* left = new QVBoxLayout();
  auto* actions = new QHBoxLayout();
  auto* settingsBtn = new QPushButton("Settings");
  auto* logoutBtn = new QPushButton("Logout");
  actions->addWidget(settingsBtn);
  actions->addWidget(logoutBtn);

  statusLabel_ = new QLabel("Disconnected");
  statusLabel_->setWordWrap(true);
  usersList_ = new QListWidget();

  left->addLayout(actions);
  left->addWidget(statusLabel_);
  left->addWidget(new QLabel("Online users"));
  left->addWidget(usersList_, 1);

  // Right: tabs
  auto* tabs = new QTabWidget();

  // Public tab
  auto* publicTab = new QWidget();
  auto* pubLayout = new QVBoxLayout(publicTab);
  publicLog_ = new QListWidget();
  auto* pubSendRow = new QHBoxLayout();
  publicInput_ = new QLineEdit();
  publicInput_->setPlaceholderText("Type a public message...");
  publicSend_ = new QPushButton("Send");
  pubSendRow->addWidget(publicInput_, 1);
  pubSendRow->addWidget(publicSend_);
  pubLayout->addWidget(publicLog_, 1);
  pubLayout->addLayout(pubSendRow);

  // Private tab
  auto* privateTab = new QWidget();
  auto* priLayout = new QVBoxLayout(privateTab);
  privateLog_ = new QListWidget();
  auto* priTargetRow = new QHBoxLayout();
  privateTarget_ = new QLineEdit();
  privateTarget_->setPlaceholderText("Target username");
  auto* useSelected = new QPushButton("Use selected");
  priTargetRow->addWidget(privateTarget_, 1);
  priTargetRow->addWidget(useSelected);
  auto* priSendRow = new QHBoxLayout();
  privateInput_ = new QLineEdit();
  privateInput_->setPlaceholderText("Type a private message...");
  privateSend_ = new QPushButton("Send");
  priSendRow->addWidget(privateInput_, 1);
  priSendRow->addWidget(privateSend_);
  priLayout->addLayout(priTargetRow);
  priLayout->addWidget(privateLog_, 1);
  priLayout->addLayout(priSendRow);

  // Groups tab
  auto* groupTab = new QWidget();
  auto* gLayout = new QVBoxLayout(groupTab);
  groupLog_ = new QListWidget();
  auto* gTopRow = new QHBoxLayout();
  groupName_ = new QLineEdit();
  groupName_->setPlaceholderText("Group name");
  groupCreate_ = new QPushButton("Create");
  groupJoin_ = new QPushButton("Join");
  groupLeave_ = new QPushButton("Leave");
  gTopRow->addWidget(groupName_, 1);
  gTopRow->addWidget(groupCreate_);
  gTopRow->addWidget(groupJoin_);
  gTopRow->addWidget(groupLeave_);

  auto* gSendRow = new QHBoxLayout();
  groupInput_ = new QLineEdit();
  groupInput_->setPlaceholderText("Type a group message...");
  groupSend_ = new QPushButton("Send");
  gSendRow->addWidget(groupInput_, 1);
  gSendRow->addWidget(groupSend_);

  gLayout->addLayout(gTopRow);
  gLayout->addWidget(groupLog_, 1);
  gLayout->addLayout(gSendRow);

  tabs->addTab(publicTab, "Public");
  tabs->addTab(privateTab, "Private");
  tabs->addTab(groupTab, "Groups");

  root->addLayout(left, 1);
  root->addWidget(tabs, 3);

  connect(settingsBtn, &QPushButton::clicked, this, &ChatView::open_settings);
  connect(logoutBtn, &QPushButton::clicked, this, &ChatView::logout);

  connect(useSelected, &QPushButton::clicked, this, [this]() {
    const auto* item = usersList_->currentItem();
    if (!item) return;
    privateTarget_->setText(item->text());
  });

  wire_actions();
}

void ChatView::wire_actions() {
  connect(publicSend_, &QPushButton::clicked, this, [this]() { emit send_public(publicInput_->text()); publicInput_->clear(); });
  connect(publicInput_, &QLineEdit::returnPressed, this, [this]() { emit send_public(publicInput_->text()); publicInput_->clear(); });

  connect(privateSend_, &QPushButton::clicked, this, [this]() {
    emit send_private(privateTarget_->text(), privateInput_->text());
    privateInput_->clear();
  });
  connect(privateInput_, &QLineEdit::returnPressed, this, [this]() {
    emit send_private(privateTarget_->text(), privateInput_->text());
    privateInput_->clear();
  });

  connect(groupCreate_, &QPushButton::clicked, this, [this]() { emit create_group(groupName_->text()); });
  connect(groupJoin_, &QPushButton::clicked, this, [this]() { emit join_group(groupName_->text()); });
  connect(groupLeave_, &QPushButton::clicked, this, [this]() { emit leave_group(groupName_->text()); });

  connect(groupSend_, &QPushButton::clicked, this, [this]() {
    emit send_group(groupName_->text(), groupInput_->text());
    groupInput_->clear();
  });
  connect(groupInput_, &QLineEdit::returnPressed, this, [this]() {
    emit send_group(groupName_->text(), groupInput_->text());
    groupInput_->clear();
  });
}

void ChatView::set_username(QString username) {
  username_ = std::move(username);
}

void ChatView::set_status(QString text) {
  statusLabel_->setText(text);
}

void ChatView::set_users(QStringList users) {
  usersList_->clear();
  for (const auto& u : users) {
    if (!username_.isEmpty() && u == username_) continue;
    usersList_->addItem(u);
  }
}

QString ChatView::fmt_line(QString ts, QString who, QString text) {
  if (ts.isEmpty()) ts = "--";
  return "[" + ts + "] " + who + ": " + text;
}

void ChatView::add_public_message(QString line) {
  publicLog_->addItem(std::move(line));
  publicLog_->scrollToBottom();
}

void ChatView::add_private_message(QString line) {
  privateLog_->addItem(std::move(line));
  privateLog_->scrollToBottom();
}

void ChatView::add_group_message(QString /*group*/, QString line) {
  groupLog_->addItem(std::move(line));
  groupLog_->scrollToBottom();
}

}  // namespace chat::client

