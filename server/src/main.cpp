#include "server/chat_server.hpp"
#include "server/persistence_sqlite.hpp"

#include <boost/asio.hpp>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

std::uint16_t parse_port(int argc, char** argv) {
  std::uint16_t port = 5555;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--port" && i + 1 < argc) {
      port = static_cast<std::uint16_t>(std::stoi(argv[++i]));
    }
  }
  return port;
}

std::string parse_db_path(int argc, char** argv) {
  std::string path = "chat.db";
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--db" && i + 1 < argc) {
      path = argv[++i];
    }
  }
  return path;
}

}  // namespace

int main(int argc, char** argv) {
  const auto port = parse_port(argc, argv);
  boost::asio::io_context io;

  chat::server::ChatServer server(io, port);

#if defined(CHAT_ENABLE_DB)
  try {
    auto persistence = std::make_shared<chat::server::SqlitePersistence>(parse_db_path(argc, argv));
    persistence->init();
    server.state().set_persistence(persistence);
    std::cout << "DB enabled: " << parse_db_path(argc, argv) << "\n";
  } catch (const std::exception& e) {
    std::cerr << "DB init failed, continuing without persistence: " << e.what() << "\n";
  }
#endif

  server.start();
  std::cout << "Chat server listening on port " << port << "\n";
  io.run();
  return 0;
}

