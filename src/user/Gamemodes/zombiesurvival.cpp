#include "zombiesurvival.h"
#include "player/HumanPlayer.h"
#include "Globals/players.h"
#include "AI/ai_zs_defaultzombie.h"
#include "zombies/zombie_default.h"
#include "globals/game.h"
#include "nlohmann/json.hpp"
#include "utility/data.h"
#include <vector>
#include <memory>
#include <map>
#include <algorithm>
#include <iterator>
#include <utility>



GM_ZombieSurvival::~GM_ZombieSurvival() = default;

GM_ZombieSurvival::GM_ZombieSurvival(uint16_t portCount) : Gamemode(portCount) {}

void GM_ZombieSurvival::RoundUpdate() {

        if(!this->roundActive) {

            this->roundTime = this->baseWaveDuration + (this->round * 20);
            this->roundActive = true;
            this->zombiesCanSpawn = true;
            this->round++;
        } else {

            if(this->round > 6) {
                this->escapeSequence();
                return;
            }

            this->roundActive = false;
            this->zombiesCanSpawn = false;
            this->roundTime = this->baseWaveDuration + (this->round * 20) * 0.6f;
        }
}

void GM_ZombieSurvival::createZombies() {

    std::vector<PosRot> availableSpawns = this->cachedZombieSpawns;

    std::shuffle(availableSpawns.begin(), availableSpawns.end(), gameRandom);

    std::unique_ptr<ZClasses::Zombie_Default> newZombie = std::make_unique<ZClasses::Zombie_Default>(availableSpawns[0]);
    const uint16_t objectId = newZombie->gameObjectId;

    
    auto result = zombieBots.emplace(objectId, std::move(newZombie));

    Game::objects.add(objectId, result.first->second.get());

}


void GM_ZombieSurvival::setupAINavigation() {
    navGraph = std::make_unique<Navigation::NavigationGraph>();


    std::string path = "rom:/data/navgraphs/zs_testmap.json"; //+ P64::User::mapSelected.navGraph;
    nlohmann::json json = data::readJSON(path.c_str());



    if(!json.is_discarded()) {
        navGraph->JSONtoNavGraph(json);
    }

}


void GM_ZombieSurvival::onGameStart() {

    Gamemode::onGameStart();
    
    this->setupAINavigation();
    this->rollSigils();

    for(uint32_t i = 0; i < players::portCount; i++) {

        std::unique_ptr<PlayerHuman> newPlayer = std::make_unique<PlayerHuman>(1, i);
        const uint16_t objectId = newPlayer->gameObjectId;
        PlayerHuman* humanPlayer = newPlayer.get();


assertf(objectId != UINT16_MAX,
        "Player %lu prefab failed to initialize. Prefab likely does not exist. check that chars.txt exists in the filesystem and is correct before tearing your hair out.",
        i + 1);


        players::addPlayer(objectId, std::move(newPlayer));
        humanPlayers.emplace(objectId, humanPlayer);
    }

    this->createZombies();
}

void GM_ZombieSurvival::createAISystems()
{
    AISystems.emplace(0, std::make_unique<AI::AI_ZS_DefaultZombie>());

}


void GM_ZombieSurvival::onGameUpdate(float deltaTime) {

    roundTime -= deltaTime;

    if(roundTime <= 0) {
        RoundUpdate();
    }

    // bot think tick
    if(!this->zombieBots.empty()) {
        nextBotThink %= this->zombieBots.size();
        auto botIt = this->zombieBots.begin();
        std::advance(botIt, nextBotThink);

        NPC* zombieBot = botIt->second.get();
        if(zombieBot && !zombieBot->AIDisabled) {

            zombieBot->AIThink();
        }
        
        nextBotThink = (nextBotThink + 1) % this->zombieBots.size();
    } else {
        nextBotThink = 0;
    }

    if(this->nextThreatLevelUpdate <= 0) {
        this->updateThreatLevel();
    }

    this->nextThreatLevelUpdate -= deltaTime;
}


void GM_ZombieSurvival::escapeSequence() {
    this->humansEscaping = true;
    this->roundTime = 30;
}


void GM_ZombieSurvival::lastHumanSequence() {
    this->lastHuman = true;
}


void GM_ZombieSurvival::rollSigils()
{
    
    std::vector<sigilData> availableSpots = this->cachedSigilSpots;

    for(uint16_t i = 0; i < this->numSigils; i++) {

        if(!availableSpots.empty()) {
        std::shuffle(availableSpots.begin(), availableSpots.end(), this->gameRandom);

        std::unique_ptr<Sigil> newSigil = std::make_unique<Sigil>(availableSpots[0].pos, availableSpots[0].nestRadius, availableSpots[0].protectionRadius);
        debugf("%f, %f, %f", availableSpots[0].pos.x, availableSpots[0].pos.y, availableSpots[0].pos.z);
        uint16_t objectId = newSigil->gameObjectId;

        auto [info, inserted] = this->Sigils.emplace(objectId, std::move(newSigil));
        
            Game::objects.add(objectId, info->second.get());
        

        debugf("sigil selected\n");
        availableSpots.erase(availableSpots.begin());

        } else {
            break;
        }
    }
}

std::pair<Sigil*, float> GM_ZombieSurvival::nearestUncorruptedSigil(fm_vec3_t curPos)
{
        Sigil* nearestSigil = nullptr;
        float nearestDist = 999999;

        for (const auto& [objectId, s] : Sigils) {
            Sigil* sigil = s.get();

            if(sigil->isCorrupt) {
                continue;
            }

            fm_vec3_t sigilPos = sigil->gameObject->pos;
            float dist = t3d_vec3_distance(sigilPos, curPos);

            if(dist < nearestDist) {
                nearestDist = dist;
                nearestSigil = sigil;
            }
        }
        return std::pair<Sigil*, float>(nearestSigil, nearestDist);
}

std::pair<PlayerHuman*, float> GM_ZombieSurvival::nearestHuman(fm_vec3_t curPos)
{
        PlayerHuman* nearestHuman = nullptr;
        float nearestDist = 999999;

        for (const auto& [objectId, hp] : humanPlayers) {
            PlayerHuman* humanPlayer = hp;


            fm_vec3_t sigilPos = humanPlayer->gameObject->pos;
            float dist = t3d_vec3_distance(sigilPos, curPos);

            if(dist < nearestDist) {
                nearestDist = dist;
                nearestHuman = humanPlayer;
            }
        }
        return std::pair<PlayerHuman*, float>(nearestHuman, nearestDist);
}

void GM_ZombieSurvival::updateThreatLevel()
{
    if(!humanPlayers.empty()) {
    if(this->currentHumanThreatLevelScan <= humanPlayers.size()) {
        this->currentHumanThreatLevelScan = 0;

        this->globalThreatLevel = this->threatLevelAccumulative / humanPlayers.size();
        this->threatLevelAccumulative = 0;

    } else {
        PlayerHuman* human = this->humanPlayers[currentHumanThreatLevelScan];
        if(human->gameObject) {
            for(uint8_t i = 0; i < this->zombieBots.size(); i++) {
                NPC* zombie = this->zombieBots[i].get();
                if(zombie->gameObject) {
                    float dist = t3d_vec3_distance(zombie->gameObject->pos, human->gameObject->pos);

                    if(dist < THREAT_SCANDISTANCE) {
                        float ratio = (1 - (dist / THREAT_SCANDISTANCE));
                        threatLevelAccumulative += ratio;
                    }

                }
            }
        }

    }
    this->nextThreatLevelUpdate = 0.25;
}
}
