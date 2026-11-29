#include <windows.h>
#include "Game.h"

int main() {
    // Включаем поддержку UTF-8 в консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Game game;
    game.run();

    return 0;
}