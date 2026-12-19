#pragma once

#include <stack>
#include "../manager/BooksManager.hpp"
#include "../manager/LogsManager.hpp"

enum class BookCommandType {
    SHOW, BUY, SELECT, MODIFY, IMPORT
};

enum BookMask : unsigned int {
    ISBN     = 1u << 0,
    NAME     = 1u << 1,
    AUTHOR   = 1u << 2,
    KEYWORD  = 1u << 3,
    QUANTITY = 1u << 4,
    PRICE    = 1u << 5
};

struct BookCommand {
    BookCommandType type  = BookCommandType::SHOW;
    unsigned int mask    = 0;
    char isbn[21]        = {};
    char name[61]        = {};
    char author[61]      = {};
    char keyword[61]     = {};
    long long quantity   = 0;
    long long price      = 0;
    long long total_cost = 0;
};

class BookCommands {
public:
    bool execute(const BookCommand &command,
                 std::stack<LoginFrame> &login_stack,
                 BooksManager &books_manager,
                 LogsManager &logs_manager);
};