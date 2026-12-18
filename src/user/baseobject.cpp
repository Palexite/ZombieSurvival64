#include "baseobject.h"


void BaseObject::objectValidation() {

}

void BaseObject::update(float deltaTime) {
    
        if(this->gameObject == nullptr) {
            this->gameObject = P64::SceneManager::getCurrent().getObjectById(this->gameObjectId);
        }
}