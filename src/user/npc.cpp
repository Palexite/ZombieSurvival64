#include "npc.h"


void NPC::AIThink() {
    if(AISystem) {
        AISystem->think(this);
    }
}

void NPC::update(float deltaTime) {
    Character::update(deltaTime);
}

void NPC::onDamage(DamageInfo* dmgInfo)
{
}

void NPC::updateMovement(float deltaTime) {
}

uint16_t NPC::getHealth()
{
   return this->health;
}

uint16_t NPC::getMaxHealth()
{
    return this->maxHealth;
}

bool NPC::isDead()
{
    return false;
}
