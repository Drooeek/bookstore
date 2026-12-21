#pragma once

#include "../manager/LogsManager.hpp"

enum class LogCommandType : int {
    SHOW_FINANCE,
    LOG,
    REPORT_FINANCE,
    REPORT_EMPLOYEE
};

namespace LogMask {
    const unsigned int COUNT = 1u << 0;
}

struct LogCommand {
    unsigned int mask    = 0;
    LogCommandType type  = LogCommandType::SHOW_FINANCE;
    long long count      = 0;
};

class LogCommands {
public:
    void execute(const LogCommand &command,
                 LoginStack &login_stack,
                 LogsManager &logs_manager);
};