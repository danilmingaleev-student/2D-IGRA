#include "Game.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <thread>  // Для универсальной паузы (сна)
#include <chrono>  // Для времени

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
// Для Linux делаем свой аналог _getch() без сторонних программ
#include <termios.h>
#include <unistd.h>
int linux_getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#define _getch linux_getch
#endif

using namespace std;

// Универсальная очистка экрана
void clearScreen() {
#ifdef _WIN32
    clearScreen();
#else
    // В Linux очищаем экран через escape-последовательность (быстро и без лагов)
    cout << "\033[2J\033[1;1H";
#endif
}

// Универсальная пауза
void sleepMs(int ms) {
    this_thread::sleep_for(chrono::milliseconds(ms));
}

using namespace std;

Game::Game() : isRunning(true) {
    rooms.resize(5);
    initWorld();
    logMsg = "Мега-патч 2.0: Магия, мана и алтари! Очистите подземелье!";
}

void Game::initWorld() {
    // 0. Хаб: Главный Босс + Фонтан маны на (2, 1)
    rooms[HUB] = { 
        "Главный Зал (Хаб)", "Безопасная зона", "", 0, 
        { {6, 1, 260, 260, 24, true, "Древний Архидемон (БОСС)"} }, 
        { -1, -1, "", "", true },
        { 2, 1, false } // Фонтан
    };

    // 1. Руины (Запад)
    rooms[RUINS] = {
        "Древние Руины", "Нет дебаффа", "", 0,
        { 
            {5, 1, 30, 30, 6,  true, "Пещерный Паук"},
            {5, 3, 40, 40, 8,  true, "Скелет-Лазутчик"},
            {3, 2, 50, 50, 10, true, "Каменная Гаргулья"}
        },
        { 2, 2, "Противогаз", "mask", false },
        { 2, 3, false }
    };

    // 2. Болота (Юг)
    rooms[SWAMP] = {
        "Ядовитые Топи", "Ядовитый газ (-5 HP/шаг)", "mask", 5,
        { 
            {2, 2, 55, 55, 10, true, "Кислотная Жаба"},
            {6, 2, 65, 65, 12, true, "Болотный Упырь"},
            {4, 2, 80, 80, 14, true, "Чумной Древень"}
        },
        { 4, 3, "Теплая Шуба", "coat", false },
        { 6, 3, false }
    };

    // 3. Лед (Север)
    rooms[ICE] = {
        "Ледяной Пик", "Лютый мороз (-10 HP/шаг)", "coat", 10,
        { 
            {2, 2, 75,  75,  13, true, "Морозный Волк"},
            {6, 2, 90,  90,  15, true, "Снежный Йети"},
            {4, 2, 110, 110, 17, true, "Ледяной Голем"}
        },
        { 4, 1, "Огненный Амулет", "amulet", false },
        { 2, 1, false }
    };

    // 4. Огонь (Восток)
    rooms[FIRE] = {
        "Печь Дкакона", "Адское пламя (-15 HP/шаг)", "amulet", 15,
        { 
            {3, 1, 95,  95,  16, true, "Огненный Бес"},
            {3, 3, 115, 115, 18, true, "Лавовый Червь"},
            {5, 2, 140, 140, 20, true, "Магмовый Рыцарь"}
        },
        { 6, 2, "Сердце Дракона", "relic", false },
        { 6, 1, false }
    };
}

bool Game::hasLivingMonsters(RoomID rId) const {
    for (const auto& m : rooms[rId].monsters) {
        if (m.alive) return true;
    }
    return false;
}

