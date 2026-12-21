#pragma once

#include <string>
#include "../commands/UserCommands.hpp"

class UserParser {
public:
    static void parse(const std::vector<std::string> &tokens, UserCommand &out);
};