#include "zombie_default.h"
#include "gamemodes/gamemode.h"
#include "globals/game.h"
#include "gamemodes/zombiesurvival.h"
#include "utility/math.h"
#include "scene/sceneManager.h"

namespace ZClasses {
Zombie_Default::Zombie_Default(PosRot spawnLocation) {
    this->gameObjectId = P64::SceneManager::getCurrent().addObject("prefabs/zombies/zombie.pf"_asset, spawnLocation.position, fm_vec3_t{1, 1, 1}, spawnLocation.rotation);
    GM_ZombieSurvival* zs = dynamic_cast<GM_ZombieSurvival*>(Game::currentGamemode.get());
    
    if(zs) {
        this->AISystem = zs->AISystems[0].get();
    }
}

void Zombie_Default::update(float deltaTime)
{
    BaseObject::update(deltaTime);
    if (gameObject == nullptr) {
        return;
    }

    if (body == nullptr) {
        body = gameObject->getComponent<P64::Comp::CharBody>(0);
    }
    if (body == nullptr) {
        assertf(false, "Zombie prefab is missing its CharBody component");
        return;
    }

    NPC::update(deltaTime);
}

void Zombie_Default::objectValidation()
{
    
}

void Zombie_Default::updateMovement(float deltaTime)
{


    this->desiredVelocity = fm_vec3_t{0,0,0};
    if(this->gameObject && this->target) {

    fm_vec3_t myPos = this->gameObject->pos;
    fm_vec3_t targetPos = this->target->pos;

        if(directPursuit) {

                fm_vec3_t dir = Math_Extended::DirectionBetweenVectors(targetPos, myPos);
                this->desiredVelocity = dir * walkSpeed;

        } else {
                GM_ZombieSurvival* zs = dynamic_cast<GM_ZombieSurvival*>(Game::currentGamemode.get());
                if(zs) {

                Navigation::NavigationGraph* nGraph = zs->navGraph.get();
                if(nGraph->cachedPaths.contains(this->target->id)) {
                fm_vec3_t nodePos = nGraph->nodes[this->currentNode].pos;
                


                fm_vec3_t dir = Math_Extended::DirectionBetweenVectors(nodePos, myPos);
                this->desiredVelocity = dir * walkSpeed;          
                    debugf("pursuing node: %d\n", this->currentNode);

                if(nGraph->inNodeRadius(myPos, this->currentNode)) {

                    // Move up the path toward the target.
                    this->currentNode = nGraph->cachedPaths[this->target->id].path[this->currentNode];
                    if(this->currentNode == INVALID_NODE) {
                        this->directPursuit = true;
                    }
                }

                }
            }
        }
    }
    fm_vec3_t dVelocity = desiredVelocity;
    fm_vec3_t axis = fm_vec3_t{0, 1, 0};

    fm_vec3_t curDirection = this->gameObject->rot * fm_vec3_t{0.0f, 0.0f, 1.0f};
    curDirection.y = 0.0f;

    fm_vec3_norm(&curDirection, &curDirection);
    dVelocity.y = 0.0f;

    if(fm_vec3_len(&dVelocity) > 0.001f) {
        fm_vec3_norm(&dVelocity, &dVelocity);

        float step = Math_Extended::computeYawStepTowardDirection(dVelocity, curDirection, this->rotationSpeed, deltaTime);

        fm_quat_rotate(&this->gameObject->rot, &this->gameObject->rot, &axis, step);
    }

        body->getBody().inputVelocity = this->desiredVelocity;
        body->getBody().moveAndSlide(deltaTime);
}

void Zombie_Default::primaryAttack()
{
}
}




