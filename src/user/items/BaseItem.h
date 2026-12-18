#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "baseobject.h"
#include "Player/Player.h"
#include "data/items_def.h"
#include "scene/components/animModel.h"
#include <cstdint>
class BaseItem : public BaseObject {
    public:
    uint16_t itemID = 0;
    uint16_t remantlenodeID = 0;
    uint16_t quantity = 1;

    Item_Def* itemData = nullptr;
    
    //  VIEW MODEL STUFF //
    P64::Object* viewModel = nullptr;
    P64::Comp::AnimModel* viewAnimModel = nullptr;


    Player* owner = nullptr;

    BaseItem(Player* owner, Item_Def* itemData);

    /// @brief Called when the player triggers the primary action (typically back trigger) (e.g. for shooting gun, swinging melee weapon, etc.)
    virtual void onPrimaryUse();

    /// @brief For secondary actions (A Button) (Useful for triggering weapon abilities, or apply meds to another person).
    virtual void onSecondaryUse();
    // When the item becomes active in the player's hand. This is where object construction happens. Keep in mind, objects are deferred until itemSetup.
    virtual void onEquip();

    ///@brief Called when the item's game object is initiated, and is ready to be setup.
    virtual void itemSetup();


    /// @brief for updating the position of the gameObject so it stays in the players hands.
    virtual void bonePosUpdate(float deltaTime);

    ///@brief For peforming cleanups and destroying objects.
    virtual void onUnequip();
/// @brief Note: an item's update method is only ever called when it is equipped.
    void update(float deltaTime) override;
};