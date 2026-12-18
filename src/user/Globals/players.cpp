#include "players.h"
#include "player/HumanPlayer.h"
#include <map>
namespace players {

    //
    std::vector<playerPref> playerPreferences{};

    // key is the object Id, pointer is the player class object
    std::map<uint32_t, std::unique_ptr<Player>> Players{};

    // The total number of ports a player has selected for this game.
    uint8_t portCount = 1;

    void addPlayer(uint32_t objectId, std::unique_ptr<Player> player) {

    auto [playerIt, inserted] = players::Players.emplace(objectId, std::move(player));
        Game::objects.add(objectId, playerIt->second.get());
    }

    ///@brief Calculates the distance to the nearest player given a position.
    ///@returns a pair including the nearest player, as well as the distance to that player.
    std::pair<Player*, float> getNearestPlayer(fm_vec3_t curPos)
    {
        Player* nearestPlayer = nullptr;
        float nearestDist = 999999;

        for (const auto& [objectId, pl] : Players) {
            Player* player = pl.get();

            fm_vec3_t playerPos = player->gameObject->pos;
            
            float dist = t3d_vec3_distance2(playerPos, curPos);
            if(dist < nearestDist) {
                nearestDist = dist;
                nearestPlayer = player;
            }

        }
        // final distance but square rooted so it is accurate.
        
        nearestDist = sqrt(nearestDist);
        return std::pair<Player*, float>(nearestPlayer, nearestDist);
    }

}