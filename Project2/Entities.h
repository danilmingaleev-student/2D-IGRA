#pragma once
#include <string>

enum RoomID { HUB = 0, RUINS = 1, SWAMP = 2, ICE = 3, FIRE = 4 };

struct Monster {
    int x, y;
    int hp, maxHp;
    int damage;
    bool alive;
    std::string name = "Монстр";
};

struct Reward {
    int x, y;
    std::string name;
    std::string itemType; 
    bool collected;
};

// Новый объект: Фонтан маны
struct Fountain {
    int x, y;
    bool used = false;
};

struct Player {
    int x = 4;
    int y = 2;
    int hp = 100;
    int maxHp = 100;
    
    // Новая система Маны
    int mp = 50;
    int maxMp = 50;
    
    int damage = 20;
    int heals = 3;
    int healPower = 35;
    RoomID currentRoom = HUB;

    bool hasGasMask = false;     
    bool hasCoat = false;        
    bool hasFireAmulet = false;  
    bool hasDragonRelic = false; 
    bool hasWon = false;

    bool hasAllRelics() const {
        return hasGasMask && hasCoat && hasFireAmulet && hasDragonRelic;
    }
};
