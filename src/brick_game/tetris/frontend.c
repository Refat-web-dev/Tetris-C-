#include "frontend.h"

#include "tetris.h"

void initColors() {
    if (has_colors()) {
        start_color();

        init_pair(1, COLOR_CYAN, COLOR_CYAN);
        init_pair(2, COLOR_YELLOW, COLOR_YELLOW);
        init_pair(3, COLOR_MAGENTA, COLOR_MAGENTA);
        init_pair(4, COLOR_BLUE, COLOR_BLUE);
        init_pair(5, COLOR_GREEN, COLOR_GREEN);
        init_pair(6, COLOR_RED, COLOR_RED);
        init_pair(7, COLOR_WHITE, COLOR_WHITE);
        init_pair(8, COLOR_WHITE, COLOR_BLACK);
    } else {
        endwin();
        printf("Your terminal does not support color\n");
        exit(1);
    }
}

void checkScreenSize(int row, int col) {
    if (row < 25 || col < 75) {
        curs_set(true);
        echo();
        endwin();
        printf("\n\nTerminal too small, need at least 25x70\n");
        exit(0);
    }
}

void print_rectangle(int top_y, int bottom_y, int left_x, int right_x) {
    MVADDCH(top_y, left_x, ACS_ULCORNER);

    int i = left_x + 1;

    for (; i < right_x; i++) MVADDCH(top_y, i, ACS_HLINE);
    MVADDCH(top_y, i, ACS_URCORNER);

    for (int i = top_y + 1; i < bottom_y; i++) {
        MVADDCH(i, left_x, ACS_VLINE);
        MVADDCH(i, right_x, ACS_VLINE);
    }

    MVADDCH(bottom_y, left_x, ACS_LLCORNER);
    i = left_x + 1;
    for (; i < right_x; i++) MVADDCH(bottom_y, i, ACS_HLINE);
    MVADDCH(bottom_y, i, ACS_LRCORNER);
}

void printField(int start_y, int start_x, GameInfo_t* game_info) {
    print_rectangle(start_y - 1, start_y + FIELD_Y, start_x - 2,
                    start_x + FIELD_X * 3 + 1);
    print_rectangle(start_y - 1, start_y + 11, start_x + FIELD_X * 3 + 3,
                    start_x + FIELD_X * 3 + 22);

    for (int i = 0; i < FIELD_Y; i++) {
        for (int k = 0; k < FIELD_X; k++) {
            if (game_info->field[i][k]) {
                attron(COLOR_PAIR(game_info->field[i][k]));
                mvprintw(start_y + i, start_x + k * 3, "   ");
                attroff(COLOR_PAIR(game_info->field[i][k]));
            } else {
                attron(COLOR_PAIR(8));
                mvprintw(start_y + i, start_x + k * 3, " . ");
                attroff(COLOR_PAIR(8));
            }
        }
    }
}

void printStats(int start_y, int start_x, PieceInfo_t* piece_info,
                GameInfo_t* game_info) {
    mvprintw(start_y, start_x + FIELD_X * 2 + 15, "Level: %d",
             game_info->level);
    mvprintw(start_y + 1, start_x + FIELD_X * 2 + 15, "Speed: %d",
             (11 - game_info->speed / 9000) * 150);
    mvprintw(start_y + 2, start_x + FIELD_X * 2 + 15, "Score: %d",
             game_info->score);
    mvprintw(start_y + 3, start_x + FIELD_X * 2 + 15, "High score: %d",
             game_info->high_score);
    mvprintw(start_y + 4, start_x + FIELD_X * 2 + 15, "Next: ");

    print_rectangle(start_y + 12, start_y + 20, start_x + FIELD_X * 3 + 3,
                    start_x + FIELD_X * 3 + 22);
    for (int i = 0; i < 6; i++) {
        mvprintw(start_y + 5, start_x + FIELD_X * 2 + 15 + i * 3 - 1, " . ");
        mvprintw(start_y + 5 + 5, start_x + FIELD_X * 2 + 15 + i * 3 - 1,
                 " . ");
    }

    for (int i = 0; i < 4; i++) {
        mvprintw(start_y + 5 + i + 1, start_x + FIELD_X * 2 + 15, ". ");
        mvprintw(start_y + 5 + i + 1, start_x + FIELD_X * 2 + 30, ".");
    }

    for (int i = 0; i < 4; i++) {
        for (int k = 0; k < 4; k++) {
            if (game_info->next[i][k]) {
                attron(COLOR_PAIR(piece_info->next_color));
                mvprintw(start_y + 5 + i + 1,
                         start_x + k * 3 + FIELD_X * 2 + 17, "   ");
                attroff(COLOR_PAIR(piece_info->next_color));
            } else {
                mvprintw(start_y + 5 + i + 1,
                         start_x + k * 3 + FIELD_X * 2 + 17, " . ");
            }
        }
    }
}

