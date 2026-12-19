#pragma once

#include <stack>
#include "../manager/UsersManager.hpp"
#include "../manager/LogsManager.hpp"

enum class UserCommandType : int {
    SU,
    LOGOUT,
    REGISTER,
    PASSWD,
    USERADD,
    DELETE
};

struct UserCommand {
    UserCommandType type   = UserCommandType::SU;
    char userid[31]        = {};
    char password[31]      = {};
    char new_password[31]  = {};
    char username[31]      = {};
    int privilege          = 0;
};

class UserCommands {
public:
    bool execute(const UserCommand &command,
                 std::stack<LoginFrame> &login_stack,
                 UsersManager &users_manager,
                 LogsManager &logs_manager);
};