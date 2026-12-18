#include "script/userScript.h"
#include "scene/sceneManager.h"

#include "globals/game.h"
// In essence, this component simply tells the game to initialize the gamemode. Helps differentiate which scenes are meant to have a gamemode.

namespace P64::Script::CFB0294C1018C24C
{
  P64_DATA(
  );

 

  void init(Object& obj, Data *data)
  {
    Game::currentGamemode->onGameStart();
    // initialization, this is called once when the object spawns
  }
}
