#pragma once

#include <map>
#include <string>
#include <list>
#include <vector>
#include <cstdint>
#include "nlohmann/json.hpp"
namespace data::maps {
    struct mapDef {
    std::string name;
    std::string originCreator;
    std::string date;
    std::string importer;
    std::string desc;
    std::string icon;
    std::string category;
    std::string navGraph;
        uint16_t scene = 3;
        uint8_t difficulty = 1;
        uint8_t size = 1;
        
    };
    void loadMaps();
    void unloadMaps();
    mapDef mapJSONToDef(nlohmann::json json);
    extern std::vector<data::maps::mapDef> mapsDefined;

}
