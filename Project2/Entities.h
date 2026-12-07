#pragma once
#include <string>

// Идентификаторы комнат
enum RoomID { HUB = 0, RUINS = 1, SWAMP = 2, ICE = 3, FIRE = 4 };
// Ветка feature-magic-system: система маны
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
    std::string itemType; // "mask", "coat", "amulet", "relic"
    bool collected;
};

struct Player {
    int x = 4;
    int y = 2;
    int hp = 100;
    int maxHp = 100;
    int damage = 25;
    int heals = 3;
    int healPower = 35;
    RoomID currentRoom = HUB;

    // Реликвии для снятия печати
    bool hasGasMask = false;     // Руины
    bool hasCoat = false;        // Топи
    bool hasFireAmulet = false;  // Лед
    bool hasDragonRelic = false; // Огонь
    bool hasWon = false;

    // Проверка, собраны ли все 4 реликвии
    bool hasAllRelics() const {
        return hasGasMask && hasCoat && hasFireAmulet && hasDragonRelic;
    }
};
