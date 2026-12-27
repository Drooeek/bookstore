#pragma once

#include "manager/LogsManager.hpp"

enum class LogCommandType : int {
    kShowFinance,
    kLog,
    kReportFinance,
    kReportEmployee,
    kClear
};

namespace LogMask {
    const unsigned int COUNT = 1u << 0;
}

struct LogCommand {
    LogCommandType type  = LogCommandType::kShowFinance;
    unsigned int mask    = 0;
    long long count      = 0;
};

class LogCommands {
public:
    static void execute(const LogCommand &command,
                        LoginStack &login_stack,
                        LogsManager &logs_manager);
};