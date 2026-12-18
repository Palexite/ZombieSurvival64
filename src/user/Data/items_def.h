#pragma once

#include <map>
#include <string>
#include <variant>
#include <vector>
#include "stdint.h"
#include "nlohmann/json.hpp"
#include "utility/data.h"
#include <functional>



    // some stuff in the itemStructs are in the form of IDs represented by uint16_t instead of const chars* to save and reuse memory.
    // IDs are auto-filled at boot and are determined by strings located in the actual data files. 
    // General assets like sounds and textures simply uses Pyrite64's Asset Manager to determine ID. 
    // Other complex types like animation prefixes, base classes, remantle systems, and status effects, are pooled somewhere special.


struct Item_FirearmDef {
    float recoil = 1;
    float knockback = 1;
    float impact = 1;
    float headShotMultiplier = 2;
    float spread = 0.1;
    float reloadTime = 1.5;

    uint16_t fireParticle_ID = 0;
    uint16_t fireSound_ID = 0;
    uint16_t reloadSound_ID = 0;

    uint16_t range = 32;
    uint16_t baseDamage = 10;
    uint16_t clipSize = 32;
    uint16_t fireRate = 100;
    uint16_t shotsPerFire = 1;
};

struct Item_MeleeDef {

    float cooldown = 0.5;
    float impactDelay = 0.5;
    float knockback = 1;
    float impact = 1;
    float range = 1;
    uint16_t baseDamage = 10;
    uint16_t swingSound_ID = 0;
    uint16_t hitSound_ID = 0;
    bool masterChef = false;
};

struct Item_ConsumableDef {
    float eatTime = 2; 
    uint16_t eatSound_ID = 0;
    uint16_t health = 16;

};

struct Item_HealerDef {
    uint16_t health = 16;
    float cooldown = 1;
};

struct Item_deployDef {

    uint16_t deployable_ID = 0;
    bool onGround = true;
    bool onWalls = false;
    bool onCeilings = false;
};

struct Item_Def {
    std::string name = "UNKNOWN";
    std::string desc = "wtf did you do?!";

    float drawTime = 0.25;
    uint16_t icon = 0;
    uint16_t type = 0;
    uint16_t AnimPrefix_ID = 0;
    uint16_t drawSound_ID = 0;
    uint16_t remantleSystem_ID = 0;
    uint16_t baseClass_ID = 0;
    uint16_t prefab_ID = 0;
    uint32_t cost = 16;

    std::variant<
    Item_FirearmDef, 
    Item_MeleeDef, 
    Item_ConsumableDef,
    Item_HealerDef> itemExtension;
};

namespace data::Items {

void LoadGameItems();

extern Item_Def itemJSONToDef(nlohmann::json json);


/// @brief functions that autofill extensive properties based on the item's type.
extern std::unordered_map<std::string, std::function<void(nlohmann::json*, Item_Def*)>> itemTypeFactories;

extern std::vector<Item_Def> itemsDefined;

extern void setItemDefaultValuesFromJSON(nlohmann::json *json, Item_Def* itemDef);

extern std::map<uint16_t, std::string> itemTypeIDs;
}