#include <iostream>
#include <boost/asio.hpp>
#include <memory>
#include <vector>
#include "server_state.h"
#include "server_logic.h"

using boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
public:
    Session(tcp::socket socket, ServerState& state)
        : socket_(std::move(socket)), state_(state) {}

    void start() {
        do_read();
    }

private:
    void do_read() {
        auto self(shared_from_this());
        boost::asio::async_read_until(socket_, buffer_, '\n',
            [this, self](boost::system::error_code ec, std::size_t length) {
                if (!ec) {
                    std::string msg;
                    std::istream is(&buffer_);
                    std::getline(is, msg);

                    if (!msg.empty()) {
                        std::string response = ServerLogic::processMessage(msg, state_, &socket_);
                        
                        if (!response.empty()) {
                            do_write(response + "\n");
                        }
                    }
                    do_read();
                } else {
                    // Remove client from list on disconnect
                    std::cout << "[SERVER] Client disconnected." << std::endl;
                    socket_.close();
                }
            });
    }

    void do_write(const std::string& msg) {
        auto self(shared_from_this());
        boost::asio::async_write(socket_, boost::asio::buffer(msg),
            [this, self](boost::system::error_code ec, std::size_t /*length*/) {
                if (ec) {
                    socket_.close();
                }
            });
    }

    tcp::socket socket_;
    ServerState& state_;
    boost::asio::streambuf buffer_;
};

class Server {
public:
    Server(boost::asio::io_context& io_context, short port, ServerState& state)
        : acceptor_(io_context, tcp::endpoint(tcp::v4(), port)), state_(state) {
        do_accept();
    }

private:
    void do_accept() {
        acceptor_.async_accept(
            [this](boost::system::error_code ec, tcp::socket socket) {
                if (!ec) {
                    std::cout << "[SERVER] Accepted new connection from: " 
                              << socket.remote_endpoint().address().to_string() << std::endl;

                    auto socket_ptr = std::make_shared<tcp::socket>(std::move(socket));

                    {
                        std::lock_guard<std::mutex> lock(state_.state_mutex);
                        state_.clients.push_back(socket_ptr);
                    }

                    std::make_shared<Session>(std::move(*socket_ptr), state_)->start();
                }

                do_accept();
            });
    }

    tcp::acceptor acceptor_;
    ServerState& state_;
};

int main() {
    try {
        boost::asio::io_context io_context;
        ServerState state;
        
        Server s(io_context, 12345, state); // Listening on port 12345
        
        std::cout << "[SERVER] Started on port 12345..." << std::endl;
        io_context.run();
    } catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }

    return 0;
}
