#include "character.h"


void Character::kill(P64::Object obj, int16_t weapon) {

}

void Character::updateMovement(float deltaTime) {
}

void Character::update(float deltaTime) {
    if(!isFrozen) {
        this->updateMovement(deltaTime);
    }
}

void Character::updateAnimation(float deltaTime) {
    
}