void Game::startBattle(Monster& m) {
    clearScreen();
    cout << "\n============================================\n";
    cout << "   БОЙ: " << m.name << "\n";
    cout << "============================================\n\n";

    while (player.hp > 0 && m.hp > 0) {
        cout << "Герой [ @ ]   HP: " << player.hp << "/" << player.maxHp
             << " | MP: " << player.mp << "/" << player.maxMp
             << " | Зелий: " << player.heals << "\n";
        cout << m.name << " [ m ] HP: " << m.hp << "/" << m.maxHp 
             << " | Урон: " << m.damage << "\n";
        cout << "--------------------------------------------\n";
        cout << "[1] Атака мечом (Урон: " << player.damage << ")\n";
        cout << "[2] Выпить зелье (+ " << player.healPower << " HP)\n";
        cout << "[3] Огненный шар (Урон: " << player.damage * 2 << " | 20 MP)\n";
        cout << "[4] Вампиризм (Урон: " << player.damage << ", +25 HP | 15 MP)\n";
        cout << "Ваш ход: ";

        char choice = _getch();
        cout << choice << "\n";

        bool playerActed = false;

        if (choice == '1') {
            // Шанс крита 20%
            bool isCrit = (rand() % 5 == 0);
            int finalDmg = isCrit ? player.damage * 2 : player.damage;
            m.hp -= finalDmg;
            if (isCrit) cout << "\n>> КРИТИЧЕСКИЙ УДАР! Нанесено " << finalDmg << " урона!\n";
            else cout << "\n>> Вы ударили мечом на " << finalDmg << " урона!\n";
            playerActed = true;
        }
        else if (choice == '2') {
            if (player.heals > 0) {
                player.hp = min(player.maxHp, player.hp + player.healPower);
                player.heals--;
                cout << "\n>> Вы выпили зелье здоровья!\n";
                playerActed = true;
            } else {
                cout << "\n>> Нет зелий!\n";
            }
        }
        else if (choice == '3') {
            if (player.mp >= 20) {
                player.mp -= 20;
                int spellDmg = player.damage * 2 + 10;
                m.hp -= spellDmg;
                cout << "\n>> ОГНЕННЫЙ ШАР испепеляет врага на " << spellDmg << " маг. урона!\n";
                playerActed = true;
            } else {
                cout << "\n>> Недостаточно маны! (Нужно 20 MP)\n";
            }
        }
        else if (choice == '4') {
            if (player.mp >= 15) {
                player.mp -= 15;
                m.hp -= player.damage;
                player.hp = min(player.maxHp, player.hp + 25);
                cout << "\n>> ВАМПИРИЗМ: Вы украли жизнь врага (+25 HP)!\n";
                playerActed = true;
            } else {
                cout << "\n>> Недостаточно маны! (Нужно 15 MP)\n";
            }
        } else {
            cout << "\n>> Пропуск хода!\n";
            playerActed = true;
        }

        if (playerActed && m.hp > 0) {
            player.hp -= m.damage;
            cout << ">> " << m.name << " атакует вас на " << m.damage << " урона!\n";
        }

        cout << "\n--------------------------------------------\n";
        sleepMs(750);
    }

    if (player.hp <= 0) {
        cout << "\n[!] ВЫ ПАЛИ В БОЮ С " << m.name << "...\n";
        Sleep(2000);
    } else {
        m.alive = false;
        cout << "\n[+] ВРАГ ПОВЕРЖЕН!\n";
        Sleep(1200);
    }
}

void Game::renderScreen() const {
    clearScreen();
    const Room& cur = rooms[player.currentRoom];

    cout << "Локация: " << cur.name << " | Дебафф: " << cur.debuffName << "\n";
    cout << "Герой: HP: " << player.hp << "/" << player.maxHp
         << " | MP: " << player.mp << "/" << player.maxMp
         << " | Урон: " << player.damage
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

            // Отрисовка Босса
            if (player.currentRoom == HUB) {
                const auto& boss = cur.monsters[0];
                if (boss.alive && boss.x == x && boss.y == y) {
                    if (player.hasAllRelics()) cout << "B";
                    else cout << "X";
                    continue;
                }
            } else {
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

            // Награда
            if (!cur.reward.collected && cur.reward.x == x && cur.reward.y == y) {
                cout << "R";
                continue;
            }

            // Фонтан маны F
            if (!cur.fountain.used && cur.fountain.x == x && cur.fountain.y == y) {
                cout << "F";
                continue;
            }

            cout << "-";
        }
        cout << "\n";
    }

    cout << "\n[WASD] - Ход | [F] - Фонтан маны | [R] - Награда | [Q] - Выход\n";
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
    } else {
        if (player.currentRoom == ICE   && nextY == 4 && nextX == 4) { player.currentRoom = HUB; player.x = 4; player.y = 1; return true; }
        if (player.currentRoom == SWAMP && nextY == 0 && nextX == 4) { player.currentRoom = HUB; player.x = 4; player.y = 3; return true; }
        if (player.currentRoom == RUINS && nextX == 8 && nextY == 2) { player.currentRoom = HUB; player.x = 1; player.y = 2; return true; }
        if (player.currentRoom == FIRE  && nextX == 0 && nextY == 2) { player.currentRoom = HUB; player.x = 7; player.y = 2; return true; }
    }
    return false;
}

