#include <iostream>
#include <boost/asio.hpp>
#include <thread>
#include "server_logic.h"
#include "server_state.h"
using boost::asio::ip::tcp;

ServerState global_state;

void session(tcp::socket sock) {
    try {
        ServerLogic logic;
        for (;;) {
            char data[2048];
            boost::system::error_code error;
            
            size_t length = sock.read_some(boost::asio::buffer(data), error);
            
            if (error == boost::asio::error::eof) break; 
            else if (error) throw boost::system::system_error(error);

            std::string request(data, length);
            
            std::string response = logic.processMessage(request, global_state, &sock);
            
            if (!response.empty()) {
                boost::asio::write(sock, boost::asio::buffer(response));
            }
        }
    } catch (std::exception& e) {
    }
}

int main() {
    try {
        boost::asio::io_context io_context;
        tcp::acceptor acceptor(io_context, tcp::endpoint(tcp::v4(), 54321));
        
        std::cout << "Server Online - Listening on port 54321" << std::endl;

        for (;;) {
            std::thread(session, acceptor.accept()).detach();
        }
    } catch (std::exception& e) {
        std::cerr << "Main Error: " << e.what() << std::endl;
    }
    return 0;
}
