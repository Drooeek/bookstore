#pragma once

#include "manager/UsersManager.hpp"
#include "manager/LogsManager.hpp"

enum class UserCommandType : int {
    kSu,
    kLogout,
    kRegister,
    kPasswd,
    kUseradd,
    kDelete,
    kClear
};

namespace UserMask {
    constexpr unsigned int kPassword = 1u << 0;
}

struct UserCommand {
    UserCommandType type   = UserCommandType::kSu;
    unsigned int mask      = 0;
    char userid[31]        = {};
    char password[31]      = {};
    char new_password[31]  = {};
    char username[31]      = {};
    int privilege          = 0;
};

class UserCommands {
public:
    static void execute(const UserCommand &command,
                 LoginStack &login_stack,
                 UsersManager &users_manager,
                 LogsManager &logs_manager);
};