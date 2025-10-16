#include "tetris.h"

#include "backend.h"
#include "frontend.h"

GameInfo_t game_info = {};
PieceInfo_t piece_info = {};

tetris_state game_state = START;

void game_loop() {
    gameInit(&piece_info, &game_info);

    nodelay(stdscr, TRUE);

    int ch;

    int last_fall_time = 0;

    while (1) {
        int newX = piece_info.x, newY = piece_info.y;
        int moved = 0;
        int downPressed = 0;

        clearPos(&piece_info, &game_info);

        ch = getch();

        if (startOrPauseState(ch, &game_state)) {
            if (game_state == START)
                printGame(&game_state, &piece_info, &game_info);
            usleep(10000);
            continue;
        }

        switch (ch) {
            case KEY_UP:
            case ' ':
                rotatePiece(&piece_info, &game_info);
                break;

            case KEY_DOWN:
                downPressed = 1;
                moveDown(&newY, &newX, &game_state, &piece_info, &game_info);
                break;

            case KEY_LEFT:
                newX--;
                moved = 1;
                break;

            case KEY_RIGHT:
                newX++;
                moved = 1;
                break;

            case 'P':
            case 'p':
                if (game_state == PAUSE) {
                    game_state = MOVING;
                } else {
                    game_state = PAUSE;
                }
                break;

            case 'S':
            case 's':
            case '\n':
            case '\r':
            case KEY_ENTER:
                if (game_state != MOVING) {
                    gameInit(&piece_info, &game_info);
                    newX = piece_info.x, newY = piece_info.y;

                    game_state = MOVING;
                }
                break;

            case 'R':
            case 'r':
                game_state = START;
                break;

            case 27:
            case 'Q':
            case 'q':
                game_state = EXIT_STATE;
                freeFieldAndPiece(&piece_info, &game_info);
                endwin();
                system("clear");
                printf("\nBye bye\n\n");
                exit(0);
                break;

            default:
                break;
        }

        if ((clock() - last_fall_time) > game_info.speed && !moved &&
            !downPressed) {
            moveDown(&newY, &newX, &game_state, &piece_info, &game_info);
            last_fall_time = clock();
        }

        if (canMove(newY, newX, piece_info.piece, &game_info)) {
            piece_info.y = newY;
            piece_info.x = newX;
        }

        setPos(&piece_info, &game_info);

        printGame(&game_state, &piece_info, &game_info);

        usleep(10000);
    }
}