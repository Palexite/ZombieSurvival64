#pragma once

#include "utility/structshared.h"

class IDamageable {
    virtual void onDamage(DamageInfo *dmgInfo) = 0;
    virtual uint16_t getHealth() = 0;
    virtual uint16_t getMaxHealth() = 0;
    virtual bool isDead() = 0;
};