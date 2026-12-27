#include "parser/UserParser.hpp"
#include "utils/Error.hpp"
#include "utils/Utils.hpp"
#include "commands/UserCommands.hpp"
#include <cstring>

void UserParser::parse(const std::vector<std::string> &tokens, UserCommand &out) {
    out = UserCommand{};

    if (tokens[0] == "su") {
        out.type = UserCommandType::kSu;
        if (tokens.size() != 2 && tokens.size() != 3) throw Error("bad su format");

        if (!Utils::isValidUserId(tokens[1])) throw Error("bad userid");
        strcpy(out.userid, tokens[1].c_str());

        if (tokens.size() == 3) {
            if (!Utils::isValidPassword(tokens[2])) throw Error("bad password");
            strcpy(out.password, tokens[2].c_str());
            out.mask |= UserMask::kPassword;
        }
    }
    else if (tokens[0] == "logout") {
        out.type = UserCommandType::kLogout;
        if (tokens.size() != 1) throw Error("bad logout format");
    }
    else if (tokens[0] == "register") {
        out.type = UserCommandType::kRegister;
        if (tokens.size() != 4) throw Error("bad register format");

        if (!Utils::isValidUserId(tokens[1])) throw Error("bad userid");
        strcpy(out.userid, tokens[1].c_str());

        if (!Utils::isValidPassword(tokens[2])) throw Error("bad password");
        strcpy(out.password, tokens[2].c_str());

        if (!Utils::isValidUsername(tokens[3])) throw Error("bad username");
        strcpy(out.username, tokens[3].c_str());
    }
    else if (tokens[0] == "passwd") {
        out.type = UserCommandType::kPasswd;

        if (tokens.size() == 3) {
            if (!Utils::isValidUserId(tokens[1])) throw Error("bad userid");
            strcpy(out.userid, tokens[1].c_str());

            if (!Utils::isValidPassword(tokens[2])) throw Error("bad new password");
            strcpy(out.new_password, tokens[2].c_str());
        }
        else if (tokens.size() == 4) {
            if (!Utils::isValidUserId(tokens[1])) throw Error("bad userid");
            strcpy(out.userid, tokens[1].c_str());

            if (!Utils::isValidPassword(tokens[2])) throw Error("bad current password");
            strcpy(out.password, tokens[2].c_str());
            out.mask |= UserMask::kPassword;

            if (!Utils::isValidPassword(tokens[3])) throw Error("bad new password");
            strcpy(out.new_password, tokens[3].c_str());
        }
        else {
            throw Error("bad passwd format");
        }
    }
    else if (tokens[0] == "useradd") {
        out.type = UserCommandType::kUseradd;
        if (tokens.size() != 5) throw Error("bad useradd format");

        if (!Utils::isValidUserId(tokens[1])) throw Error("bad userid");
        strcpy(out.userid, tokens[1].c_str());

        if (!Utils::isValidPassword(tokens[2])) throw Error("bad password");
        strcpy(out.password, tokens[2].c_str());

        if (!Utils::isValidPrivilege(tokens[3])) throw Error("bad privilege");
        out.privilege = tokens[3][0] - '0';

        if (!Utils::isValidUsername(tokens[4])) throw Error("bad username");
        strcpy(out.username, tokens[4].c_str());
    }
    else if (tokens[0] == "delete") {
        out.type = UserCommandType::kDelete;
        if (tokens.size() != 2) throw Error("bad delete format");

        if (!Utils::isValidUserId(tokens[1])) throw Error("bad userid");
        strcpy(out.userid, tokens[1].c_str());
    }
    else if (tokens[0] == "clear") {
        if (tokens.size() != 1) throw Error("bad clear format");
        out.type = UserCommandType::kClear;
    }
    else {
        throw Error("bad operation");
    }
}
