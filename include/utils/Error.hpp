#pragma once

#include <string>
#include <stdexcept>

class Error : public std::runtime_error {
 public:
  explicit Error(std::string&& message);

  const std::string& message() const noexcept;

 private:
  std::string message_;
};