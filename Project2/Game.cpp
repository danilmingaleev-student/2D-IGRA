#include "Game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <algorithm>

using namespace std;

Game::Game() : isRunning(true) {
    rooms.resize(5);
    initWorld();
    logMsg = "Добро пожаловать! Зачищайте комнаты, прокачивайте героя и сломайте печать!";
}

void Game::initWorld() {
    // 0. Хаб: Главный Босс
    rooms[HUB] = {
        "Главный Зал (Хаб)", "Нет", "", 0,
        { {6, 1, 220, 220, 20, true, "Древний Архидемон"} },
        { -1, -1, "", "", true }
    };

    // 1. Руины (Запад) - Разминка
    rooms[RUINS] = {
        "Древние Руины", "Нет дебаффа", "", 0,
        {
            {2, 1, 30, 30, 6, true, "Хрупкий Скелет"},
            {5, 3, 50, 50, 7, true, "Бронированный Зомби"}
        },
        { 4, 2, "Противогаз", "mask", false }
    };

    // 2. Болота (Юг) - Яд
    rooms[SWAMP] = {
        "Ядовитые Топи", "Ядовитый газ (-4 HP/шаг)", "mask", 4,
        {
            {3, 1, 50, 50, 9, true, "Ядовитый Слизень"},
            {6, 2, 65, 65, 11, true, "Болотная Кикимора"}
        },
        { 2, 3, "Теплая Шуба", "coat", false }
    };

    // 3. Лед (Север) - Мороз
    rooms[ICE] = {
        "Ледяной Пик", "Лютый мороз (-7 HP/шаг)", "coat", 7,
        {
            {2, 3, 70, 70, 13, true, "Морозный Волк"},
            {5, 1, 95, 95, 14, true, "Ледяной Голем"}
        },
        { 4, 3, "Огненный Амулет", "amulet", false }
    };

    // 4. Огонь (Восток) - Пламя
    rooms[FIRE] = {
        "Печь Дракона", "Адское пламя (-10 HP/шаг)", "amulet", 10,
        {
            {3, 3, 85, 85, 16, true, "Адский Бес"},
            {6, 1, 120, 120, 18, true, "Лавовый Цербер"}
        },
        { 2, 2, "Сердце Дракона", "relic", false }
    };
}

bool Game::hasLivingMonsters(RoomID rId) const {
    for (const auto& m : rooms[rId].monsters) {
        if (m.alive) return true;
    }
    return false;
}

void Game::startBattle(Monster& m) {
    system("cls");
    cout << "\n========================================\n";
    cout << "       БОЙ С: " << m.name << "!\n";
    cout << "========================================\n\n";

    while (player.hp > 0 && m.hp > 0) {
        cout << "Игрок   [ @ ] HP: " << player.hp << "/" << player.maxHp
            << " | Зелий: " << player.heals << "\n";
        cout << m.name << " HP: " << m.hp << "/" << m.maxHp << "\n";
        cout << "----------------------------------------\n";
        cout << "[1] Атаковать (Урон: " << player.damage << ")\n";
        cout << "[2] Выпить зелье (+ " << player.healPower << " HP)\n";
        cout << "Действие: ";

        char choice = _getch();
        cout << choice << "\n";

        if (choice == '1') {
            m.hp -= player.damage;
            cout << "\n>> Вы нанесли " << player.damage << " урона!\n";
        }
        else if (choice == '2') {
            if (player.heals > 0) {
                player.hp = min(player.maxHp, player.hp + player.healPower);
                player.heals--;
                cout << "\n>> Здоровье восстановлено зельем!\n";
            }
            else {
                cout << "\n>> Зелья закончились!\n";
            }
        }
        else {
            cout << "\n>> Промах мимо кнопки! Ход потерян.\n";
        }

        if (m.hp > 0) {
            player.hp -= m.damage;
            cout << ">> " << m.name << " бьет в ответ на " << m.damage << " урона!\n";
        }

        cout << "\n----------------------------------------\n";
        Sleep(700);
    }

    if (player.hp <= 0) {
        cout << "\n[!] ВЫ ПАЛИ В БОЮ...\n";
        Sleep(2000);
    }
    else {
        m.alive = false;
        cout << "\n[+] " << m.name << " ПОВЕРЖЕН!\n";
        Sleep(1200);
    }
}

