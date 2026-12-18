#include "script/globalScript.h"
#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "global.h"
#include "globals/game.h"

#include "data/items_def.h"
#include "data/maps_def.h"

#include "Gamemodes/gamemode.h"

#include "utility/fonts.h"

#include "UI/Panel.h"

namespace P64::User {
  uint8_t flags = 0;
  // 1 = Human, 0 = Zombie
  uint8_t portTeam = 1;
  data::maps::mapDef mapSelected{};
  
  std::vector<UI::Panel*> panels = {};

  void addPanel(UI::Panel* panel) {
    panels.emplace_back(panel);
  }
}


namespace P64::GlobalScript::C6EFF0964420055D
{


  void onGameInit()
  {
        data::maps::loadMaps();
        data::characters::loadCharacters();
        fonts::setupFonts();
        data::Items::LoadGameItems();

        

    // called once when the game starts, all other systems (e.g. asset manager) are already inititalized
  }

  void onScenePreLoad()
  {
    // right before a new scene is loaded
  }

  void onScenePostLoad()
  {
    SceneManager::getCurrent().addObject("prefabs/globalObject.pf"_asset);
    
  }

  void onScenePreUnload()
  {
    // right before a scene is unloaded
  }

  void onScenePostUnload()
  {
    // right after a scene was unloaded
  }

  void onSceneUpdate()
  {
    Game::update();
    // called once per frame during the update phase of the frame.
    // this is done before all the object updates.
  }

  void onScenePreDraw()
  {
    // called once per frame during the draw phase of the frame.
    // this is done before all the object draws, *NOT* per camera, just once.
    // The default 3D layer is active and must be restored if changed.
  }

  void onScenePreDraw3D()
  {

    // called once per frame per camera.
    // this is done before all object draws for the specific camera.
    // The default 3D layer is active and must be restored if changed.
  }

  void onScenePostDraw3D()
  {
    // called once per frame per camera.
    // this is done after all objects are drawn for the specific camera.
    // The default 3D layer is active and must be restored if changed.
    
  }

  void onSceneDraw2D()
  {
      rdpq_mode_blender(RDPQ_BLENDER_MULTIPLY);
      rdpq_mode_combiner(RDPQ_COMBINER_TEX_FLAT);
    for( auto& panel : P64::User::panels) {
      panel->draw(Game::deltaTime);
    }
 
    if(Game::currentGamemode != nullptr) {
        Game::currentGamemode->onDraw2D(Game::deltaTime);
    }
    
    // called once per frame after all cameras/objects are drawn.
    // The default 2D layer is active and must be restored if changed.
  }
}
