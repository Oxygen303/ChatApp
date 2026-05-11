#include "client/app_controller.hpp"
#include "client/inetwork_client.hpp"

#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;

namespace {

class MockNetworkClient final : public chat::client::INetworkClient {
  Q_OBJECT

 public:
  explicit MockNetworkClient(QObject* parent = nullptr) : INetworkClient(parent) {}

  MOCK_METHOD(void, connect_to_server, (const QString& host, int port), (override));
  MOCK_METHOD(void, disconnect_from_server, (), (override));
  MOCK_METHOD(void, send_json_object, (const QString& jsonObject), (override));
};

QJsonObject parse(const QString& s) {
  const auto doc = QJsonDocument::fromJson(s.toUtf8());
  return doc.object();
}

}  // namespace

TEST(Controller, ConnectTriggersNetworkConnect) {
  int argc = 0;
  QCoreApplication app(argc, nullptr);

  MockNetworkClient net;
  chat::client::AppController c(net);
  chat::client::AppConfig cfg;
  cfg.host = "127.0.0.1";
  cfg.port = 5555;
  c.set_config(cfg);

  EXPECT_CALL(net, connect_to_server(QStringLiteral("127.0.0.1"), 5555)).Times(1);
  c.connect_and_login("alice");
}

TEST(Controller, OnConnectedSendsLoginEnvelope) {
  int argc = 0;
  QCoreApplication app(argc, nullptr);

  MockNetworkClient net;
  chat::client::AppController c(net);
  c.set_config(chat::client::AppConfig{});

  c.connect_and_login("alice");

  EXPECT_CALL(net, send_json_object(_)).WillOnce(Invoke([](const QString& json) {
    const auto obj = parse(json);
    EXPECT_EQ(obj.value("type").toString(), "login");
    const auto payload = obj.value("payload").toObject();
    EXPECT_EQ(payload.value("username").toString(), "alice");
  }));

  emit net.connected();
}

TEST(Controller, UserListUpdatesSignal) {
  int argc = 0;
  QCoreApplication app(argc, nullptr);

  MockNetworkClient net;
  chat::client::AppController c(net);
  QStringList received;
  QObject::connect(&c, &chat::client::AppController::user_list_updated, &app, [&](QStringList users) { received = users; });

  const QString msg = R"({"type":"user_list","timestamp":"x","payload":{"users":["alice","bob"]}})";
  emit net.message_received(msg);
  ASSERT_EQ(received.size(), 2);
  EXPECT_EQ(received[0], "alice");
  EXPECT_EQ(received[1], "bob");
}

#include "test_controller.moc"

