#include "client/app_controller.hpp"
#include "client/network/qt_network_client.hpp"
#include "client/ui/main_window.hpp"

#include <QApplication>

int main(int argc, char** argv) {
  QApplication app(argc, argv);

  chat::client::QtNetworkClient net;
  chat::client::AppController controller(net);
  chat::client::MainWindow win(controller);
  win.show();

  return QApplication::exec();
}

