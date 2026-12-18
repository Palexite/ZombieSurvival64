#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "globals/game.h"
#include "Gamemodes/zombiesurvival.h"
#include "objects/sigil.h"

namespace P64::Script::CA726866B34AE497
{
  P64_DATA(

  );

  void init(Object& obj, Data *data)
{
    GM_ZombieSurvival* zs = dynamic_cast<GM_ZombieSurvival*>(Game::currentGamemode.get());
    if(zs) {
      zs->cachedZombieSpawns.emplace_back(PosRot{obj.pos, obj.rot});
      obj.remove();
    }
}

  void destroy(Object& obj, Data *data)
  {

  }
}
