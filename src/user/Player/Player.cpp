#include "Player.h"
#include "globals/global.h"
#include "utility/splitscreen.h"
#include <algorithm>

Player::Player(int portId) {
    this->portId = portId;

    quadrant bounds = splitscreen::calculateDimensions(portId, splitscreen::curScreenDivisions);
    this->hpBar =  std::make_unique<UI::HealthBar>(bounds, this);
    P64::User::addPanel(this->hpBar.get());
    
};

void Player::kill(P64::Object obj, int16_t Weapon) {

}

void Player::update(float deltaTime) {
    if(this->gameObject == nullptr) {
        this->gameObject = P64::SceneManager::getCurrent().getObjectById(gameObjectId);
        if(this->gameObject != nullptr) {
            this->charBody = gameObject->getComponent<P64::Comp::CharBody>(0);
            this->camera = gameObject->getComponent<P64::Comp::Camera>(0);
        }
        return;
    }
    this->updateInput(deltaTime);
    this->updateMovement(deltaTime);
    this->updateAnimation(deltaTime);
    this->tickView(deltaTime);
}

void Player::tickView(float deltaTime) {
    this->life += deltaTime;

    //this->vBobScale = std::sin(this->life * this->vBobSpeed) * this->vBobScale;

    fm_vec3_t newPos = this->gameObject->pos + this->baseViewPosOffset + this->viewPosOffset;

    float finalBobSpeed = vBobSpeed;
    //debugf("%f\n", finalBobSpeed);
    const float angle1 = std::sin(life * finalBobSpeed) * 0.01;
    const float angle2 = std::sin(life * finalBobSpeed * 0.5) * 0.005;
    viewAngleOffset.x = angle1;
    viewAngleOffset.y = angle2;
    viewAngleOffset.z = 0.0f;
    viewAngleOffset.w = 1.0f;

fm_quat_norm(&viewAngleOffset, &viewAngleOffset);

    fm_quat_t newAngleOffset = gameObject->rot;
    fm_quat_mul(&newAngleOffset, &gameObject->rot, &viewAngleOffset);
    if(this->camera != nullptr) {
        //debugf("Camera Detected!\n");
        this->camera->camera.setPosRot(newPos, newAngleOffset);
    }

}

void Player::updateMovement(float deltaTime) {
    if(!this->isFrozen) {

    fm_vec3_t inputNormal = gameObject->rot * inputVelocity;

    this->baseVelocity += inputNormal * (this->acceleration * deltaTime);


    this->baseVelocity.x = std::clamp(this->baseVelocity.x, -this->walkSpeed * inputNormal.x, this->walkSpeed * inputNormal.x);
    this->baseVelocity.z = std::clamp(this->baseVelocity.z, -this->walkSpeed * inputNormal.z, this->walkSpeed * inputNormal.z);


    if(this->inputVelocity == fm_vec3_t{0, 0, 0} && this->baseVelocity != fm_vec3_t{0, 0, 0}) {
        this->baseVelocity.x -= ((this->acceleration * deltaTime));
        this->baseVelocity.y -= ((this->acceleration * deltaTime));
        this->baseVelocity.z -= ((this->acceleration * deltaTime));
    }
    this->velocity = this->baseVelocity;

    if(this->velocity.x < 1024 && this->velocity.y < 1024 && this->velocity.z < 1024) {

    if(this->charBody != nullptr) {
        //debugf("dt=%f floor=%d y=%f gravity=%f\n", deltaTime, charBody->getBody().isOnFloor(), this->gameObject->pos.y,charBody->getBody().getSettings().gravity);
        this->charBody->getBody().inputVelocity = this->velocity;
        this->charBody->getBody().moveAndSlide(deltaTime);
    }
    } else {
        debugf("VELOCITY TOO LARGE! SLOW THE FUCK DOWN!\n");
    }
    }

}

void Player::updateInput(float deltaTime) {
    joypad_buttons_t buttons = joypad_get_buttons_held(static_cast<joypad_port_t>(this->portId));
    this->inputVelocity = fm_vec3_t{0, 0, 0};

   fm_vec3_t Axis = fm_vec3_t({0, 1, 0});
    fm_quat_t newRot = fm_quat_t({gameObject->rot.x, gameObject->rot.y, gameObject->rot.z, gameObject->rot.w});


    if(canMove) {

        if(buttons.c_up) {
            this->inputVelocity.z = -1;
        } else if(buttons.c_down) {
            this->inputVelocity.z = 1;
        } 
        
        if(buttons.c_left) {
          fm_quat_rotate(&gameObject->rot, &newRot, &Axis, deltaTime);
        } else if(buttons.c_right) {
          fm_quat_rotate(&gameObject->rot, &newRot, &Axis, -1 * deltaTime);
        }
            //debugf("%f, %f, %f\n", inputVelocity.x, inputVelocity.y, inputVelocity.z);
    }
}

void Player::draw(float deltaTime) {
}

void Player::objectValidation() {
    if(this->gameObject == nullptr) {
        this->gameObject = P64::SceneManager::getCurrent().getObjectById(gameObjectId);

        this->charBody = gameObject->getComponent<P64::Comp::CharBody>(0);
        this->camera = gameObject->getComponent<P64::Comp::Camera>(0);

        if(this->charBody != nullptr) {
        }
        return;
    }

}

void Player::onDamage(DamageInfo* dmgInfo)
{
}

uint16_t Player::getHealth()
{
    return this->health;
}

uint16_t Player::getMaxHealth()
{
    return this->maxHealth;
}

bool Player::isDead()
{
    return false;
}


void Player::updateAnimation(float deltaTime) {

}