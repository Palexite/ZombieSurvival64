#pragma once

#include "BaseObject.h"


class Character : public BaseObject {
    public:
    virtual void updateMovement(float deltaTime);
    virtual void updateAnimation(float deltaTime);
    virtual void kill(P64::Object obj, int16_t weapon);
    void update(float deltaTime) override;

    bool isDead = false;
    bool isFrozen = false;
    bool canMove = true;
};