#include "script/userScript.h"
#include "scene/sceneManager.h"

#include "globals/game.h"

// This component's existence acts as a cog to global script functions.

namespace P64::Script::C44DA9C8613E5C74
{
  P64_DATA(
  );


  // Gives the delta time away so it can be referenced by external scripts.
  void draw(Object& obj, Data *data, float deltaTime)
  {
    Game::deltaTime = deltaTime;
  }
}
