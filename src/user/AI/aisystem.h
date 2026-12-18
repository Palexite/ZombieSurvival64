#pragma once

class NPC;

enum task {
        TASK_ATTACK_TARGET = 0x0
};

namespace AI {
class AISystem {

    public:
    // For optimization, Every frame calls this function only once between every AI System that is being used.
    // e.g. 4 agents means 4 times slower.
    virtual void think(NPC* npc) = 0;
    virtual void priorityCheck(NPC* npc) = 0;

    /// @brief the behavioral response of the AI knowing the task, target, and other factors. (e.g. movement, attacking)
    /// @param npc 
    virtual void motorUpdate(NPC* npc) = 0;
};
}
