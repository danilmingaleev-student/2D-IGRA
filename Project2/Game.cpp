#include "Game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <algorithm>

using namespace std;

Game::Game() : isRunning(true) {
    rooms.resize(5);
    initWorld();
    logMsg = "Добро пожаловать! Соберите 4 реликвии, чтобы снять печать с Босса!";
}

void Game::initWorld() {
    // 0. Хаб: на позиции (6, 1) находится Главный Босс (200 HP, 24 урона)
    rooms[HUB] = {
        "Главный Зал (Хаб)", "Нет", "", 0,
        { {6, 1, 200, 200, 24, true, "Древний Архидемон"} },
        { -1, -1, "", "", true }
    };

    // 1. Руины (Запад) -> Противогаз
    rooms[RUINS] = {
        "Древние Руины", "Нет дебаффа", "", 0,
        { {3, 2, 40, 40, 8, true, "Скелет"}, {5, 2, 45, 45, 10, true, "Скелет-воин"} },
        { 4, 3, "Противогаз", "mask", false }
    };

    // 2. Болота (Юг) -> Шуба
    rooms[SWAMP] = {
        "Ядовитые Топи", "Ядовитый газ (-5 HP/шаг)", "mask", 5,
        { {3, 2, 55, 55, 12, true, "Топейник"}, {5, 2, 60, 60, 14, true, "Болотная тварь"} },
        { 4, 3, "Теплая Шуба", "coat", false }
    };

    // 3. Лед (Север) -> Огненный Амулет
    rooms[ICE] = {
        "Ледяной Пик", "Лютый мороз (-10 HP/шаг)", "coat", 10,
        { {3, 2, 70, 70, 16, true, "Ледяной голем"}, {5, 2, 75, 75, 18, true, "Снежный призрак"} },
        { 4, 3, "Огненный Амулет", "amulet", false }
    };

    // 4. Огонь (Восток) -> Сердце Дракона (4-я реликвия)
    rooms[FIRE] = {
        "Печь Дракона", "Адское пламя (-15 HP/шаг)", "amulet", 15,
        { {3, 2, 90, 90, 20, true, "Огненный элементаль"}, {5, 2, 100, 100, 22, true, "Магматический страж"} },
        { 4, 3, "Сердце Дракона", "relic", false }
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
    cout << "       НАЧАЛСЯ БОЙ: " << m.name << "!\n";
    cout << "========================================\n\n";

    while (player.hp > 0 && m.hp > 0) {
        cout << "Игрок   [ @ ] HP: " << player.hp << "/" << player.maxHp
            << " | Зелий: " << player.heals << "\n";
        cout << m.name << " HP: " << m.hp << "/" << m.maxHp << "\n";
        cout << "----------------------------------------\n";
        cout << "[1] Атаковать (Урон: " << player.damage << ")\n";
        cout << "[2] Полечиться (+ " << player.healPower << " HP)\n";
        cout << "Ваш выбор: ";

        char choice = _getch();
        cout << choice << "\n";

        if (choice == '1') {
            m.hp -= player.damage;
            cout << "\n>> Вы нанесли " << player.damage << " урона врагу!\n";
        }
        else if (choice == '2') {
            if (player.heals > 0) {
                player.hp = min(player.maxHp, player.hp + player.healPower);
                player.heals--;
                cout << "\n>> Вы выпили зелье! Здоровье восстановлено.\n";
            }
            else {
                cout << "\n>> Зелья закончились!\n";
            }
        }
        else {
            cout << "\n>> Промах по кнопке! Ход пропущен.\n";
        }

        if (m.hp > 0) {
            player.hp -= m.damage;
            cout << ">> " << m.name << " атакует вас на " << m.damage << " урона!\n";
        }

        cout << "\n----------------------------------------\n";
        Sleep(800);
    }

    if (player.hp <= 0) {
        cout << "\n[!] ВЫ ПАЛИ В БОЮ...\n";
        Sleep(2000);
    }
    else {
        m.alive = false;
        cout << "\n[+] " << m.name << " ПОВЕРЖЕН!\n";
        Sleep(1500);
    }
}

void Game::renderScreen() const {
    system("cls");
    const Room& cur = rooms[player.currentRoom];

    cout << "Локация: " << cur.name << "\n";
    cout << "Дебафф:  " << cur.debuffName << "\n";
    cout << "HP: " << player.hp << "/" << player.maxHp
        << " | Зелья: " << player.heals << " шт.\n";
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

            // Отрисовка монстров или Босса
            if (player.currentRoom == HUB) {
                const auto& boss = cur.monsters[0];
                if (boss.alive && boss.x == x && boss.y == y) {
                    if (player.hasAllRelics()) cout << "B"; // Босс пробужден
                    else cout << "X";                     // Печать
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

    cout << "\n[WASD / Стрелки] - Ходить | [Q] - Выход\n";
    if (player.currentRoom == HUB) {
        if (!player.hasAllRelics()) cout << "(X - Запечатанный Босс. Соберите 4 реликвии)\n";
        else cout << "(B - БОСС ПРОБУДИЛСЯ! СРАЗИТЕСЬ С НИМ!)\n";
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

    // Взаимодействие в Хабе (Босс / Печать)
    if (player.currentRoom == HUB) {
        auto& boss = cur.monsters[0];
        if (boss.alive && boss.x == player.x && boss.y == player.y) {
            if (player.hasAllRelics()) {
                startBattle(boss);
                if (!boss.alive) {
                    player.hasWon = true; // Финальная победа
                }
            }
            else {
                logMsg = "Печать нерушима! Соберите реликвии во всех 4 порталах!";
            }
        }
        return;
    }

    // Взаимодействие с монстрами в других комнатах
    for (auto& m : cur.monsters) {
        if (m.alive && m.x == player.x && m.y == player.y) {
            startBattle(m);
            break;
        }
    }

    if (player.hp <= 0) return;

    // Взятие награды
    if (!cur.reward.collected && cur.reward.x == player.x && cur.reward.y == player.y) {
        if (hasLivingMonsters(player.currentRoom)) {
            logMsg = "Сначала победите всех монстров (m) в этой комнате!";
        }
        else {
            cur.reward.collected = true;
            player.heals += 1; // +1 зелье за каждую награду!

            if (cur.reward.itemType == "mask") {
                player.hasGasMask = true;
                logMsg = "Получен [Противогаз] и +1 Зелье! Ядовитые топи теперь безопасны!";
            }
            else if (cur.reward.itemType == "coat") {
                player.hasCoat = true;
                logMsg = "Получена [Теплая Шуба] и +1 Зелье! Мороз вам больше не страшен!";
            }
            else if (cur.reward.itemType == "amulet") {
                player.hasFireAmulet = true;
                logMsg = "Получен [Огненный Амулет] и +1 Зелье! Жар дракона не обжигает!";
            }
            else if (cur.reward.itemType == "relic") {
                player.hasDragonRelic = true;
                logMsg = "Получено [Сердце Дракона] и +1 Зелье! Печать в Хабе сломлена!";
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
            logMsg += "Дебафф отнял " + to_string(cur.debuffDamage) + " HP!";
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
        cout << "  ПОБЕДА! ВЫ ПОВЕРГЛИ АРХИДЕМОНА И СПАСЛИ ПОДЗЕМЕЛЬЕ!          \n";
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