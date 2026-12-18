#include "healthbar.h"
#include "Player/Player.h"
#include "libdragon.h"

namespace UI {

    HealthBar::HealthBar(quadrant bounds, Player* owner) : Panel(bounds) {
        this->myPlayer = owner;

        this->progressBar_Spr = (sprite_t*)P64::AssetManager::getByIndex("tex/ui/life.sprite"_asset);
        this->white_Spr = (sprite_t*)P64::AssetManager::getByIndex("tex/white.sprite"_asset);
    }

    void HealthBar::draw(float deltaTime) {
        
        if(progressBar_Spr && white_Spr) {
            if(this->myPlayer) {
                uint16_t health = myPlayer->health;
                rdpq_blitparms_t bgBarBlit{};

                bgBarBlit.scale_x = bounds.w * 0.32;
                bgBarBlit.scale_y = bounds.h * 0.025;
                float finalX = bounds.w * 0.1;
                float finalY = bounds.h * 0.9;
                rdpq_set_prim_color(RGBA32(0, 25, 0, 180));
                rdpq_sprite_blit(this->white_Spr, finalX, finalY, &bgBarBlit);
                rdpq_set_prim_color(RGBA16(31, 31, 31, 1));
                
                rdpq_blitparms_t fgBarBlit{};
                
                fgBarBlit.scale_x = ((bounds.w * 0.32) / 32) * (health / 100.0f);
                fgBarBlit.scale_y = (bounds.h * 0.025) / 32;
                
                
                rdpq_set_prim_color(RGBA32(0, 255, 0, 255));
                rdpq_sprite_blit(this->progressBar_Spr, finalX, finalY, &fgBarBlit);
                rdpq_set_prim_color(RGBA16(31, 31, 31, 1));
            }
        }
    }

}