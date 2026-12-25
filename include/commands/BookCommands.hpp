#pragma once

#include "../manager/BooksManager.hpp"
#include "../manager/LogsManager.hpp"

enum class BookCommandType {
    SHOW, BUY, SELECT, MODIFY, IMPORT
};

namespace BookMask {
    constexpr unsigned int ISBN     = 1u << 0;
    constexpr unsigned int NAME     = 1u << 1;
    constexpr unsigned int AUTHOR   = 1u << 2;
    constexpr unsigned int KEYWORD  = 1u << 3;
    constexpr unsigned int QUANTITY = 1u << 4;
    constexpr unsigned int PRICE    = 1u << 5;
};

struct BookCommand {
    BookCommandType type  = BookCommandType::SHOW;
    unsigned int mask    = 0;
    char isbn[21]        = {};
    char name[241]        = {};
    char author[241]      = {};
    char keyword[241]     = {};
    long long quantity   = 0;
    long long price      = 0;
    long long total_cost = 0;
};

class BookCommands {
public:
    static void execute(const BookCommand &command,
                        LoginStack &login_stack,
                        BooksManager &books_manager,
                        LogsManager &logs_manager);
};