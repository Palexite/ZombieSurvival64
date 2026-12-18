#pragma once

#include "stdint.h"
#include <array>
#include <vector>
#include "baseobject.h"

class ObjectRegistry {
    struct Entry {
        uint16_t id;
        BaseObject* object;
    };

    std::array<uint16_t, 65536> sparse_{};
    std::vector<Entry> dense_;

public:
    bool add(uint16_t id, BaseObject* object);

    BaseObject* find(uint16_t id) const;

    bool remove(uint16_t id);

    void update(float deltaTime);

};