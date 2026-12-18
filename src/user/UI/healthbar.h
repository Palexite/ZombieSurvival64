#pragma once

#include "Panel.h"

class Player;

namespace UI {
    class HealthBar : public Panel {
        sprite_t* white_Spr = nullptr;
        sprite_t* progressBar_Spr = nullptr;

        public:
        Player* myPlayer = nullptr;
        HealthBar(quadrant bounds, Player* owner);
        void draw(float deltaTime) override;
    };
}