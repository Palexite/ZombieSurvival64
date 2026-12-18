#pragma once

#include <map>
#include <string>
#include "assets/assetManager.h"
#include "nlohmann/json.hpp"

// For interacting with text files. Used for dynamically loading maps and other data.

namespace data {
    std::string readtxt(std::string filePath);
    std::vector<std::string> getLinesFromString(std::string content);
    nlohmann::json readJSON(const char* dir);
    uint16_t getStringKeyFromMap(std::map<uint16_t, std::string>* m, const char* val);
}
