#ifndef TETRIS_FSM_H
#define TETRIS_FSM_H

#include "tetris.h"

typedef enum {
    // SPAWN,
    MOVING,
    // SHIFTING,
    // ATTACHING,
    START,
    PAUSE,
    GAMEOVER,
    EXIT_STATE,
} tetris_state;

int startOrPauseState(int ch, tetris_state* game_state);

// typedef enum {
//     MOVE_UP,
//     MOVE_DOWN,
//     MOVE_RIGHT,
//     MOVE_LEFT,
//     ACTION_BTN,
//     START_BTN,
//     PAUSE_BTN,
//     ESCAPE_BTN,
//     NOSIG
// } signals;

// signals get_signal(int user_input);
// void sigact(signals sig, tetris_state *state, GameInfo_t *stats,
//             PieceInfo_t *piece);
#endif
