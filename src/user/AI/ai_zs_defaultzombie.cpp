#include "ai_zs_defaultzombie.h"
#include "globals/game.h"
#include "gamemodes/gamemode.h"
#include "gamemodes/zombiesurvival.h"
#include "player/player.h"
#include "player/HumanPlayer.h"
#include "utility/math.h"
namespace AI {
    void AI_ZS_DefaultZombie::priorityCheck(NPC* npc) {


        
        GM_ZombieSurvival* zs = dynamic_cast<GM_ZombieSurvival*>(Game::currentGamemode.get());

        // Find an uncorrupted sigil.
        if(zs && npc->gameObject) {
            if(!zs->allSigilsCorrupted) {
                std::pair<Sigil*, float> sigilPair = zs->nearestUncorruptedSigil(npc->gameObject->pos);

                if(sigilPair.first && sigilPair.first->gameObject) {
                    npc->currentTask = TASK_ATTACK_TARGET;
                    npc->target = sigilPair.first->gameObject;
                }
                                
            } else {

                // Skip distance check, focus on the player now.
                    std::pair<PlayerHuman*, float> nearestHuman = zs->nearestHuman(npc->gameObject->pos);
                    if(nearestHuman.first) {
                        npc->currentTask = TASK_ATTACK_TARGET;
                        npc->target = nearestHuman.first->gameObject;
                    }
                    return;
            }

        
        // Are we close to a human?
        std::pair<Player*, float> nearestHuman = zs->nearestHuman(npc->gameObject->pos);

            // If the human is close enough, kill it instead of focusing on the uncorrupted sigil.
        if(nearestHuman.second < 20) {
                npc->currentTask = TASK_ATTACK_TARGET;
                npc->target = nearestHuman.first->gameObject;
        }

        }

        // well this is a zs AI, so not sure what you're expecting beyond here.
        
    }


    void AI_ZS_DefaultZombie::motorUpdate(NPC* npc)
    {
        if(npc && npc->target) {
            fm_vec3_t castDirection = Math_Extended::DirectionBetweenVectors(npc->target->pos, npc->gameObject->pos);
            P64::Coll::Raycast ray = P64::Coll::Raycast::create(npc->gameObject->pos, castDirection, 100, P64::Coll::RaycastColliderTypeFlags::ALL, false, 0b01110111);
            


            P64::Coll::RaycastHit hitRes;


            P64::SceneManager::getCurrent().getCollision().raycast(ray, hitRes);
            if(hitRes.didHit && hitRes.hitObjectId == npc->target->id) {

                // target is in clear sight, so pursue it.
                debugf("IS PURSUING!\n");
                npc->directPursuit = true;
            } else {
                // Consult the navigation graph because the target cannot be reached from here.
                npc->directPursuit = false;

                Navigation::NavigationGraph* graph = Game::currentGamemode->navGraph.get();
                NodeID goal = graph->nearestAccessibleNodeToPos(npc->target->pos).first;

                // Set the node we should begin following for starters. Objectively, it is the one that is closest and unblocked.
                NodeID from = graph->nearestAccessibleNodeToPos(npc->gameObject->pos).first;

                if(graph) {
                    auto it = graph->cachedPaths.find(npc->target->id);

                    if(it == graph->cachedPaths.end() || it->second.rootNode != goal) {

                        std::array<NodeID, MAX_NODES> newPath = graph->reverseBFS(goal);
                        debugf("another BFS lesgoo\n");
                        if(it == graph->cachedPaths.end()) {
                            it = graph->cachedPaths.emplace(npc->target->id, newPath).first;
                            graph->cachedPaths[it->first].rootNode = goal;
                    } else {
                            graph->cachedPaths.erase(it);
                            it = graph->cachedPaths.emplace(npc->target->id, newPath).first;
                            graph->cachedPaths[it->first].rootNode = goal;
                    
                        }
                        debugf("resetting\n");
                        const NodeID next = from;
                    if(next != INVALID_NODE) {
                    npc->currentNode = next;
                    } else {
                        // Unless your nav nodes fucking suck and are completely unreachable, this should never happen.
                        //npc->directPursuit = true;
                    }
                    }
                
                }
            }

        }    

    }

    void AI_ZS_DefaultZombie::think(NPC* npc)
    {
        priorityCheck(npc);
        motorUpdate(npc);

    }
}