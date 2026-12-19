#pragma once

#include <string>

class Utils {
public:
    bool validUserId(const std::string &s);
    bool validPassword(const std::string &s);
    bool validNumber(const std::string &s);
    std::string amountToString(long long amount);
    long long amountToNum(std::string amount);
    std::string trim(const std::string &s);
};