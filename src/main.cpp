#include "GameSession.h"
#include <cstdlib>
#include <ctime>

int main() {
    srand(time(0)); // seed random

    GameSession game;
    game.StartGame();

    return 0;
}
