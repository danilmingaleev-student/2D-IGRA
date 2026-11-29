#include "Game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <algorithm>

using namespace std;

Game::Game() : isRunning(true) {
    rooms.resize(5);
    initWorld();
    logMsg = "Добро пожаловать! Очистите все 4 локации от монстров!";
}

void Game::initWorld() {
    // 0. Центральный Хаб
    rooms[HUB] = { "Главный Зал (Хаб)", "Нет", "", 0, {}, { -1, -1, "", "", true } };

    // 1. Руины (Запад) - Без дебаффа -> Дает Противогаз
    rooms[RUINS] = {
        "Древние Руины", "Нет дебаффа", "", 0,
        { {3, 2, 40, 40, 8, true}, {5, 2, 45, 45, 10, true} },
        { 4, 3, "Противогаз", "mask", false }
    };

    // 2. Болота (Юг) - Дебафф Яд -> Нужен Противогаз -> Дает Шубу
    rooms[SWAMP] = {
        "Ядовитые Топи", "Ядовитый газ (-5 HP/шаг)", "mask", 5,
        { {3, 2, 55, 55, 12, true}, {5, 2, 60, 60, 14, true} },
        { 4, 3, "Теплая Шуба", "coat", false }
    };

    // 3. Лед (Север) - Дебафф Мороз -> Нужна Шуба -> Дает Амулет
    rooms[ICE] = {
        "Ледяной Пик", "Лютый мороз (-10 HP/шаг)", "coat", 10,
        { {3, 2, 70, 70, 16, true}, {5, 2, 75, 75, 18, true} },
        { 4, 3, "Огненный Амулет", "amulet", false }
    };

    // 4. Огонь (Восток) - Дебафф Огонь -> Нужен Амулет -> Дает Корону (Победа)
    rooms[FIRE] = {
        "Печь Дракона", "Адское пламя (-15 HP/шаг)", "amulet", 15,
        { {3, 2, 90, 90, 20, true}, {5, 2, 100, 100, 22, true} },
        { 4, 3, "Корона Победителя", "crown", false }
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
    cout << "        НАЧАЛСЯ ПОШАГОВЫЙ БОЙ!\n";
    cout << "========================================\n\n";

    while (player.hp > 0 && m.hp > 0) {
        cout << "Игрок  [ @ ] HP: " << player.hp << "/" << player.maxHp
            << " | Зелий: " << player.heals << "\n";
        cout << "Монстр [ m ] HP: " << m.hp << "/" << m.maxHp << "\n";
        cout << "----------------------------------------\n";
        cout << "[1] Атаковать (Урон: " << player.damage << ")\n";
        cout << "[2] Полечиться (+ " << player.healPower << " HP)\n";
        cout << "Ваш выбор: ";

        char choice = _getch();
        cout << choice << "\n";

        if (choice == '1') {
            m.hp -= player.damage;
            cout << "\n>> Вы нанесли монстру " << player.damage << " урона!\n";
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
            cout << "\n>> Неверная кнопка! Вы пропустили ход.\n";
        }

        if (m.hp > 0) {
            player.hp -= m.damage;
            cout << ">> Монстр атакует в ответ на " << m.damage << " урона!\n";
        }

        cout << "\n----------------------------------------\n";
        Sleep(800);
    }

    if (player.hp <= 0) {
        cout << "\n[!] ВЫ ПОГИБЛИ В БОЮ...\n";
        Sleep(2000);
    }
    else {
        m.alive = false;
        cout << "\n[+] МОНСТР ПОВЕРЖЕН!\n";
        Sleep(1200);
    }
}

void Game::renderScreen() const {
    system("cls");
    const Room& cur = rooms[player.currentRoom];

    cout << "Локация: " << cur.name << "\n";
    cout << "Дебафф:  " << cur.debuffName << "\n";
    cout << "HP: " << player.hp << "/" << player.maxHp
        << " | Урон: " << player.damage
        << " | Зелья: " << player.heals << " шт.\n";
    cout << "Экипировка: ";
    if (player.hasGasMask) cout << "[Противогаз] ";
    if (player.hasCoat) cout << "[Шуба] ";
    if (player.hasFireAmulet) cout << "[Огненный Амулет] ";
    if (!player.hasGasMask && !player.hasCoat && !player.hasFireAmulet) cout << "(нет)";
    cout << "\n\n";

    // Отрисовка комнаты 9x5
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 9; ++x) {
            // Углы
            if (y == 0 && x == 0) { cout << "/"; continue; }
            if (y == 0 && x == 8) { cout << "\\"; continue; }
            if (y == 4 && x == 0) { cout << "\\"; continue; }
            if (y == 4 && x == 8) { cout << "/"; continue; }

            // Верхняя стена и проходы
            if (y == 0) {
                if ((player.currentRoom == HUB || player.currentRoom == SWAMP) && x == 4) cout << "^";
                else cout << "‾";
                continue;
            }
            // Нижняя стена и проходы
            if (y == 4) {
                if ((player.currentRoom == HUB || player.currentRoom == ICE) && x == 4) cout << "v";
                else cout << "_";
                continue;
            }
            // Левая стена и проходы
            if (x == 0) {
                if ((player.currentRoom == HUB || player.currentRoom == FIRE) && y == 2) cout << "<";
                else cout << "|";
                continue;
            }
            // Правая стена и проходы
            if (x == 8) {
                if ((player.currentRoom == HUB || player.currentRoom == RUINS) && y == 2) cout << ">";
                else cout << "|";
                continue;
            }

            // Игрок
            if (player.x == x && player.y == y) {
                cout << "@";
                continue;
            }

            // Монстры
            bool monsterDrawn = false;
            for (const auto& m : cur.monsters) {
                if (m.alive && m.x == x && m.y == y) {
                    cout << "m";
                    monsterDrawn = true;
                    break;
                }
            }
            if (monsterDrawn) continue;

            // Награда
            if (!cur.reward.collected && cur.reward.x == x && cur.reward.y == y) {
                cout << "R";
                continue;
            }

            // Свободное поле
            cout << "-";
        }
        cout << "\n";
    }

    cout << "\nУправление: [W][A][S][D] или Стрелки | [Q] - Выход\n";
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

    // Проверка боя с монстром
    for (auto& m : cur.monsters) {
        if (m.alive && m.x == player.x && m.y == player.y) {
            startBattle(m);
            break;
        }
    }

    if (player.hp <= 0) return;

    // Проверка взятия награды
    if (!cur.reward.collected && cur.reward.x == player.x && cur.reward.y == player.y) {
        if (hasLivingMonsters(player.currentRoom)) {
            logMsg = "Награда заблокирована! Сначала убейте всех монстров (m) в комнате!";
        }
        else {
            cur.reward.collected = true;
            if (cur.reward.itemType == "mask") {
                player.hasGasMask = true;
                logMsg = "Получен [Противогаз]! Ядовитые топи больше не наносят урон!";
            }
            else if (cur.reward.itemType == "coat") {
                player.hasCoat = true;
                logMsg = "Получена [Теплая Шуба]! Ледяной Пик больше не морозит вас!";
            }
            else if (cur.reward.itemType == "amulet") {
                player.hasFireAmulet = true;
                logMsg = "Получен [Огненный Амулет]! Вы защищены от жара Печи Дракона!";
            }
            else if (cur.reward.itemType == "crown") {
                player.hasWon = true;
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
            logMsg += "Дебафф локации отнял " + to_string(cur.debuffDamage) + " HP!";
        }
    }
}

