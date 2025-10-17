#pragma once

#include <Connection.h>
#include <memory>
#include <string>

namespace cli {
class Context {
public:
    std::unique_ptr<Connection> connection;
    std::string currentGameId;
    bool shouldExit = false;
    
    Context() {
        connection = std::make_unique<Connection>();
    }
};
} // namespace cli
