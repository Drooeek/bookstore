#pragma once

#include <string>
#include "../commands/BookCommands.hpp"
#include "../utils/Utils.hpp"

class BookParser {
public:
    bool parse(const std::string &line, BookCommand &command);
};