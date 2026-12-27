#include "parser/LogParser.hpp"
#include "utils/Error.hpp"
#include "utils/Utils.hpp"

void LogParser::parse(const std::vector<std::string> &tokens, LogCommand &out) {
    out = LogCommand{};

    if (tokens.empty()) throw Error("empty command");

    if (tokens[0] == "show") {
        if (tokens.size() != 2 && tokens.size() != 3)
            throw Error("bad show finance format");

        if (tokens[1] != "finance")
            throw Error("bad log option");

        out.type = LogCommandType::kShowFinance;

        if (tokens.size() == 3) {
            long long count = 0;
            if (!Utils::validCount(tokens[2], count))
                throw Error("bad count");

            out.mask |= LogMask::COUNT;
            out.count = count;
        }
    }
    else if (tokens[0] == "log") {
        if (tokens.size() != 1) throw Error("bad log format");
        out.type = LogCommandType::kLog;
    }
    else if (tokens[0] == "report") {
        if (tokens.size() != 2) throw Error("bad report format");

        if (tokens[1] == "finance") {
            out.type = LogCommandType::kReportFinance;
        }
        else if (tokens[1] == "employee") {
            out.type = LogCommandType::kReportEmployee;
        }
        else {
            throw Error("bad report option");
        }
    }
    else if (tokens[0] == "clear") {
        if (tokens.size() != 1) throw Error("bad clear format");
        out.type = LogCommandType::kClear;
    }
    else {
        throw Error("bad operation");
    }
}
