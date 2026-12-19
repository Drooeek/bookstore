#pragma once

#include <string>
#include <cstring>

class Utils {
public:
    static bool validUserId(const std::string &s);

    static bool validPassword(const std::string &s);

    static bool validNumber(const std::string &s);

    static std::string amountToString(long long amount);

    static long long amountToNum(const std::string amount);
    
    static std::string trim(const std::string &s);

    template<class Func>
    static void forEachKeyword(const char *s, Func callback) {
        if (s == nullptr) return;

        const char *p = s;
        while (*p != '\0') {
            const char *q = std::strchr(p, '|');

            std::string word;
            if (q == nullptr) word.assign(p);
            else word.assign(p, q);
            
            if (!callback(word)) return;
            if (q == nullptr) return;

            p = q + 1;
        }
    }
};