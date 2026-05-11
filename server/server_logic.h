#ifndef SERVER_LOGIC_H
#define SERVER_LOGIC_H

#include <string>
#include "server_state.h"

class ServerLogic {
public:
    static std::string processMessage(const std::string& rawJson, ServerState& state, void* currentSocket);

private:
    static std::string getJsonValue(const std::string& json, const std::string& key);
};

#endif
