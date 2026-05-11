#include <iostream>
#include <boost/asio.hpp>
#include <thread>
#include "server_logic.h"
using boost::asio::ip::tcp;

void session(tcp::socket sock) {
    try {
        ServerLogic logic;
        std::cout << "Client connected!" << std::endl;

        for (;;) {
            char data[2048];
            boost::system::error_code error;
            size_t length = sock.read_some(boost::asio::buffer(data), error);
            if (error == boost::asio::error::eof) {
                std::cout << "Client disconnected normally." << std::endl;
                break; 
            } else if (error) {
                throw boost::system::system_error(error);
            }

            std::string request(data, length);
            
            std::string response = logic.processMessage(request);
            
            boost::asio::write(sock, boost::asio::buffer(response));
        }
    } catch (std::exception& e) {
        std::cerr << "Session Exception: " << e.what() << "\n";
    }
}

int main() {
    try {
        boost::asio::io_context io_context;
        tcp::acceptor acceptor(io_context, tcp::endpoint(tcp::v4(), 54321));
        std::cout << "Server started! Listening on port 54321..." << std::endl;

        for (;;) {
            std::thread(session, acceptor.accept()).detach();
        }
    } catch (std::exception& e) {
        std::cerr << "Main Exception: " << e.what() << "\n";
    }

    return 0;
}
