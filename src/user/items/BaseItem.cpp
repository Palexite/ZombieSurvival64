#include "BaseItem.h"


BaseItem::BaseItem(Player* owner, Item_Def* itemData) : itemData(itemData), owner(owner)  {
    
}

void BaseItem::onEquip() {
    this->gameObjectId = P64::SceneManager::getCurrent().addObject(itemData->prefab_ID);

}



void BaseItem::onUnequip() {
    if(this->gameObject != nullptr) {
        this->gameObject->remove();
        this->gameObject = nullptr;
    }
}

void BaseItem::itemSetup() {
    if(this->gameObject && this->owner && this->owner->viewModel) {
        P64::Object *vm = this->owner->viewModel;
    
        P64::Comp::AnimModel* viewModel = vm->getComponent<P64::Comp::AnimModel>(0);
        
        
    }
}
    /// meh, come back to this. the Engine does not have the ability to get the position or parent an object onto a model's bone. does nothing right now.
void BaseItem::bonePosUpdate(float deltaTime) {



    if(this->gameObject && this->owner && viewModel) {

        
    }

}


void BaseItem::update(float deltaTime) {
    if(this->gameObject == nullptr) {
        this->gameObject = P64::SceneManager::getCurrent().getObjectById(this->gameObjectId);


    
        if(this->gameObject != nullptr) {
            this->itemSetup();
        }
    }


    this->bonePosUpdate(deltaTime);
}

void BaseItem::onPrimaryUse()
{
}

void BaseItem::onSecondaryUse()
{
}
