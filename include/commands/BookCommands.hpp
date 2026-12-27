#pragma once

#include "manager/BooksManager.hpp"
#include "manager/LogsManager.hpp"

enum class BookCommandType {
    kShow,
    kBuy,
    kSelect,
    kModify,
    kImport,
    kClear
};

namespace BookMask {
    constexpr unsigned int kISBN     = 1u << 0;
    constexpr unsigned int kName     = 1u << 1;
    constexpr unsigned int kAuthor   = 1u << 2;
    constexpr unsigned int kKeyword  = 1u << 3;
    constexpr unsigned int kQuantity = 1u << 4;
    constexpr unsigned int kPrice   = 1u << 5;
};

struct BookCommand {
    BookCommandType type  = BookCommandType::kShow;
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