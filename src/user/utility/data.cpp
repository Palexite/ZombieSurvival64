#include <cstdio>
#include <string>
#include <vector>
#include "data.h"

namespace data {
    std::string readtxt(std::string filePath) {
        FILE* mapsFile = fopen(filePath.c_str(), "rb");
        if (mapsFile == nullptr) {
            return {};
        }

        if (fseek(mapsFile, 0, SEEK_END) != 0) {
            fclose(mapsFile);
            return {};
        }

        const long fileSize = ftell(mapsFile);
        if (fileSize < 0 || fseek(mapsFile, 0, SEEK_SET) != 0) {
            fclose(mapsFile);
            return {};
        }

        std::string contents(static_cast<size_t>(fileSize), '\0');
        const size_t bytesRead = fread(contents.data(), 1, contents.size(), mapsFile);
        fclose(mapsFile);

        if (bytesRead != contents.size()) {
            return {};
        }

        return contents;
    }


    nlohmann::json readJSON(const char* dir) {
        FILE* file = fopen(dir, "rb");
        if (file == nullptr) {
            debugf("Could not open JSON file: %s\n", dir);
            return nlohmann::json(nlohmann::json::value_t::discarded);
        }

        nlohmann::json jsonObj = nlohmann::json::parse(file, nullptr, false);
        fclose(file);

        if (jsonObj.is_discarded()) {
            debugf("%s could not be parsed as JSON.\n", dir);
        }

        return jsonObj;
    }


    std::vector<std::string> getLinesFromString(std::string content) {

        std::vector<std::string> lines{};

        size_t pos = 0;
        while (pos < content.size()) {
            size_t nextPos = content.find('\n', pos);
            if (nextPos == std::string::npos) {
                nextPos = content.size();
            }

            std::string line = content.substr(pos, nextPos - pos);
            pos = nextPos + 1;
            lines.push_back(line);

        }
        
        return lines;

    }
     ///@brief For a map that has a key of uint16_t, and a value of a string, retrieve the key given a value.
     /// takes O(N). Do not use in time sensitive scenarios.
     /// @return The index associated with the given value, 65535 if it cannot find the value.
        uint16_t getStringKeyFromMap(std::map<uint16_t, std::string> *m, const char* val) {

            for (const auto& entry : *m) {
                if (strcmp(entry.second.c_str(), val) == 0) {
                    return entry.first;
                }
            }

            return 65535;
        }

    
}