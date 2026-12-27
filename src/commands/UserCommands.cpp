#include "commands/UserCommands.hpp"
#include "utils/Error.hpp"
#include <cstdio>
#include <cstring>

void UserCommands::execute(const UserCommand &command,
                           LoginStack &login_stack,
                           UsersManager &users_manager,
                           LogsManager &logs_manager) {
    LoginFrame current_user{};
    if (!login_stack.empty()) {
        current_user = login_stack.top(); 
    }

    switch (command.type) {
        case UserCommandType::kSu : {
            Account account{};
            if(!users_manager.findByUserID(command.userid, account)) {
                throw Error("user not found");
            }
            if (command.mask & UserMask::kPassword) {
                if (strcmp(command.password, account.password) != 0) {
                    throw Error("incorrect password");
                }
                LoginFrame loginer{};
                strcpy(loginer.userid, account.userid);
                loginer.privilege = account.privilege;
                login_stack.push(loginer);
            } else {
                if (current_user.privilege <= account.privilege) {
                    throw Error("password required");
                }
                LoginFrame loginer{};
                strcpy(loginer.userid, account.userid);
                loginer.privilege = account.privilege;
                login_stack.push(loginer);
            }

            OperationRecord record{};
            strcpy(record.userid, current_user.userid);
            strcpy(record.operation, "su");
            sprintf(record.detail, "userid=%s", command.userid);
            logs_manager.appendOperation(record);

            break;
        }
        case UserCommandType::kLogout : {
            if (login_stack.empty()) {
                throw Error("no login account");
            }
            if (current_user.privilege < 1) {
                throw Error("permission denied");
            }
            login_stack.pop();

            OperationRecord record{};
            strcpy(record.userid, current_user.userid);
            strcpy(record.operation, "logout");
            logs_manager.appendOperation(record);

            break;
        }
        case UserCommandType::kRegister : {
            Account account{};
            strcpy(account.userid, command.userid);
            strcpy(account.password, command.password);
            strcpy(account.username, command.username);
            account.privilege = 1;
            if(!users_manager.addUser(account)) {
                throw Error("user exists");
            }

            OperationRecord record{};
            strcpy(record.userid, current_user.userid);
            strcpy(record.operation, "register");
            sprintf(record.detail, "userid=%s|password=%s|username=%s",
                    command.userid, command.password, command.username);
            logs_manager.appendOperation(record);

            break;
        }
        case UserCommandType::kPasswd : {
            if (current_user.privilege < 1) {
                throw Error("permission denied");
            }
            Account account{};
            if (!users_manager.findByUserID(command.userid, account)) {
                throw Error("user not found");
            }
            if (command.mask & UserMask::kPassword) {
                if (strcmp(command.password, account.password) != 0) {
                    throw Error("incorrect password");
                }
                strcpy(account.password, command.new_password);
                users_manager.updateUser(account);
            } else {
                if (current_user.privilege < 7) {
                    throw Error("password required");
                }
                strcpy(account.password, command.new_password);
                users_manager.updateUser(account);
            }

            OperationRecord record{};
            strcpy(record.userid, current_user.userid);
            strcpy(record.operation, "passwd");
            sprintf(record.detail, "userid=%s|newpassword=%s",
                    command.userid, command.new_password);
            logs_manager.appendOperation(record);

            break;
        }
        case UserCommandType::kUseradd : {
            if (current_user.privilege < 3 || current_user.privilege <= command.privilege) {
                throw Error("permission denied");
            }
            Account account{};
            strcpy(account.userid, command.userid);
            strcpy(account.password, command.password);
            strcpy(account.username, command.username);
            account.privilege = command.privilege;
            if(!users_manager.addUser(account)) {
                throw Error("user exists");
            }

            OperationRecord record{};
            strcpy(record.userid, current_user.userid);
            strcpy(record.operation, "useradd");
            sprintf(record.detail, "userid=%s|password=%s|privilege=%d|username=%s",
                    command.userid, command.password, command.privilege, command.username);
            logs_manager.appendOperation(record);

            break;            
        }
        case UserCommandType::kDelete : {
            if (current_user.privilege < 7) {
                throw Error("permission denied");
            }
            if (login_stack.isLoggedIn(command.userid)) {
                throw Error("user logging in");
            }
            if (!users_manager.removeUser(command.userid)) {
                throw Error("user not found");
            }

            OperationRecord record{};
            strcpy(record.userid, current_user.userid);
            strcpy(record.operation, "delete");
            sprintf(record.detail, "userid=%s", command.userid);
            logs_manager.appendOperation(record);

            break;
        }
        case UserCommandType::kClear : {
            if (current_user.privilege < 7) {
                throw Error("permission denied");
            }
            users_manager.clear();

            break;
        }
    }
}