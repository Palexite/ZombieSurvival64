#include "maps_def.h"
#include "utility/data.h"
#include "utility/string_extended.h"
#include <cstdio>
namespace data::maps {
std::vector<maps::mapDef> mapsDefined{};

    void loadMaps() {
        debugf("LOADING MAPS\n");
        dir_t curEntry;
        int result = dir_findfirst("rom:/data/maps", &curEntry);
        mapDef currentDef{};
        while(result == 0) {

            if(curEntry.d_type == DT_REG) {

                std::string path = "rom:/data/maps/";
                path += curEntry.d_name;


                    nlohmann::json jsonObject = data::readJSON(path.c_str());
                    if (jsonObject.is_object()) {
                        mapDef mapDef = mapJSONToDef(jsonObject);

                        mapsDefined.push_back(mapDef);
                    } else if (!jsonObject.is_discarded()) {
                        debugf("Item file must contain a JSON object: %s\n", path.c_str());
                    } else {
                        debugf("failed to read Item file at: %s", path.c_str());
                    }
                
            }
            result = dir_findnext("rom:/data/maps", &curEntry);
        }

    }
    void unloadMaps()
    {
        mapsDefined.clear();
    }
    mapDef mapJSONToDef(nlohmann::json json)
    {

        mapDef def{};

        def.name = json.value("name", "unknown");
        def.desc = json.value("desc", "????");
        def.icon = json.value("icon", "tex/icons/maps/zs_abandonmall.sprite");
        def.date = json.value("date", "the Big Bang");
        def.difficulty = json.value<int>("difficulty", 1);
        def.size = json.value<int>("size", 1);  
        def.importer = json.value("importer", "unknown");
        def.originCreator = json.value("creator", "unknown"); 
        def.category = json.value("category", "normal"); 
        def.scene = json.value("scene", 3);
        
        return def;
    }
}