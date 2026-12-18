#include "sigil.h"
#include "utility/assets.h"

Sigil::Sigil(fm_vec3_t pos, float nestRadius, float protectionRadius) {
        this->gameObjectId = P64::SceneManager::getCurrent().addObject(utility::assets::findAssetIndex("prefabs/objects/Sigil.pf"), pos);
}

void Sigil::onDamage(DamageInfo* dmgInfo) {
    if(this->health - dmgInfo->amount > 0) {
        this->health -= dmgInfo->amount;
    } else {
        this->health = 0;
        if(this->isCorrupt) onUncorrupt();
        else onCorrupt();
    }
}

void Sigil::onCorrupt() {
    this->isCorrupt = true;
    this->health = 512;
}

void Sigil::onUncorrupt() {
    this->isCorrupt = false;
    this->health = 255;
}

void Sigil::update(float deltaTime) {
    if(gameObject == nullptr) {
        this->gameObject = P64::SceneManager::getCurrent().getObjectById(this->gameObjectId);
    }
}
