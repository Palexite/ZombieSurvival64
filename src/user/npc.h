#pragma once

#include "character.h"
#include "AI/aisystem.h"
#include "AI/navgraph.h"


#include "script/userScript.h"
#include "scene/sceneManager.h"

#include "interfaces/idamageable.h"

#include <queue>

class NPC : public Character, IDamageable {
    public:
    void AIThink();

    // STATS //
        uint16_t health = 100;
        uint16_t maxHealth = 100;
        float walkSpeed = 1;

    // MOVEMENT //
        fm_vec3_t desiredVelocity = fm_vec3_t{0, 0, 0};
        float rotationSpeed = 2;

    // AI //
        P64::Object* target = nullptr;
        AI::AISystem* AISystem = nullptr;
        task currentTask = task::TASK_ATTACK_TARGET;

    /// @brief The node that we are currently at.

    NodeID currentNode = 0;



    /// @brief Move toward the object instead of obeying navigation path.
    bool directPursuit = false;

    /// @brief disables AI thinking logic.
    bool AIDisabled = false;

    void onDamage(DamageInfo *dmgInfo) override;
    uint16_t getHealth() override;
    uint16_t getMaxHealth() override;
    void update(float deltaTime) override;
    void updateMovement(float deltaTime) override;
    bool isDead() override;
};