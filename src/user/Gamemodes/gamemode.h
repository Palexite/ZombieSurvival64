#pragma once

/// @brief Rerepesents rules of the game, as well as other behaviors.
#include "utility/math.h"
#include <random>
#include "AI/aisystem.h"
#include "AI/navgraph.h"
#include <map>

class Gamemode {

public:
    Gamemode(uint16_t portCount);
    virtual ~Gamemode();

    virtual void onGameStart();
    
    virtual void onDraw2D(float deltaTime);

    virtual void onGameUpdate(float deltaTime);

    virtual void playerRespawnRequest(int16_t playerId);

    virtual void createAISystems();

    virtual void setupAINavigation();

    std::unique_ptr<Navigation::NavigationGraph> navGraph = nullptr;

    std::map<uint16_t, std::unique_ptr<AI::AISystem>> AISystems = {};

    std::mt19937 gameRandom;


};