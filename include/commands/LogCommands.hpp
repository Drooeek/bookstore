#pragma once

#include <stack>
#include "../manager/LogsManager.hpp"

enum class LogCommandType : int {
    SHOW_FINANCE,
    LOG,
    REPORT_FINANCE,
    REPORT_EMPLOYEE
};

struct LogCommand {
    LogCommandType type  = LogCommandType::SHOW_FINANCE;
    long long count      = 0;   // -1 表示全部
};

class LogCommands {
public:
    bool execute(const LogCommand &command,
                 std::stack<LoginFrame> &login_stack,
                 LogsManager &logs_manager);
};