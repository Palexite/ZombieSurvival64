#pragma once

#include "stdint.h"

class BaseObject;

struct DamageInfo {
    BaseObject *attacker;
    BaseObject *weapon;
    int64_t amount;
    int64_t impact;
    int64_t knockback;
};