void Game::processInput() {
    char key = _getch();
    if (key == -32 || key == 0) key = _getch(); // Стрелочки

    int nextX = player.x;
    int nextY = player.y;

    if (key == 'w' || key == 'W' || key == 72) nextY--;
    else if (key == 's' || key == 'S' || key == 80) nextY++;
    else if (key == 'a' || key == 'A' || key == 75) nextX--;
    else if (key == 'd' || key == 'D' || key == 77) nextX++;
    else if (key == 'q' || key == 'Q') { isRunning = false; return; }
    else return;

    logMsg = "";

    // Проверяем переход через двери
    if (tryChangeRoom(nextX, nextY)) {
        return;
    }

    // Проверка стен
    if (nextX <= 0 || nextX >= 8 || nextY <= 0 || nextY >= 4) {
        return;
    }

    // Движение игрока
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
        cout << "\n=======================================================\n";
        cout << "   ПОЗДРАВЛЯЕМ! ВЫ ДОБЫЛИ КОРОНУ И ПРОШЛИ ВСЮ ИГРУ!    \n";
        cout << "=======================================================\n";
    }
    else {
        cout << "\n=======================================================\n";
        cout << "                     ИГРА ОКОНЧЕНА                     \n";
        cout << "=======================================================\n";
    }
    cout << "\nНажмите любую клавишу для выхода...";
    _getch();
}