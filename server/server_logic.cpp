#include "server_logic.h"
#include <iostream>

std::string ServerLogic::processMessage(const std::string& rawJson, ServerState& state, boost::asio::ip::tcp::socket* currentSocket) {
    std::string type = getJsonValue(rawJson, "type");
    std::string user = getJsonValue(rawJson, "sender");

    if (type == "status" || type == "login") {
        {
            std::lock_guard<std::mutex> lock(state.state_mutex);
            state.online_users[user] = currentSocket;
        }
        std::cout << "[LOG] " << user << " joined the chat." << std::endl;
        
        return "{\"type\":\"login_res\",\"success\":true,\"message\":\"Welcome " + user + "\"}";
    } 
    
    if (type == "chat") {
        std::cout << "[CHAT] " << user << ": " << getJsonValue(rawJson, "message") << std::endl;
        state.broadcast(rawJson);
        return "";
    }

    return "{\"error\":\"unknown_type\"}";
}

std::string ServerLogic::getJsonValue(const std::string& json, const std::string& key) {
    std::string searchKey = "\"" + key + "\"";
    size_t keyPos = json.find(searchKey);
    
    if (keyPos > json.length()) return "";

    size_t colonPos = json.find(":", keyPos);
    size_t firstQuote = json.find("\"", colonPos);
    size_t lastQuote = json.find("\"", firstQuote + 1);

    if (firstQuote < json.length() && lastQuote < json.length()) {
        return json.substr(firstQuote + 1, lastQuote - firstQuote - 1);
    }
    return "";
}
