#ifndef FRONTEND
#define FRONTEND

#include "tetris.h"

#define MVADDCH(y, x, c) mvaddch(0 + (y), 0 + (x), c)

#define bool _Bool

#define WIN_INIT(time)        \
    {                         \
        initscr();            \
        noecho();             \
        curs_set(0);          \
        keypad(stdscr, TRUE); \
        timeout(time);        \
    }

void initColors();
void checkScreenSize(int row, int col);
void print_rectangle(int top_y, int bottom_y, int left_x, int right_x);
void printField(int start_y, int start_x, GameInfo_t* game_info);
void printStats(int start_y, int start_x, PieceInfo_t* piece_info,
                GameInfo_t* game_info);
void printControllers(int start_y, int start_x);
void startWindow(int start_y, int start_x, tetris_state* game_state);
void pauseWindow(int start_y, int start_x, tetris_state* game_state);
void printGame(tetris_state* game_state, PieceInfo_t* piece_info,
               GameInfo_t* game_info);

#endif