void printControllers(int start_y, int start_x) {
    mvprintw(start_y + 12 + 1, start_x + FIELD_X * 2 + 15, "Right:  Arrow R");
    mvprintw(start_y + 13 + 1, start_x + FIELD_X * 2 + 15, "Left:   Arrow L");
    mvprintw(start_y + 14 + 1, start_x + FIELD_X * 2 + 15, "Rotate: Arrow U");
    mvprintw(start_y + 12 + 1 + 3, start_x + FIELD_X * 2 + 15,
             "Down:   Arrow D");
    mvprintw(start_y + 13 + 1 + 3, start_x + FIELD_X * 2 + 15,
             "Start: S / ENTER");
    mvprintw(start_y + 14 + 1 + 3, start_x + FIELD_X * 2 + 15, "Pause: P ");
    mvprintw(start_y + 15 + 1 + 3, start_x + FIELD_X * 2 + 15,
             "Exit:  Q / Esc");
}

void startWindow(int start_y, int start_x, tetris_state* game_state) {
    if (*game_state == START || *game_state == GAMEOVER) {
        attron(COLOR_PAIR(8) | A_BOLD | A_BLINK);
        mvprintw(start_y + (FIELD_Y - 1) / 2, start_x + (FIELD_X - 8) / 2,
                 "   Press  'S'  or   ENTER    ");
        mvprintw(start_y + (FIELD_Y) / 2, start_x + (FIELD_X - 8) / 2,
                 "                             ");
        mvprintw(start_y + (FIELD_Y + 2) / 2, start_x + (FIELD_X - 8) / 2,
                 "      to start the game      ");
        mvprintw(start_y + (FIELD_Y + 5) / 2, start_x + (FIELD_X - 8) / 2,
                 "                             ");
        if (*game_state == GAMEOVER)
            mvprintw(start_y + (FIELD_Y - 20) / 2, start_x + (FIELD_X - 8) / 2,
                     "          GAME OVER          ");
        mvprintw(start_y + (FIELD_Y - 4) / 2, start_x + (FIELD_X - 8) / 2,
                 "                             ");
        attroff(COLOR_PAIR(8) | A_BOLD | A_BLINK);
    }
}

void pauseWindow(int start_y, int start_x, tetris_state* game_state) {
    if (*game_state == PAUSE) {
        attron(COLOR_PAIR(8) | A_BOLD | A_BLINK);
        mvprintw(start_y + (FIELD_Y - 1) / 2, start_x + (FIELD_X - 8) / 2,
                 "      Game   is    paused    ");
        mvprintw(start_y + (FIELD_Y) / 2, start_x + (FIELD_X - 8) / 2,
                 "                             ");
        mvprintw(start_y + (FIELD_Y + 2) / 2, start_x + (FIELD_X - 8) / 2,
                 "      to continue press 'P'  ");
        mvprintw(start_y + (FIELD_Y + 5) / 2, start_x + (FIELD_X - 8) / 2,
                 "                             ");
        mvprintw(start_y + (FIELD_Y - 3) / 2, start_x + (FIELD_X - 8) / 2,
                 "                             ");
        attroff(COLOR_PAIR(8) | A_BOLD | A_BLINK);
    }
}

void printGame(tetris_state* game_state, PieceInfo_t* piece_info,
               GameInfo_t* game_info) {
    if (*game_state != PAUSE) clear();

    int row, col;
    getmaxyx(stdscr, row, col);

    checkScreenSize(row, col);

    int start_y = (row - FIELD_Y) / 2;
    int start_x = (col - FIELD_X * 3 - 22) / 2;

    printField(start_y, start_x, game_info);

    printStats(start_y, start_x, piece_info, game_info);

    printControllers(start_y, start_x);

    startWindow(start_y, start_x, game_state);

    pauseWindow(start_y, start_x, game_state);

    refresh();
}