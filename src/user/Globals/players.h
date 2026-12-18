
#include "libdragon.h"
#include "player/Player.h"
#include "globals/game.h"
#include <memory>
#include <vector>
#include <map>

namespace players {

    struct playerPref {
        int Character;
        color_t playerColor;
    };

    extern std::vector<playerPref> playerPreferences;
    extern std::map<uint32_t, std::unique_ptr<Player>> Players;
    extern uint8_t portCount;
    extern void addPlayer(uint32_t objectId, std::unique_ptr<Player> player);
    extern std::pair<Player*, float> getNearestPlayer(fm_vec3_t curPos);
}