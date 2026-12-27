#pragma once

#include <string>
#include <filesystem>

#ifndef DATA_DIR
#define DATA_DIR "."

#endif

inline std::string dataPath(const std::string &name) {
    // return name;
    return (std::filesystem::path(DATA_DIR) / name).string();
}
