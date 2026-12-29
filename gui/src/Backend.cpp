#include "Backend.hpp"

#include <limits>
#include <string>
#include <vector>

#include "parser/UserParser.hpp"
#include "parser/BookParser.hpp"
#include "parser/LogParser.hpp"
#include "commands/UserCommands.hpp"
#include "commands/BookCommands.hpp"
#include "commands/LogCommands.hpp"

namespace bookstore_gui {

QString Backend::run(const QStringList& args) {
    if (args.isEmpty()) return {};
    std::vector<std::string> tokens;
    for (const auto& a : args) {
        for (const QChar c : a) {
            if (c.unicode() < 32 || c.unicode() == 127)
                throw Error("invalid control character");
        }
        tokens.push_back(a.toUtf8().toStdString());
    }
    const auto& op = tokens.front();
    Capture output;

    if (op=="su" || op=="logout" || op=="register" || op=="passwd" || op=="useradd" || op=="delete") {
        UserCommand cmd{};
        UserParser::parse(tokens, cmd);
        UserCommands::execute(cmd, stack_, users_, logs_);
    } else if (op=="log" || op=="report" || (op=="show" && tokens.size()>1 && tokens[1]=="finance")) {
        LogCommand cmd{};
        LogParser::parse(tokens, cmd);
        LogCommands::execute(cmd, stack_, logs_);
    } else {
        BookCommand cmd{};
        BookParser::parse(tokens, cmd);
        // Guard integer multiplication/addition before the existing core mutates data.
        Book book{};
        if (op=="buy" && privilege()>=1 && books_.findByISBN(cmd.isbn,book)
            && book.price>0 && cmd.quantity>std::numeric_limits<long long>::max()/book.price)
            throw Error("amount overflow");
        if (op=="import" && privilege()>=3 && !selected().isEmpty()
            && books_.findByISBN(stack_.top().selected_isbn,book)
            && book.stock>std::numeric_limits<long long>::max()-cmd.quantity)
            throw Error("stock overflow");
        BookCommands::execute(cmd, stack_, books_, logs_);
    }
    return output.text();
}

} // namespace bookstore_gui
