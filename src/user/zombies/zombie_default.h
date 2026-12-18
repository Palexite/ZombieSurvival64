#include "baseobject.h"
#include "scene/components/animModel.h"
#include "scene/components/charBody.h"
#include "utility/math.h"
#include "../npc.h"
namespace ZClasses {
class Zombie_Default : public NPC {
    public:
    P64::Comp::AnimModel* model = nullptr;
    P64::Comp::CharBody* body = nullptr;
    Zombie_Default(PosRot spawnLocation);

    void update(float deltaTime) override;
    void objectValidation() override;
    void updateMovement(float deltaTime) override;

    void primaryAttack();
};
}