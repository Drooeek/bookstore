#include "commands/LogCommands.hpp"
#include "utils/Error.hpp"

void LogCommands::execute(const LogCommand &command,
                          LoginStack &login_stack,
                          LogsManager &logs_manager) {
    LoginFrame current_user{};
    if (!login_stack.empty()) {
        current_user = login_stack.top(); 
    }
    if (current_user.privilege < 7) {
        throw Error("permission denied");
    }

    switch (command.type) {
        case LogCommandType::kShowFinance : {
            if (command.mask & LogMask::COUNT) {
                if (!logs_manager.showLastFinance(command.count)) {
                    throw Error("bad count");
                }
            } else {
                logs_manager.showAllFinance();
            }
            break;
        }
        case LogCommandType::kReportFinance : {
            logs_manager.reportFinance();
            break;
        }
        case LogCommandType::kReportEmployee : {
            logs_manager.reportEmployee();
            break;
        }
        case LogCommandType::kLog : {
            logs_manager.reportOperation();
            break;
        }
        case LogCommandType::kClear : {
            if (current_user.privilege < 7) {
                throw Error("permission denied");
            }
            logs_manager.clear();

            break;
        }
    }
}