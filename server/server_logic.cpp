#include "server_logic.h"
#include <iostream>
#include <mutex>

std::string ServerLogic::processMessage(const std::string& rawJson, ServerState& state, void* currentSocket) {
    std::string type = getJsonValue(rawJson, "type");
    std::string user = getJsonValue(rawJson, "sender");

    if (type == "login" || type == "status") {
        {
            std::lock_guard<std::mutex> lock(state.state_mutex);
            state.online_users[user] = currentSocket;
        }
        std::cout << "[LOG] " << (user.empty() ? "Unknown" : user) << " joined the chat." << std::endl;
        return "{\"type\":\"login_res\",\"success\":true,\"message\":\"Welcome " + user + "\"}";
    }

    if (type == "message" || type == "chat") {
        std::string content = getJsonValue(rawJson, "content");
        std::cout << "[CHAT] " << user << ": " << content << std::endl;

        state.broadcast(rawJson); 
        
        return ""; // Return empty so we don't send a duplicate to the sender
    }

    return "{\"error\":\"unknown_type\"}";
}

std::string ServerLogic::getJsonValue(const std::string& json, const std::string& key) {
    std::string searchKey = "\"" + key + "\":";
    size_t keyPos = json.find(searchKey);
    if (keyPos == std::string::npos) return "";

    size_t valStart = json.find("\"", keyPos + searchKey.length());
    if (valStart == std::string::npos) return "";
    
    size_t valEnd = json.find("\"", valStart + 1);
    if (valEnd == std::string::npos) return "";

    return json.substr(valStart + 1, valEnd - valStart - 1);
}
