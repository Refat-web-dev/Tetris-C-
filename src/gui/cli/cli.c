#include "../../brick_game/tetris/frontend.h"
#include "../../brick_game/tetris/tetris.h"

int main() {
    WIN_INIT(50);
    ESCDELAY = 0;
    setlocale(LC_ALL, "");
    srand(time(NULL));
    initColors();
    game_loop();
    endwin();

    return 0;
}
