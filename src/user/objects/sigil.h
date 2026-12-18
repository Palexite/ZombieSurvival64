#pragma once

#include "baseobject.h"
#include "scene/sceneManager.h"


struct sigilData {
    fm_vec3_t pos;
    float nestRadius = 0;
    float protectionRadius = 0;
};

class Sigil : public BaseObject {
    public:
    int16_t health = 255;
    float nestRadius = 32;
    float protectionRadius = 32;
    bool isCorrupt = false;
    Sigil(fm_vec3_t pos, float nestRadius, float protectionRadius);
    void onDamage(DamageInfo *dmgInfo) override;

    void update(float deltaTime) override;

    void onCorrupt();

    void onUncorrupt();
};