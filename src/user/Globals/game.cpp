#include "game.h"
#include "gamemodes/zombiesurvival.h"
#include "scene/sceneManager.h"
#include "Globals/global.h"
#include "Globals/players.h"
#include "baseobject.h"

namespace Game {
    float deltaTime = 0;
    // This value must correspond to the joypad_port_t enum during the entirety of gameplay.
    // This value is incremented by 1 for each user, so -1 is needed.
    int8_t CurrentPortCount = -1;
    std::unique_ptr<Gamemode> currentGamemode = std::make_unique<GM_ZombieSurvival>(players::portCount);

  DamageInfo *dmgInfo = new DamageInfo{};
  ObjectRegistry objects = ObjectRegistry();

  void update() {
    objects.update(deltaTime);
    if(currentGamemode) currentGamemode->onGameUpdate(deltaTime);
  }

 void safeSceneChange(uint16_t sceneId) {
        while(!P64::User::panels.empty()) {
            UI::Panel* p = P64::User::panels.back();
            p->~Panel();
            P64::User::panels.pop_back();
        }

        P64::SceneManager::load(sceneId);
    }
}

