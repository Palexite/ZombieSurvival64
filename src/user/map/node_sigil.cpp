#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "globals/game.h"
#include "Gamemodes/zombiesurvival.h"
#include "objects/sigil.h"

namespace P64::Script::C25285373F504686
{
  P64_DATA(
        [[P64::Name("Nest Radius")]]
    float NestRadius = 32;
    [[P64::Name("Protection Radius")]]
    float protectionRadius = 32;
  );


  void init(Object& obj, Data *data)
{
    GM_ZombieSurvival* zs = dynamic_cast<GM_ZombieSurvival*>(Game::currentGamemode.get());
    if(zs) {
      zs->cachedSigilSpots.emplace_back(sigilData{obj.pos, data->NestRadius, data->protectionRadius});
      obj.remove();
    }
}

  void destroy(Object& obj, Data *data)
  {

  }
}