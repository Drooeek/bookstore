#include "../../include/commands/UserCommands.hpp"
#include "../../include/utils/Error.hpp"
#include <cstring>

void UserCommands::execute(const UserCommand &command,
                 LoginStack &login_stack,
                 UsersManager &users_manager,
                 LogsManager &logs_manager) {
    int current_privilege = 0;
    if (!login_stack.empty()) {
        current_privilege = login_stack.top().privilege;
    }
    switch (command.type) {
        case UserCommandType::SU : {
            Account account{};
            if(!users_manager.findByUserID(command.userid, account)) {
                throw Error("user not found");
            }
            if (command.mask & UserMask::PASSWORD) {
                if (std::strcmp(command.password, account.password) != 0) {
                    throw Error("incorrect password");
                }
                LoginFrame loginer{};
                std::strcpy(loginer.userid, account.userid);
                loginer.privilege = account.privilege;
                login_stack.push(loginer);
            } else {
                if (current_privilege <= account.privilege) {
                    throw Error("password required");
                }
                LoginFrame loginer{};
                std::strcpy(loginer.userid, account.userid);
                loginer.privilege = account.privilege;
                login_stack.push(loginer);
            }
            break;
        }
        case UserCommandType::LOGOUT : {
            if (login_stack.empty()) {
                throw Error("no login account");
            }
            if (current_privilege < 1) {
                throw Error("insufficient privilege");
            }
            login_stack.pop();
            break;
        }
        case UserCommandType::REGISTER : {
            Account account{};
            strcpy(account.userid, command.userid);
            strcpy(account.password, command.password);
            strcpy(account.username, command.username);
            account.privilege = 1;
            if(!users_manager.addUser(account)) {
                throw Error("user exists");
            }
            break;
        }
        case UserCommandType::PASSWD : {
            if (current_privilege < 1) {
                throw Error("insufficient privilege");
            }
            Account account{};
            if (!users_manager.findByUserID(command.userid, account)) {
                throw Error("user not found");
            }
            if (command.mask & UserMask::PASSWORD) {
                if (std::strcmp(command.password, account.password) != 0) {
                    throw Error("incorrect password");
                }
                strcpy(account.password, command.new_password);
                users_manager.updateUser(account);
            } else {
                if (current_privilege < 7) {
                    throw Error("password required");
                }
                strcpy(account.password, command.new_password);
                users_manager.updateUser(account);
            }
            break;
        }
        case UserCommandType::USERADD : {
            if (current_privilege < 3 || current_privilege <= command.privilege) {
                throw Error("insufficient privilege");
            }
            Account account{};
            strcpy(account.userid, command.userid);
            strcpy(account.password, command.password);
            strcpy(account.username, command.username);
            account.privilege = command.privilege;
            if(!users_manager.addUser(account)) {
                throw Error("user exists");
            }
            break;            
        }
        case UserCommandType::DELETE : {
            if (current_privilege < 7) {
                throw Error("insufficient privilege");
            }
            if (login_stack.isLoggedIn(command.userid)) {
                throw Error("user logging in");
            }
            if (!users_manager.removeUser(command.userid)) {
                throw Error("user not found");
            }
            break; 
        }
    }
}