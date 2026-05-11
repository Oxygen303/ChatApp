#include "server_logic.h"

std::string ServerLogic::processMessage(const std::string& rawJson) {
    std::string type = getJsonValue(rawJson, "type");
    std::string user = getJsonValue(rawJson, "sender");
    if (type == "status" || type == "login") {
        std::string response = "{\"type\":\"login_res\",\"success\":true,\"message\":\"Welcome ";
        response = response + user + "\"}";
        return response;
    } 
    if (type == "chat") {
        return rawJson; 
    }
    return "{\"error\":\"unknown_type\"}";
}

std::string ServerLogic::getJsonValue(const std::string& json, const std::string& key) {
    std::string searchKey = "\"" + key + "\"";
    size_t keyPos = json.find(searchKey);
    if (keyPos > json.length()) {
        return "";
    }
    size_t colonPos = json.find(":", keyPos);    
    size_t firstQuote = json.find("\"", colonPos);
    size_t lastQuote = json.find("\"", firstQuote + 1);
    if (firstQuote != std::string::npos && lastQuote != std::string::npos) {
        return json.substr(firstQuote + 1, lastQuote - firstQuote - 1);
    }

    return "";
}
