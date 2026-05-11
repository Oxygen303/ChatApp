#ifndef SERVER_LOGIC_H
#define SERVER_LOGIC_H

#include <string>
#include <boost/asio.hpp>
#include "server_state.h"

class ServerLogic {
public:
    std::string processMessage(const std::string& rawJson);

private:
    std::string getJsonValue(const std::string& json, const std::string& key);
};

#endif