void Game::renderScreen() const {
    system("cls");
    const Room& cur = rooms[player.currentRoom];

    cout << "Локация: " << cur.name << "\n";
    cout << "Дебафф:  " << cur.debuffName << "\n";
    cout << "Герой:   HP " << player.hp << "/" << player.maxHp
        << " | Урон: " << player.damage
        << " | Зелья: " << player.heals << " (+ " << player.healPower << " HP)\n";
    cout << "Реликвии: ";
    if (player.hasGasMask) cout << "[Маска] ";
    if (player.hasCoat) cout << "[Шуба] ";
    if (player.hasFireAmulet) cout << "[Амулет] ";
    if (player.hasDragonRelic) cout << "[Сердце Дракона] ";
    if (!player.hasGasMask && !player.hasCoat && !player.hasFireAmulet && !player.hasDragonRelic) cout << "(нет)";
    cout << "\n\n";

    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 9; ++x) {
            if (y == 0 && x == 0) { cout << "/"; continue; }
            if (y == 0 && x == 8) { cout << "\\"; continue; }
            if (y == 4 && x == 0) { cout << "\\"; continue; }
            if (y == 4 && x == 8) { cout << "/"; continue; }

            if (y == 0) {
                if ((player.currentRoom == HUB || player.currentRoom == SWAMP) && x == 4) cout << "^";
                else cout << "‾";
                continue;
            }
            if (y == 4) {
                if ((player.currentRoom == HUB || player.currentRoom == ICE) && x == 4) cout << "v";
                else cout << "_";
                continue;
            }
            if (x == 0) {
                if ((player.currentRoom == HUB || player.currentRoom == FIRE) && y == 2) cout << "<";
                else cout << "|";
                continue;
            }
            if (x == 8) {
                if ((player.currentRoom == HUB || player.currentRoom == RUINS) && y == 2) cout << ">";
                else cout << "|";
                continue;
            }

            if (player.x == x && player.y == y) {
                cout << "@";
                continue;
            }

            // Отрисовка монстров/Босса
            if (player.currentRoom == HUB) {
                const auto& boss = cur.monsters[0];
                if (boss.alive && boss.x == x && boss.y == y) {
                    if (player.hasAllRelics()) cout << "B";
                    else cout << "X";
                    continue;
                }
            }
            else {
                bool monsterDrawn = false;
                for (const auto& m : cur.monsters) {
                    if (m.alive && m.x == x && m.y == y) {
                        cout << "m";
                        monsterDrawn = true;
                        break;
                    }
                }
                if (monsterDrawn) continue;
            }

            if (!cur.reward.collected && cur.reward.x == x && cur.reward.y == y) {
                cout << "R";
                continue;
            }

            cout << "-";
        }
        cout << "\n";
    }

    cout << "\n[WASD / Стрелки] - Двигаться | [Q] - Выход\n";
    if (player.currentRoom == HUB) {
        if (!player.hasAllRelics()) cout << "(X - Запечатанный Босс. Очистите все 4 комнаты)\n";
        else cout << "(B - БОСС ПРОБУЖДЕН! СРАЗИТЕСЬ С НИМ!)\n";
    }
    if (!logMsg.empty()) {
        cout << ">>> " << logMsg << "\n";
    }
}

bool Game::tryChangeRoom(int nextX, int nextY) {
    if (player.currentRoom == HUB) {
        if (nextY == 0 && nextX == 4) { player.currentRoom = ICE;   player.x = 4; player.y = 3; return true; }
        if (nextY == 4 && nextX == 4) { player.currentRoom = SWAMP; player.x = 4; player.y = 1; return true; }
        if (nextX == 0 && nextY == 2) { player.currentRoom = RUINS; player.x = 7; player.y = 2; return true; }
        if (nextX == 8 && nextY == 2) { player.currentRoom = FIRE;  player.x = 1; player.y = 2; return true; }
    }
    else {
        if (player.currentRoom == ICE && nextY == 4 && nextX == 4) { player.currentRoom = HUB; player.x = 4; player.y = 1; return true; }
        if (player.currentRoom == SWAMP && nextY == 0 && nextX == 4) { player.currentRoom = HUB; player.x = 4; player.y = 3; return true; }
        if (player.currentRoom == RUINS && nextX == 8 && nextY == 2) { player.currentRoom = HUB; player.x = 1; player.y = 2; return true; }
        if (player.currentRoom == FIRE && nextX == 0 && nextY == 2) { player.currentRoom = HUB; player.x = 7; player.y = 2; return true; }
    }
    return false;
}

