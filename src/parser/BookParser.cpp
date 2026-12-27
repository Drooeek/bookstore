#include "parser/BookParser.hpp"
#include "utils/Error.hpp"
#include "utils/Utils.hpp"
#include "commands/BookCommands.hpp"
#include <cstring>

void BookParser::parse(const std::vector<std::string> &tokens, BookCommand &out) {
    out = BookCommand{};

    if (tokens.empty()) throw Error("empty command");

    if (tokens[0] == "show") {
        out.type = BookCommandType::kShow;

        if (tokens.size() == 1) return;
        if (tokens.size() != 2) throw Error("bad show format");

        const std::string &s = tokens[1];

        if (s.find("-ISBN=", 0) == 0) {
            std::string value = s.substr(6);
            if (!Utils::isValidISBN(value)) throw Error("bad isbn");

            out.mask |= BookMask::kISBN;
            strcpy(out.isbn, value.c_str());
        }
        else if (s.find("-name=", 0) == 0) {
            std::string value = s.substr(6);
            if (value.size() < 2 || value.front() != '"' || value.back() != '"')
                throw Error("bad name");
            value = value.substr(1, value.size() - 2);
            if (!Utils::isValidBookName(value)) throw Error("bad book name");

            out.mask |= BookMask::kName;
            strcpy(out.name, value.c_str());
        }
        else if (s.find("-author=", 0) == 0) {
            std::string value = s.substr(8);
            if (value.size() < 2 || value.front() != '"' || value.back() != '"')
                throw Error("bad author");
            value = value.substr(1, value.size() - 2);
            if (!Utils::isValidAuthor(value)) throw Error("bad author");

            out.mask |= BookMask::kAuthor;
            strcpy(out.author, value.c_str());
        }
        else if (s.find("-keyword=", 0) == 0) {
            std::string value = s.substr(9);
            if (value.size() < 2 || value.front() != '"' || value.back() != '"')
                throw Error("bad keyword");
            value = value.substr(1, value.size() - 2);
            if (!Utils::isValidSingleKeyword(value)) throw Error("bad keyword");

            out.mask |= BookMask::kKeyword;
            strcpy(out.keyword, value.c_str());
        }
        else {
            throw Error("bad show option");
        }
    }
    else if (tokens[0] == "buy") {
        out.type = BookCommandType::kBuy;
        if (tokens.size() != 3) throw Error("bad buy format");

        if (!Utils::isValidISBN(tokens[1])) throw Error("bad isbn");
        strcpy(out.isbn, tokens[1].c_str());

        long long quantity = 0;
        if (!Utils::validQuantity(tokens[2], quantity) || quantity <= 0)
            throw Error("bad quantity");
        out.quantity = quantity;
    }
    else if (tokens[0] == "select") {
        out.type = BookCommandType::kSelect;
        if (tokens.size() != 2) throw Error("bad select format");

        if (!Utils::isValidISBN(tokens[1])) throw Error("bad isbn");
        strcpy(out.isbn, tokens[1].c_str());
    }
    else if (tokens[0] == "modify") {
        out.type = BookCommandType::kModify;
        if (tokens.size() < 2) throw Error("bad modify format");

        bool seen_isbn = false;
        bool seen_name = false;
        bool seen_author = false;
        bool seen_keyword = false;
        bool seen_price = false;

        for (std::size_t i = 1; i < tokens.size(); ++i) {
            const std::string &s = tokens[i];

            if (s.find("-ISBN=", 0) == 0) {
                if (seen_isbn) throw Error("duplicate isbn");
                seen_isbn = true;

                std::string value = s.substr(6);
                if (!Utils::isValidISBN(value)) throw Error("bad isbn");

                out.mask |= BookMask::kISBN;
                strcpy(out.isbn, value.c_str());
            }
            else if (s.find("-name=", 0) == 0) {
                if (seen_name) throw Error("duplicate name");
                seen_name = true;

                std::string value = s.substr(6);
                if (value.size() < 2 || value.front() != '"' || value.back() != '"')
                    throw Error("bad name");
                value = value.substr(1, value.size() - 2);
                if (!Utils::isValidBookName(value)) throw Error("bad book name");

                out.mask |= BookMask::kName;
                strcpy(out.name, value.c_str());
            }
            else if (s.find("-author=", 0) == 0) {
                if (seen_author) throw Error("duplicate author");
                seen_author = true;

                std::string value = s.substr(8);
                if (value.size() < 2 || value.front() != '"' || value.back() != '"')
                    throw Error("bad author");
                value = value.substr(1, value.size() - 2);
                if (!Utils::isValidAuthor(value)) throw Error("bad author");

                out.mask |= BookMask::kAuthor;
                strcpy(out.author, value.c_str());
            }
            else if (s.find("-keyword=", 0) == 0) {
                if (seen_keyword) throw Error("duplicate keyword");
                seen_keyword = true;

                std::string value = s.substr(9);
                if (value.size() < 2 || value.front() != '"' || value.back() != '"')
                    throw Error("bad keyword");
                value = value.substr(1, value.size() - 2);
                if (!Utils::isValidKeyword(value)) throw Error("bad keyword");

                out.mask |= BookMask::kKeyword;
                strcpy(out.keyword, value.c_str());
            }
            else if (s.find("-price=", 0) == 0) {
                if (seen_price) throw Error("duplicate price");
                seen_price = true;

                std::string value = s.substr(7);
                long long price = 0;
                if (!Utils::validMoney(value, price) || price < 0)
                    throw Error("bad price");

                out.mask |= BookMask::kPrice;
                out.price = price;
            }
            else {
                throw Error("bad modify option");
            }
        }
    }
    else if (tokens[0] == "import") {
        out.type = BookCommandType::kImport;
        if (tokens.size() != 3) throw Error("bad import format");

        long long quantity = 0;
        if (!Utils::validQuantity(tokens[1], quantity))
            throw Error("bad quantity");
        out.quantity = quantity;

        long long total_cost = 0;
        if (!Utils::validMoney(tokens[2], total_cost))
            throw Error("bad total cost");
        out.total_cost = total_cost;
    }
    else if (tokens[0] == "clear") {
        if (tokens.size() != 1) throw Error("bad clear format");
        out.type = BookCommandType::kClear;
    }
    else {
        throw Error("bad operation");
    }
}
