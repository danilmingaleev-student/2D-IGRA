#pragma once
#include <vector>
#include <string>
#include "Entities.h"

struct Room {
    std::string name;
    std::string debuffName;
    std::string requiredItem;
    int debuffDamage;
    std::vector<Monster> monsters;
    Reward reward;
    Fountain fountain; // Фонтан восстановления маны
};