void Game::checkInteractions() {
    Room& cur = rooms[player.currentRoom];

    // Босс в хабе
    if (player.currentRoom == HUB) {
        auto& boss = cur.monsters[0];
        if (boss.alive && boss.x == player.x && boss.y == player.y) {
            if (player.hasAllRelics()) {
                startBattle(boss);
                if (!boss.alive) player.hasWon = true;
            } else {
                logMsg = "Барьер не сломать! Сначала добудьте 4 реликвии!";
            }
        }
    }

    // Проверка фонтана маны F
    if (!cur.fountain.used && cur.fountain.x == player.x && cur.fountain.y == player.y) {
        cur.fountain.used = true;
        player.mp = player.maxMp;
        player.hp = min(player.maxHp, player.hp + 30);
        logMsg = "Вы испили из Фонтана Магии (F): Мана полностью восстановлена, +30 HP!";
    }

    // Бой с монстрами
    for (auto& m : cur.monsters) {
        if (m.alive && m.x == player.x && m.y == player.y) {
            startBattle(m);
            break;
        }
    }

    if (player.hp <= 0) return;

    // Подбор награды
    if (!cur.reward.collected && cur.reward.x == player.x && cur.reward.y == player.y) {
        if (hasLivingMonsters(player.currentRoom)) {
            logMsg = "Сначала победите всех врагов в комнате!";
        } else {
            cur.reward.collected = true;
            player.maxHp += 25;
            player.hp = min(player.maxHp, player.hp + 25);
            player.maxMp += 20; // Прокачка маны!
            player.mp = player.maxMp;
            player.damage += 8;
            player.heals += 1;

            string boost = " (Level UP: +25 HP, +20 MP, +8 Урон, +1 Зелье)";

            if (cur.reward.itemType == "mask") {
                player.hasGasMask = true;
                logMsg = "Взят [Противогаз]!" + boost;
            } else if (cur.reward.itemType == "coat") {
                player.hasCoat = true;
                logMsg = "Взята [Шуба]!" + boost;
            } else if (cur.reward.itemType == "amulet") {
                player.hasFireAmulet = true;
                logMsg = "Взят [Огненный Амулет]!" + boost;
            } else if (cur.reward.itemType == "relic") {
                player.hasDragonRelic = true;
                logMsg = "Взято [Сердце Дракона]! Печать в Хабе пала!" + boost;
            }
        }
    }
}

void Game::applyDebuffs() {
    const Room& cur = rooms[player.currentRoom];
    if (cur.debuffDamage > 0) {
        bool isProtected = false;
        if (cur.requiredItem == "mask"   && player.hasGasMask)    isProtected = true;
        if (cur.requiredItem == "coat"   && player.hasCoat)       isProtected = true;
        if (cur.requiredItem == "amulet" && player.hasFireAmulet) isProtected = true;

        if (!isProtected) {
            player.hp -= cur.debuffDamage;
            if (!logMsg.empty()) logMsg += " | ";
            logMsg += "Дебафф снял " + to_string(cur.debuffDamage) + " HP!";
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
        else if (key == 'd' || key == 'D' || key == (unsigned char)'в' || key == (unsigned char)'В') { nextX++; moved = true; } // <-- ЗДЕСЬ БЫЛ МИНУС, ТЕПЕРЬ ПЛЮС!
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

    clearScreen();
    if (player.hasWon) {
        cout << "\n=================================================================\n";
        cout << "  ПОБЕДА! ВЫ ОВЛАДЕЛИ МАГИЕЙ И ПОВЕРГЛИ ДРЕВНЕГО АРХИДЕМОНА!     \n";
        cout << "=================================================================\n";
    } else {
        cout << "\n=================================================================\n";
        cout << "                       ИГРА ОКОНЧЕНА                             \n";
        cout << "=================================================================\n";
    }
    cout << "\nНажмите любую клавишу для завершения...";
    _getch();
}
