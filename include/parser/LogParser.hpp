#pragma once

#include <string>
#include "../commands/LogCommands.hpp"

class LogParser {
public:
    static void parse(const std::vector<std::string> &tokens, LogCommand &command);
};