void Game::checkInteractions() {
    Room& cur = rooms[player.currentRoom];

    // Босс в Хабе
    if (player.currentRoom == HUB) {
        auto& boss = cur.monsters[0];
        if (boss.alive && boss.x == player.x && boss.y == player.y) {
            if (player.hasAllRelics()) {
                startBattle(boss);
                if (!boss.alive) player.hasWon = true;
            }
            else {
                logMsg = "Печать нерушима! Соберите реликвии во всех 4 комнатах!";
            }
        }
        return;
    }

    // Монстры
    for (auto& m : cur.monsters) {
        if (m.alive && m.x == player.x && m.y == player.y) {
            startBattle(m);
            break;
        }
    }

    if (player.hp <= 0) return;

    // Сбор награды + ПРОКАЧКА ГЕРОЯ
    if (!cur.reward.collected && cur.reward.x == player.x && cur.reward.y == player.y) {
        if (hasLivingMonsters(player.currentRoom)) {
            logMsg = "Награда под стражей! Победите всех монстров (m) в этой комнате!";
        }
        else {
            cur.reward.collected = true;
            player.heals += 1; // Всегда +1 зелье

            if (cur.reward.itemType == "mask") {
                player.hasGasMask = true;
                player.maxHp += 15;
                player.damage += 5;
                player.hp = player.maxHp; // Полное исцеление
                logMsg = "[Противогаз] взят! Прокачка: +15 Макс.HP, +5 Урон, +1 Зелье! HP восстановлено!";
            }
            else if (cur.reward.itemType == "coat") {
                player.hasCoat = true;
                player.maxHp += 20;
                player.damage += 7;
                player.hp = player.maxHp;
                logMsg = "[Теплая Шуба] взята! Прокачка: +20 Макс.HP, +7 Урон, +1 Зелье! HP восстановлено!";
            }
            else if (cur.reward.itemType == "amulet") {
                player.hasFireAmulet = true;
                player.maxHp += 25;
                player.damage += 8;
                player.hp = player.maxHp;
                logMsg = "[Огненный Амулет] взят! Прокачка: +25 Макс.HP, +8 Урон, +1 Зелье! HP восстановлено!";
            }
            else if (cur.reward.itemType == "relic") {
                player.hasDragonRelic = true;
                player.maxHp += 30;
                player.damage += 10;
                player.healPower += 10; // Зелья лечат еще сильнее
                player.hp = player.maxHp;
                logMsg = "[Сердце Дракона] взято! +30 Макс.HP, +10 Урон, +10 Сила зелий! Печать Хаба сломлена!";
            }
        }
    }
}

void Game::applyDebuffs() {
    const Room& cur = rooms[player.currentRoom];
    if (cur.debuffDamage > 0) {
        bool isProtected = false;
        if (cur.requiredItem == "mask" && player.hasGasMask)    isProtected = true;
        if (cur.requiredItem == "coat" && player.hasCoat)       isProtected = true;
        if (cur.requiredItem == "amulet" && player.hasFireAmulet) isProtected = true;

        if (!isProtected) {
            player.hp -= cur.debuffDamage;
            if (!logMsg.empty()) logMsg += " | ";
            logMsg += "Дебафф нанес " + to_string(cur.debuffDamage) + " урона!";
        }
    }
}

void Game::processInput() {
    int key = _getch();
    int nextX = player.x;
    int nextY = player.y;
    bool moved = false;

    if (key == 0 || key == 224) {
        int arrow = _getch();
        if (arrow == 72) { nextY--; moved = true; }
        else if (arrow == 80) { nextY++; moved = true; }
        else if (arrow == 75) { nextX--; moved = true; }
        else if (arrow == 77) { nextX++; moved = true; }
    }
    else {
        if (key == 'w' || key == 'W' || key == (unsigned char)'ц' || key == (unsigned char)'Ц') { nextY--; moved = true; }
        else if (key == 's' || key == 'S' || key == (unsigned char)'ы' || key == (unsigned char)'Ы') { nextY++; moved = true; }
        else if (key == 'a' || key == 'A' || key == (unsigned char)'ф' || key == (unsigned char)'Ф') { nextX--; moved = true; }
        else if (key == 'd' || key == 'D' || key == (unsigned char)'в' || key == (unsigned char)'В') { nextX++; moved = true; }
        else if (key == 'q' || key == 'Q' || key == (unsigned char)'й' || key == (unsigned char)'Й') { isRunning = false; return; }
    }

    if (!moved) return;
    logMsg = "";

    if (tryChangeRoom(nextX, nextY)) return;

    if (nextX <= 0 || nextX >= 8 || nextY <= 0 || nextY >= 4) return;

    player.x = nextX;
    player.y = nextY;

    checkInteractions();
    if (player.hp > 0 && !player.hasWon) {
        applyDebuffs();
    }
}

void Game::run() {
    while (isRunning && player.hp > 0 && !player.hasWon) {
        renderScreen();
        processInput();
    }

    system("cls");
    if (player.hasWon) {
        cout << "\n=================================================================\n";
        cout << "  ВЕЛИКАЯ ПОБЕДА! ВЫ ОДОЛЕЛИ АРХИДЕМОНА И ПРОШЛИ ВСЮ ИГРУ!      \n";
        cout << "=================================================================\n";
    }
    else {
        cout << "\n=================================================================\n";
        cout << "                       ИГРА ОКОНЧЕНА                             \n";
        cout << "=================================================================\n";
    }
    cout << "\nНажмите любую клавишу для завершения...";
    _getch();
}