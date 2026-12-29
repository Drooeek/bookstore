#include <iostream>
#include <string>
#include <vector>

#include "../include/parser/UserParser.hpp"
#include "../include/parser/BookParser.hpp"
#include "../include/parser/LogParser.hpp"
#include "../include/commands/UserCommands.hpp"
#include "../include/commands/BookCommands.hpp"
#include "../include/commands/LogCommands.hpp"
#include "../include/manager/UsersManager.hpp"
#include "../include/manager/BooksManager.hpp"
#include "../include/manager/LogsManager.hpp"
#include "../include/utils/Error.hpp"
#include "../include/utils/Utils.hpp"

int main() {
    UsersManager users_manager;
    BooksManager books_manager;
    LogsManager logs_manager;

    LoginStack login_stack;

    std::string line;

    while (std::getline(std::cin, line)) {

        std::vector<std::string> plain_tokens = Utils::splitBySpace(line);

        if (plain_tokens.empty()) continue;

        const std::string &op = plain_tokens[0];
        std::vector<std::string> tokens =
            (op == "show" || op == "buy" || op == "select" ||
             op == "modify" || op == "import")
                ? Utils::split(line)
                : std::move(plain_tokens);

        try {
            if (op == "quit" || op == "exit") break;

            if (op == "show" && tokens.size() >= 2 && tokens[1] == "finance") {
                LogCommand command;
                LogParser::parse(tokens, command);
                LogCommands::execute(
                    command,
                    login_stack,
                    logs_manager
                );
                continue;
            }

            if (op == "su" ||
                op == "logout" ||
                op == "register" ||
                op == "passwd" ||
                op == "useradd" ||
                op == "delete") {

                UserCommand command;
                UserParser::parse(tokens, command);
                UserCommands::execute(
                    command,
                    login_stack,
                    users_manager,
                    logs_manager
                );
            }
            else if (op == "show" ||
                     op == "buy" ||
                     op == "select" ||
                     op == "modify" ||
                     op == "import") {

                BookCommand command;
                BookParser::parse(tokens, command);
                BookCommands::execute(
                    command,
                    login_stack,
                    books_manager,
                    logs_manager
                );
            }
            else if (op == "log" || op == "report") {
                LogCommand command;
                LogParser::parse(tokens, command);
                LogCommands::execute(
                    command,
                    login_stack,
                    logs_manager
                );
            }
            else if (op == "clear") {
                UserCommand command1;
                UserParser::parse(tokens, command1);
                UserCommands::execute(
                    command1,
                    login_stack,
                    users_manager,
                    logs_manager
                );
                BookCommand command2;
                BookParser::parse(tokens, command2);
                BookCommands::execute(
                    command2,
                    login_stack,
                    books_manager,
                    logs_manager
                );
                LogCommand command3;
                LogParser::parse(tokens, command3);
                LogCommands::execute(
                    command3,
                    login_stack,
                    logs_manager
                );
            }
            else {
                throw Error("bad operation");
            }
        }
        catch (const Error &error) {
            std::cout << "Invalid" << '\n';
        }
    }
    
    return 0;
}
