#pragma once

#include <string>
#include <stdexcept>

class Error : public std::runtime_error {
public:
    explicit Error(std::string&& message)
    : message_(message), std::runtime_error(std::move(message)) {}

    const std::string& message() const noexcept {
        return message_;
    }

private:
    std::string message_;
};