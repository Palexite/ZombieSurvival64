#pragma once

#include "gamemode.h"
#include "objects/sigil.h"
#include "npc.h"
#include "utility/math.h"
#include <map>

#define THREAT_SCANDISTANCE 32

class PlayerHuman;

class GM_ZombieSurvival : public Gamemode {

public:
    GM_ZombieSurvival(uint16_t portCount);
    ~GM_ZombieSurvival();

    void onGameUpdate(float deltaTime) override;

    void onGameStart() override;

    void createAISystems() override;

    void setupAINavigation() override;

    void deferredPlayerUpdate();

    void RoundUpdate();

    void createZombies();

    void escapeSequence();

    void lastHumanSequence();

    void rollSigils();

    std::pair<Sigil*, float> nearestUncorruptedSigil(fm_vec3_t curPos);
    std::pair<PlayerHuman*, float> nearestHuman(fm_vec3_t curPos);
    void updateThreatLevel();


    float baseWaveDuration = 60;


    // One human has their threat level scanned every 0.25 seconds. when this value reaches 1 more above the port count, that means compute average and submit to globalThreatLevel.
    uint8_t currentHumanThreatLevelScan = 0;
    // In typical zs, the infliction indicator (AKA fear-o-meter) scans for a single player only.
    // Since this game has split screen multiplayer, well, we just average out the threat level for every player combined, with the indicator shared amongst all of them.
    // When half the splitscreen humans die, music changes to the zombie track.
    float threatLevelAccumulative = 0;
    float globalThreatLevel = 0;
    float nextThreatLevelUpdate = 0;

    std::vector<sigilData> cachedSigilSpots{};
        std::vector<PosRot> cachedZombieSpawns{};


    std::map<uint16_t, std::unique_ptr<Sigil>> Sigils{};

    std::map<uint16_t, std::unique_ptr<NPC>> zombieBots{};
    std::map<uint16_t, PlayerHuman*> humanPlayers{};

    // Which bot should have their thinking ticked
    uint8_t nextBotThink = 0;

    uint16_t round = 0;
    int16_t numSigils = 2;
    uint8_t startingZombieBotCount = 4;
    uint8_t maxZombieCount = 16;
    uint8_t maxZombieBotsIncreasePerWave = 2;

    float roundTime = 120;
    bool roundActive = false;
    bool humansEscaping = false;
    bool lastHuman = false;
    bool zombiesCanSpawn = false;
    bool allSigilsCorrupted = false;

};