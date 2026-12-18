#include "zclass_def.h"
#include "utility/assets.h"
#include "libdragon.h"
#include "utility/data.h"
#include "datapool.h"
namespace data::zclasses {

    void loadZombieClasses()
    {
            debugf("LOADING ZOMBIE CLASSES\n");
            dir_t curEntry;
            int result = dir_findfirst("rom:/data/zclasses", &curEntry);
            while(result == 0) {

                if(curEntry.d_type == DT_REG) {

                    std::string path = "rom:/data/zclasses/";
                    path += curEntry.d_name;


                        nlohmann::json jsonObject = data::readJSON(path.c_str());
                        if (jsonObject.is_object()) {
                            zclassDef zclassDef = zclassJSONToDef(jsonObject);

                            zclassesDefined.push_back(zclassDef);
                        } else if (!jsonObject.is_discarded()) {
                            debugf("Item file must contain a JSON object: %s\n", path.c_str());
                        } else {
                            debugf("failed to read Item file at: %s", path.c_str());
                        }
                    
                }
                result = dir_findnext("rom:/data/zclasses", &curEntry);
            }
            debugf("ZOMBIE CLASSES LOAD COMPLETE!\n");

    }


    zclassDef zclassJSONToDef(nlohmann::json json)
    {
        zclassDef newDef{};

         newDef.name = json.value("name", "Unknown");
        newDef.desc = json.value("desc", "Unknown");
        
        newDef.baseDamage = json.value("basedamage", 15);
        newDef.isBoss = json.value("isboss", false);
        newDef.maxHealth = json.value("maxhealth", 255);
        newDef.walkSpeed = json.value("walkspeed", 1);

       newDef.AISystem_ID = data::getStringKeyFromMap(&DataPool::AISystems, json.value("aisystem", "zombie_default").c_str());
        newDef.prefab_ID =  utility::assets::findAssetIndex(json.value("prefab", "zombie_default").c_str());
        return newDef;
    }

}