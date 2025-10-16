#include "fsm.h"

int startOrPauseState(int ch, tetris_state* game_state) {
    if (((*game_state == START || *game_state == GAMEOVER) && ch != 'S' &&
         ch != 's' && ch != '\n' && ch != '\r' && ch != KEY_ENTER &&
         ch != 'Q' && ch != 'q' && ch != 27) ||
        (*game_state == PAUSE && ch != 'P' && ch != 'p' && ch != 'Q' &&
         ch != 'q' && ch != 27)) {
        return 1;
    }
    return 0;
}

// signals get_signal(int user_input) {
//     signals rc = NOSIG;
//     switch (user_input) {
//         case KEY_LEFT:
//             rc = MOVE_LEFT;
//             break;
//         case KEY_RIGHT:
//             rc = MOVE_RIGHT;
//             break;
//         case KEY_DOWN:
//             rc = MOVE_DOWN;
//             break;
//         case 'q':
//         case 'Q':
//         case 27:
//             rc = ESCAPE_BTN;
//             break;
//         case 's':
//         case 'S':
//             rc = START_BTN;
//             break;
//         case 'p':
//         case 'P':
//             rc = PAUSE_BTN;
//             break;
//         case ' ':
//         case KEY_UP:
//             rc = ACTION_BTN;
//             break;
//         default:
//             break;
//     }
//     return rc;
// };

// void moveDovn(PieceInfo_t piece) { piece.y++; }
// void moveRight(PieceInfo_t piece) { piece.x++; }
// void moveLeft(PieceInfo_t piece) { piece.x--; }

// // void on_start_state(signals sig, tetris_state *state) {
// //     switch (sig) {
// //         case START_BTN:
// //             *state = SPAWN;
// //             break;
// //         case ESCAPE_BTN:
// //             *state = EXIT_STATE;
// //             break;
// //         default:
// //             *state = START;
// //             break;
// //     }
// // }

// // void on_spawn_state(tetris_state *state, GameInfo_t *stats,
// //                     PieceInfo_t *piece) {
// //     if (stats->level > 10)
// //         *state = GAMEOVER;
// //     else {
// //         *state = MOVING;
// //     }
// // }

// // void on_moving_state(signals sig, tetris_state *state, PieceInfo_t *piece)
// {
// //     switch (sig) {
// //         case ACTION_BTN:
// //             rotate_piece(piece);
// //             break;
// //         case MOVE_DOWN:
// //             movedown(piece);
// //             break;
// //         case MOVE_RIGHT:
// //             moveright(piece);
// //             break;
// //         case MOVE_LEFT:
// //             moveleft(piece);
// //             break;
// //         case ESCAPE_BTN:
// //             *state = EXIT_STATE;
// //             break;
// //         default:
// //             break;
// //     }

// //     if (*state != EXIT_STATE) {
// //         *state = SHIFTING;
// //     }
// // }

// void sigact(signals sig, tetris_state *state, GameInfo_t *stats,
//             PieceInfo_t *piece) {
//     switch (*state) {
//         case START:
//             userInput(START, false);
//             break;
//         // case SPAWN:
//         //     on_spawn_state(state, stats, piece);
//         //     break;
//         // case MOVING:
//         //     on_moving_state(sig, state, piece);
//         //     break;
//         // case SHIFTING:
//         //     on_shifting_state(state, stats, piece);
//         //     break;
//         // case ATTACHING:
//         //     on_collide_state(state, stats, piece);
//         //     break;
//         // case GAMEOVER:
//         //     print_banner(stats);
//         //     break;
//         default:
//             break;
//     }
// }

// // void signal_act(signal sig, GameInfo_t* game_info,
// //                 struct timeval* last_update) {
// //     switch (sig) {
// //         case START_BTN:
// //             userInput(Start, false);
// //             break;
// //         case PAUSE_BTN:
// //             userInput(Pause, false);
// //             break;
// //         case ESCAPE_BTN:
// //             userInput(Terminate, false);
// //             break;
// //         case MOVE_DOWN:
// //             userInput(Down, false);
// //             break;
// //         case MOVE_RIGHT:
// //             userInput(Right, false);
// //             break;
// //         case MOVE_LEFT:
// //             userInput(Left, false);
// //             break;
// //         case ACTION_BTN:
// //             userInput(Action, false);
// //             break;
// //         case NOSIG:
// //             struct timeval current_time;
// //             gettimeofday(&current_time, NULL);

// //             long elapsed_ms =
// //                 (current_time.tv_sec - last_update->tv_sec) * 1000;
// //             elapsed_ms += (current_time.tv_usec - last_update->tv_usec) /
// //             1000; float speed = (float)game_info->speed / 100; float
// //             update_rate_ms = 1000.0 / speed; if (elapsed_ms >=
// //             update_rate_ms) {
// //                 userInput(Down, false);
// //                 *last_update = current_time;
// //             }
// //             break;
// //         default:
// //             break;
// //     }
// // };