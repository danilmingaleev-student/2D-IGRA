#include "Game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

// ALPHA v0.5: Базовый прототип перемещения и комнат
Game::Game() : isRunning(true) {
    rooms.resize(5);
    initWorld();
    logMsg = "[Alpha v0.5] Тест перемещения по 5 локациям.";
}

void Game::initWorld() {
    rooms[HUB] = { "Хаб (Тест)", "Нет", "", 0, {}, { -1, -1, "", "", true } };
    rooms[RUINS] = { "Руины", "Нет", "", 0, { {4, 2, 30, 30, 10, true} }, { 4, 3, "Маска", "mask", false } };
    rooms[SWAMP] = { "Болото", "Яд", "mask", 5, { {4, 2, 40, 40, 10, true} }, { 4, 3, "Шуба", "coat", false } };
    rooms[ICE] = { "Ледник", "Холод", "coat", 10, { {4, 2, 50, 50, 10, true} }, { 4, 3, "Амулет", "amulet", false } };
    rooms[FIRE] = { "Вулкан", "Огонь", "amulet", 15, { {4, 2, 60, 60, 10, true} }, { 4, 3, "Корона", "crown", false } };
}
// ==========================================
// Финальный босс Архидемон, печать и баланс статов
// ==========================================
bool Game::hasLivingMonsters(RoomID rId) const {
    for (const auto& m : rooms[rId].monsters) {
        if (m.alive) return true;
    }
    return false;
}

// В Alpha v0.5 пошагового боя еще нет — просто быстрый размен ударами
void Game::startBattle(Monster& m) {
    player.hp -= m.damage;
    m.alive = false;
    logMsg = "[Авто-бой Alpha] Монстр убит! Потеряно HP: " + to_string(m.damage);
}

void Game::renderScreen() const {
    system("cls");
    const Room& cur = rooms[player.currentRoom];

    cout << "=== CONSOLE RPG [ALPHA v0.5] ===\n";
    cout << "Комната: " << cur.name << " | HP: " << player.hp << "\n\n";

    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 9; ++x) {
            if (y == 0 && x == 0) { cout << "/"; continue; }
            if (y == 0 && x == 8) { cout << "\\"; continue; }
            if (y == 4 && x == 0) { cout << "\\"; continue; }
            if (y == 4 && x == 8) { cout << "/"; continue; }
            if (y == 0) { cout << "‾"; continue; }
            if (y == 4) { cout << "_"; continue; }
            if (x == 0 || x == 8) { cout << "|"; continue; }

            if (player.x == x && player.y == y) { cout << "@"; continue; }

            bool mDrawn = false;
            for (const auto& m : cur.monsters) {
                if (m.alive && m.x == x && m.y == y) { cout << "m"; mDrawn = true; break; }
            }
            if (mDrawn) continue;

            if (!cur.reward.collected && cur.reward.x == x && cur.reward.y == y) { cout << "R"; continue; }

            cout << "-";
        }
        cout << "\n";
    }
    cout << "\n" << logMsg << "\n";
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
    for (auto& m : cur.monsters) {
        if (m.alive && m.x == player.x && m.y == player.y) {
            startBattle(m);
            break;
        }
    }
    if (!cur.reward.collected && cur.reward.x == player.x && cur.reward.y == player.y && !hasLivingMonsters(player.currentRoom)) {
        cur.reward.collected = true;
        if (cur.reward.itemType == "mask") player.hasGasMask = true;
        if (cur.reward.itemType == "coat") player.hasCoat = true;
        if (cur.reward.itemType == "amulet") player.hasFireAmulet = true;
        if (cur.reward.itemType == "crown") player.hasWon = true;
        logMsg = "Награда собрана!";
    }
}

void Game::applyDebuffs() {}

void Game::processInput() {
    int key = _getch();
    int nextX = player.x, nextY = player.y;
    if (key == 0 || key == 224) {
        int arrow = _getch();
        if (arrow == 72) nextY--;
        else if (arrow == 80) nextY++;
        else if (arrow == 75) nextX--;
        else if (arrow == 77) nextX++;
    }
    else {
        if (key == 'w' || key == 'W') nextY--;
        else if (key == 's' || key == 'S') nextY++;
        else if (key == 'a' || key == 'A') nextX--;
        else if (key == 'd' || key == 'D') nextX++;
        else if (key == 'q' || key == 'Q') { isRunning = false; return; }
    }

    if (tryChangeRoom(nextX, nextY)) return;
    if (nextX <= 0 || nextX >= 8 || nextY <= 0 || nextY >= 4) return;

    player.x = nextX;
    player.y = nextY;
    checkInteractions();
}

void Game::run() {
    while (isRunning && player.hp > 0 && !player.hasWon) {
        renderScreen();
        processInput();
    }
}
