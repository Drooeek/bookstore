#pragma once

#include <string>
#include <stdexcept>

class Error : public std::runtime_error {
private:
    std::string message_;
public:
    std::string message();
};