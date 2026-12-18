#include "items_def.h"
#include "utility/assets.h"
#include "libdragon.h"
#include "datapool.h"

namespace data::Items {
    std::map<uint16_t, std::string> itemTypeIDs{
        {0, "none"},
        {1, "firearm"},
        {2, "melee"},
        {3, "consumable"},
        {4, "healable"},
        {5, "projectile"},
        {6, "deployable"}
    };

    std::unordered_map<std::string, std::function<void(nlohmann::json*, Item_Def*)>> itemTypeFactories{


        {"firearm", [](nlohmann::json *data, Item_Def* itemDef) {
            Item_FirearmDef firearmDef{};


            // Apply Valid values from the json and into the struct.
            firearmDef.recoil = data->value("recoil", firearmDef.recoil);
            firearmDef.knockback = data->value("knockback", firearmDef.knockback);
            firearmDef.impact = data->value("impact", firearmDef.impact);
            firearmDef.headShotMultiplier = data->value("headshotmultiplier", firearmDef.headShotMultiplier);
            firearmDef.spread = data->value("spread", firearmDef.spread);
            firearmDef.reloadTime = data->value("reloadTime", firearmDef.reloadTime);

            firearmDef.fireParticle_ID = utility::assets::findAssetIndex(data->value("fireparticle", std::string{}).c_str());
            firearmDef.fireSound_ID = utility::assets::findAssetIndex(data->value("firesound", std::string{}).c_str());
            firearmDef.reloadSound_ID = utility::assets::findAssetIndex(data->value("reloadsound", std::string{}).c_str());

            firearmDef.range = data->value("range", firearmDef.range);
            firearmDef.baseDamage = data->value("basedamage", firearmDef.baseDamage);
            firearmDef.clipSize = data->value("clipsize", firearmDef.clipSize);
            firearmDef.fireRate = data->value("firerate", firearmDef.fireRate);
            firearmDef.shotsPerFire = data->value("shotsperfire", firearmDef.spread);
            // Apply the extended properties
            itemDef->itemExtension = firearmDef;
        }},
    

    {"melee", [](nlohmann::json *data, Item_Def* itemDef) {
        Item_MeleeDef meleeDef{};

        meleeDef.baseDamage = data->value("basedamage", meleeDef.baseDamage);
        meleeDef.cooldown = data->value("cooldown", meleeDef.cooldown);
        meleeDef.knockback = data->value("knockback", meleeDef.knockback);
        meleeDef.impactDelay = data->value("impactdelay", meleeDef.impactDelay);
        meleeDef.impact = data->value("impact", meleeDef.impact);
        meleeDef.range = data->value("range", meleeDef.range);

        meleeDef.swingSound_ID = utility::assets::findAssetIndex(data->value("swingsound", std::string{}).c_str());
        meleeDef.hitSound_ID = utility::assets::findAssetIndex(data->value("hitsound", std::string{}).c_str());
        meleeDef.masterChef = data->value("masterchef", false);
        itemDef->itemExtension = meleeDef;
    }},


    {"consumable", [](nlohmann::json *data, Item_Def* itemDef) {
        Item_ConsumableDef conDef{};

        conDef.eatSound_ID = utility::assets::findAssetIndex(data->value("eatsound", std::string{}).c_str());
        conDef.eatTime = data->value("eattime", conDef.eatTime);
        conDef.health = data->value("health", conDef.health);

        itemDef->itemExtension = conDef;
    }},


    {"healer", [](nlohmann::json *data, Item_Def* itemDef) {
        Item_HealerDef healDef{};
        healDef.cooldown = data->value("cooldown", healDef.cooldown);
        healDef.health = data->value("health", healDef.health);

        itemDef->itemExtension = healDef;
    }}
    };



    std::vector<Item_Def> itemsDefined{};    

    void LoadGameItems() {


        debugf("LOADING ITEMS\n");
        dir_t curEntry;
        int result = dir_findfirst("rom:/data/items", &curEntry);
        while(result == 0) {

            if(curEntry.d_type == DT_REG) {

                std::string path = "rom:/data/items/";
                path += curEntry.d_name;


                    nlohmann::json jsonObject = data::readJSON(path.c_str());
                    if (jsonObject.is_object()) {
                        Item_Def itemDef = itemJSONToDef(jsonObject);

                        itemsDefined.push_back(itemDef);
                    } else if (!jsonObject.is_discarded()) {
                        debugf("Item file must contain a JSON object: %s\n", path.c_str());
                    } else {
                        debugf("failed to read Item file at: %s", path.c_str());
                    }
                
            }
            result = dir_findnext("rom:/data/items", &curEntry);
        }
        debugf("ITEM LOAD COMPLETE!\n");

    }

    void setItemDefaultValuesFromJSON(nlohmann::json *json, Item_Def* itemDef) {
        itemDef->name = json->value("name", itemDef->name);
        itemDef->desc = json->value("desc", itemDef->desc);
        itemDef->cost = json->value("cost", itemDef->cost);

        itemDef->icon = utility::assets::findAssetIndex(json->value("icon", std::string{}).c_str());
        itemDef->type = data::getStringKeyFromMap(&itemTypeIDs, json->value("type", "none").c_str());
        itemDef->AnimPrefix_ID = data::getStringKeyFromMap(&DataPool::animPrefixes, json->value("animPrefix", "none").c_str());
        itemDef->baseClass_ID = data::getStringKeyFromMap(&DataPool::itemBaseClasses, json->value("baseClass", "none").c_str());
        itemDef->prefab_ID = utility::assets::findAssetIndex(json->value("prefab", std::string{}).c_str());
    }


    Item_Def itemJSONToDef(nlohmann::json json)
    {
        Item_Def itemDef{};


        if(json.find("type") != json.end()) {
            std::string itemType = json["type"].get<std::string>().c_str();

            debugf("Type Found: %s\n", itemType.c_str());

            
            
            setItemDefaultValuesFromJSON(&json, &itemDef);
            // Fill type-based values
             itemTypeFactories.at(itemType)(&json, &itemDef);

            uint16_t typeID = data::getStringKeyFromMap(&itemTypeIDs, json["type"].get<std::string>().c_str());




            debugf("Item Type ID: %d\n", typeID);
            return itemDef;
        } else {
            debugf("item %s type could not be found. This is required!", json["name"].get<std::string>().c_str());
            return itemDef;
        }

        return itemDef;
    }

}