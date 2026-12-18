#include <map>
#include <string>
#include <list>
#include <vector>
#include <cstdint>
#include "nlohmann/json.hpp"


namespace data::zclasses {
struct zclassDef {
    std::string name = "UNKNOWN";
    std::string desc = "????";

    float walkSpeed = 0;

    uint16_t maxHealth = 255;
    uint16_t prefab_ID = 0;
    uint16_t baseClass_ID = 1;
    uint16_t animTable_ID = 0;
    uint8_t AISystem_ID = 0;
    uint8_t waveUnlock = 1;
    uint8_t baseDamage = 15;     
    uint8_t threatLevel = 0;
    bool isBoss = 0;
};

extern std::vector<zclassDef> zclassesDefined; 

void loadZombieClasses();
zclassDef zclassJSONToDef(nlohmann::json json);
}