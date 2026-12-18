#pragma once

#include "scene/sceneManager.h"
#include <map>
#include <memory>
#include <random>
#include "gamemodes/gamemode.h"
#include "utility/objectregistry.h"
#include "baseobject.h"
#include "UI/Panel.h"
#include "globals/global.h"

namespace Game {
    
    // Used to determine which port to assign the next created player character.
    extern float deltaTime;
    extern int8_t CurrentPortCount;
    extern std::unique_ptr<Gamemode> currentGamemode;
    extern ObjectRegistry objects;
    extern void update();

// General damage info struct which is to be modified and carried across all damage methods.
    extern DamageInfo damageInfo;

    void safeSceneChange(uint16_t sceneId);
}
