#pragma once


#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "libdragon.h"
#include <stdint.h>

#include "utility/structshared.h"


class BaseObject {
    public:
    virtual void objectValidation();
    virtual void update(float deltaTime);
    virtual void onDamage(DamageInfo* dmgInfo);

    P64::Object* gameObject = nullptr;
    uint16_t gameObjectId = -1;
};

