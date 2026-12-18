#include "HumanPlayer.h"
#include "gamemodes/zombiesurvival.h"
#include "scene/sceneManager.h"
#include "data/chars_def.h"

#include "utility/assets.h"

/*
    joypad_buttons_t buttons = joypad_get_buttons_held(static_cast<joypad_port_t>(0));

    fm_vec3_t Axis = fm_vec3_t({0, 1, 0});
    fm_quat_t newRot = fm_quat_t({obj.rot.x, obj.rot.y, obj.rot.z, obj.rot.w});

    fm_vec3_t inputVel = fm_vec3_t({0, 0, 0});
    if(buttons.c_up) {


          inputVel += (obj.rot * fm_vec3_t{0, 0, -1});
    } 
    
    if(buttons.c_right) {

          fm_quat_rotate(&obj.rot, &newRot, &Axis, -1 * deltaTime);

    } 

    if(buttons.c_down) {

          inputVel += (obj.rot * fm_vec3_t{0, 0, 1});
          
    }  else if(buttons.c_left) {

          fm_quat_rotate(&obj.rot, &newRot, &Axis, 1 * deltaTime);
    }


          data->charBody->getBody().inputVelocity = inputVel;
          data->charBody->getBody().moveAndSlide(deltaTime);

*/


PlayerHuman::~PlayerHuman() = default;

PlayerHuman::PlayerHuman(uint8_t charId, uint8_t portId) : Player(portId), CharId(charId) {
    std::string charAsset = data::characters::charsDefined[charId].gameAsset;
      

    this->gameObjectId = P64::SceneManager::getCurrent().addObject(utility::assets::findAssetIndex(charAsset.c_str()));
}

void PlayerHuman::update(float deltaTime) {
    Player::update(deltaTime);

    if(!isSpawned) {

      GM_ZombieSurvival* zs = dynamic_cast<GM_ZombieSurvival*>(Game::currentGamemode.get());

      if(zs) {

            std::uniform_int_distribution<std::size_t> pick(0, zs->Sigils.size()-1);
            auto it = zs->Sigils.begin();
            std::advance(it, pick(zs->gameRandom));

            Sigil* sigil = it->second.get();
            if(sigil->gameObject != nullptr && this->gameObject != nullptr) {
            
                  debugf("Spawning player %d by a sigil.\n", this->portId);
                  this->gameObject->pos = sigil->gameObject->pos;// + fm_vec3_t{0, 8, 1};
                  this->isSpawned = true;
            }
      }
    }
}

void PlayerHuman::draw(float deltaTime) {
}

void PlayerHuman::updateInput(float deltaTime) {
    Player::updateInput(deltaTime);
}

