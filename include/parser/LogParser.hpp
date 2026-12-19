#pragma once

#include <string>
#include "../commands/LogCommands.hpp"
#include "../utils/Utils.hpp"

class LogParser {
public:
    bool parse(const std::string &line, LogCommand &command);
};