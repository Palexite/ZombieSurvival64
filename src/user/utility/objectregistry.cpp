#include "objectregistry.h"

bool ObjectRegistry::add(uint16_t id, BaseObject* object) {
    if (id == UINT16_MAX || object == nullptr ||
        sparse_[id] != 0 || dense_.size() >= UINT16_MAX) {
        return false;
    }

    dense_.push_back({id, object});
    sparse_[id] = static_cast<uint16_t>(dense_.size());
    return true;
}

BaseObject* ObjectRegistry::find(uint16_t id) const {
    const uint16_t slot = sparse_[id];
    return slot == 0 ? nullptr : dense_[slot - 1].object;
}

bool ObjectRegistry::remove(uint16_t id) {
    const uint16_t slot = sparse_[id];
    if (slot == 0) {
        return false;
    }

    const size_t index = slot - 1;
    const size_t last = dense_.size() - 1;

    if (index != last) {
        dense_[index] = dense_[last];
        sparse_[dense_[index].id] = static_cast<uint16_t>(index + 1);
    }

    dense_.pop_back();
    sparse_[id] = 0;
    return true;
}

void ObjectRegistry::update(float deltaTime) {
    for (const Entry& entry : dense_) {
        entry.object->update(deltaTime);
    }
}