#ifndef SERVER_STATE_H
#define SERVER_STATE_H

#include <map>
#include <string>
#include <vector>
#include <mutex>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

struct ServerState {
    std::mutex state_mutex;
    std::map<std::string, void*> online_users;
    std::vector<std::shared_ptr<tcp::socket>> clients;

    void broadcast(const std::string& message) {
        std::lock_guard<std::mutex> lock(state_mutex);
        std::string formattedMessage = message + "\n";
        
        for (auto& socket : clients) {
            if (socket->is_open()) {
                boost::asio::write(*socket, boost::asio::buffer(formattedMessage));
            }
        }
    }
};

#endif
