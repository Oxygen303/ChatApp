#ifndef SERVER_STATE_H
#define SERVER_STATE_H

#include <string>
#include <map>
#include <mutex>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

struct ServerState {
    std::map<std::string, tcp::socket*> online_users;
    
    std::mutex state_mutex;

    void broadcast(const std::string& message) {
        std::lock_guard<std::mutex> lock(state_mutex);
        for (auto const& [name, socket] : online_users) {
            try {
                boost::asio::write(*socket, boost::asio::buffer(message));
            } catch (...) {
            }
        }
    }
};

#endif
