#include "gamemode.h"

Gamemode::~Gamemode() = default;

Gamemode::Gamemode(uint16_t portCount) : gameRandom(std::random_device{}()) {}

void Gamemode::onGameUpdate(float deltaTime) {}

void Gamemode::playerRespawnRequest(int16_t playerId) {}

void Gamemode::createAISystems()
{
}

void Gamemode::setupAINavigation() {

}

void Gamemode::onDraw2D(float deltaTime) {}

void Gamemode::onGameStart() {

    createAISystems();
}