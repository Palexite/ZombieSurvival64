#include "aisystem.h"
namespace AI {
class AI_ZS_DefaultZombie : public AI::AISystem {

    void think(NPC* npc) override;
    void priorityCheck(NPC* npc) override;
    void motorUpdate(NPC* npc) override;
};
}