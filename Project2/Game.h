#pragma once
#include <vector>
#include <string>
#include "Entities.h"
#include "World.h"

class Game {
private:
    Player player;
    std::vector<Room> rooms;
    std::string logMsg;
    bool isRunning;

    void initWorld();
    bool hasLivingMonsters(RoomID rId) const;
    void startBattle(Monster& m);
    void renderScreen() const;
    void processInput();
    bool tryChangeRoom(int nextX, int nextY);
    void checkInteractions();
    void applyDebuffs();

public:
    Game();
    void run();
};