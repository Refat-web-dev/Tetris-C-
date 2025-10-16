#ifndef TETRIS_H
#define TETRIS_H

#define _DEFAULT_SOURCE

#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "fsm.h"

#define FIELD_Y 20
#define FIELD_X 10

typedef enum {
    Start,
    Pause,
    Terminate,
    Left,
    Right,
    Up,
    Down,
    Action
} UserAction_t;

typedef struct {
    int **field;
    int **next;
    int score;
    int high_score;
    int level;
    int speed;
    int pause;
} GameInfo_t;

typedef struct {
    int y;
    int x;
    int color;
    int next_color;
    int **piece;
} PieceInfo_t;

extern int pieces[7][4][4];
void copyRandomPiece(int **dest, int src[4][4]);

void game_loop();
int getRandomNum();

// void userInput(UserAction_t action, bool hold);

// GameInfo_t updateCurrentState();

#endif