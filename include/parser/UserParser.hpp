#pragma once

#include <string>
#include "../commands/UserCommands.hpp"
#include "../utils/Utils.hpp"

class UserParser {
public:
    bool parse(const std::string &line, UserCommand &command);
};