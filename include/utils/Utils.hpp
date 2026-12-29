// include/utils/Utils.hpp
#pragma once

#include <string>
#include <cstring>
#include <vector>

#include "Utf8.hpp"

class Utils {
public:
    static bool isValidUserId(const std::string &s) {
        if (s.empty() || s.size() > 30) return false;
        for (char ch : s) {
            bool ok = (ch >= '0' && ch <= '9') ||
                      (ch >= 'a' && ch <= 'z') ||
                      (ch >= 'A' && ch <= 'Z') ||
                      (ch == '_');
            if (!ok) {
                return false;
            }
        }
        return true;
    }

    static bool isValidPassword(const std::string &s) {
        return isValidUserId(s);
    }

    static bool isValidUsername(const std::string &s) {
        if (s.empty() || s.size() > 30) return false;
        for (char ch : s) {
            if (ch < 32 || ch > 126) {
                return false;
            }
        }
        return true;
    }

    static bool isValidPrivilege(const std::string &s) {
        if (s.empty() || s.size() > 1) return false;
        if (s[0] != '1' && s[0] != '3' && s[0] != '7') return false;
        return true;
    }

    static bool isValidISBN(const std::string &s) {
        if (s.empty() || s.size() > 20) return false;
        for (char ch : s) {
            if (ch < 32 || ch > 126) {
                return false;
            }
        }
        return true;
    }

    static bool isValidBookName(const std::string &s) {
        return Utf8::isValidUtf8(s, 60);
    }

    static bool isValidAuthor(const std::string &s) {
        return Utf8::isValidUtf8(s, 60);
    }

    static bool isValidKeyword(const std::string &s) {
        if (s.empty()) return false;
        if (s.front() == '|' || s.back() == '|') return false;
        if (!Utf8::isValidUtf8(s, 60)) return false;

        std::vector<std::string> parts;
        std::size_t start = 0;

        while (true) {
            std::size_t pos = s.find('|', start);
            std::string part = (pos == std::string::npos)
                ? s.substr(start)
                : s.substr(start, pos - start);

            if (part.empty()) return false;

            for (const std::string &old : parts) {
                if (old == part) return false;
            }
            parts.push_back(part);

            if (pos == std::string::npos) break;
            start = pos + 1;
        }
        return true;
    }

    static bool isValidSingleKeyword(const std::string &s) {
        if (s.empty()) return false;
        if (s.find('|') != std::string::npos) return false;
        return Utf8::isValidUtf8(s, 60);
    }

    template<class Func>
    static void forEachKeyword(const char *s, Func callback) {
        if (s == nullptr) return;

        const char *p = s;
        while (*p != '\0') {
            const char *q = std::strchr(p, '|');

            std::string word;
            if (q == nullptr) word.assign(p);
            else word.assign(p, q);

            callback(word);
            if (q == nullptr) return;

            p = q + 1;
        }
    }

    static bool validQuantity(const std::string &s, long long &out) {
        if (s.empty() || s.size() > 10) return false;
        for (char ch : s) {
            if (ch < '0' || ch > '9') {
                return false;
            }
        }
        long long value = std::stoll(s);
        if (value > 2'147'483'647LL || value <= 0) return false;
        out = value;
        return true;
    }

    static bool validCount(const std::string &s, long long &out) {
        if (s.empty() || s.size() > 10) return false;
        for (char ch : s) {
            if (ch < '0' || ch > '9') {
                return false;
            }
        }
        long long value = std::stoll(s);
        if (value > 2'147'483'647LL) return false;
        out = value;
        return true;
    }

    static bool validMoney(const std::string &s, long long &out) {
        if (s.empty() || s.size() > 13) return false;
        std::size_t dot_pos = std::string::npos;

        for (std::size_t i = 0; i < s.size(); ++i) {
            char ch = s[i];
            if (ch >= '0' && ch <= '9') {
                continue;
            }
            if (ch == '.') {
                if (dot_pos != std::string::npos) return false;
                dot_pos = i;
                continue;
            }
            return false;
        }
        if (dot_pos == 0) return false;
        if (dot_pos != std::string::npos && dot_pos + 1 == s.size()) return false;
        if (dot_pos != std::string::npos &&
            s.size() > dot_pos + 3) return false;

        long long yuan = 0;

        std::size_t integer_end =
            (dot_pos == std::string::npos) ? s.size() : dot_pos;

        for (std::size_t i = 0; i < integer_end; ++i) {
            int digit = s[i] - '0';
            yuan = yuan * 10 + digit;
        }

        long long fraction = 0;

        if (dot_pos != std::string::npos) {
            fraction = (s[dot_pos + 1] - '0') * 10;

            if (s.size() == dot_pos + 3) {
                fraction += s[dot_pos + 2] - '0';
            }
        }

        out = yuan * 100 + fraction;
        return true;
    }

    static std::string amountToString(long long amount) {
        if (amount < 0) amount = 0;

        long long yuan = amount / 100;
        long long fraction = amount % 100;

        return std::to_string(yuan) + "."
             + static_cast<char>('0' + fraction / 10)
             + static_cast<char>('0' + fraction % 10);
    }

    static std::vector<std::string> splitBySpace(const std::string &line) {
        std::vector<std::string> tokens;

        std::size_t left = 0;
        while (left < line.size()) {
            while (left < line.size() && line[left] == ' ') {
                ++left;
            }
            if (left >= line.size()) break;

            std::size_t right = left;
            while (right < line.size() && line[right] != ' ') {
                ++right;
            }

            tokens.push_back(line.substr(left, right - left));
            left = right;
        }

        return tokens;
    }

    static std::vector<std::string> split(const std::string &line) {
        std::vector<std::string> tokens;

        std::size_t left = 0;
        while (left < line.size()) {
            while (left < line.size() && line[left] == ' ') {
                ++left;
            }
            if (left >= line.size()) break;

            std::size_t right = left;
            bool quoted = false;
            while (right < line.size()) {
                if (line[right] == '"') {
                    quoted = !quoted;
                } else if (line[right] == ' ' && !quoted) {
                    break;
                }
                ++right;
            }

            tokens.push_back(line.substr(left, right - left));
            left = right;
        }

        return tokens;
    }
};
