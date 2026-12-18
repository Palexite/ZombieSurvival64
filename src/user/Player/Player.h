#pragma once

#include "libdragon.h"
#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "scene/components/charBody.h"
#include "scene/components/camera.h"
#include "scene/components/animModel.h"

#include "interfaces/idamageable.h"
#include "../character.h"

#include "ui/healthbar.h"

class Player : public Character, IDamageable {
    public:
    int16_t maxHealth = 100;
    int16_t health = 100;

    bool dead = false;


    float walkSpeed = 4.0f;
    float acceleration = 16.0f;
    float life = 0.0f;
    float vBobScale = 0.05f;
    float vBobSpeed = 1.0f;

    // OBJECTS //

    P64::Object* viewModel;

    // UI ELEMENTS //
    std::unique_ptr<UI::HealthBar> hpBar = nullptr;

    fm_vec3_t inputVelocity = fm_vec3_t({0, 0, 0});
    fm_vec3_t baseVelocity = fm_vec3_t({0, 0, 0});
    fm_vec3_t velocity = fm_vec3_t({0, 0, 0});

    fm_vec3_t baseViewPosOffset = fm_vec3_t({0, 1.2, 0});
    fm_vec3_t viewPosOffset = fm_vec3_t({0, 0, 0});
    fm_quat_t viewAngleOffset = fm_quat_t{1, 0, 0, 0};

    int portId = 1;

    P64::Comp::CharBody *charBody = nullptr;
    P64::Comp::Camera *camera = nullptr;

    P64::Comp::AnimModel *playerModel = nullptr;



    Player(int portId);
    virtual ~Player() = default;
    void kill(P64::Object obj, int16_t weapon) override;

    virtual void draw(float deltaTime);
    virtual void tickView(float deltaTime);

    virtual void updateInput(float deltaTime);

    void updateMovement(float deltaTime) override;
    void updateAnimation(float deltaTime) override;

    void update(float deltaTime) override;
    void objectValidation() override;

    
    void onDamage(DamageInfo *dmgInfo) override;
    uint16_t getHealth() override;
    uint16_t getMaxHealth() override;
    bool isDead() override;
};