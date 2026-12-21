#pragma once

#include <string>
#include "../commands/BookCommands.hpp"

class BookParser {
public:
    static void parse(const std::vector<std::string> &tokens, BookCommand &command);
};