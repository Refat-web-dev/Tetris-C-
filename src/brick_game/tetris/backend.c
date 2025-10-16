#include "backend.h"

int **field_init() {
    int **field = calloc(FIELD_Y, sizeof(int *));
    for (int i = 0; i < FIELD_Y; i++) {
        field[i] = calloc(FIELD_X, sizeof(int));
    }
    return field;
}

int **piece_init() {
    int **piece = calloc(4, sizeof(int *));

    for (int i = 0; i < 4; i++) {
        piece[i] = calloc(4, sizeof(int));
    }

    return piece;
}

void copyPiece(int **dest, int **src) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

void clearPos(PieceInfo_t *piece_info, GameInfo_t *game_info) {
    for (int i = 0; i < 4; i++) {
        for (int k = 0; k < 4; k++) {
            if (piece_info->piece[i][k]) {
                game_info->field[piece_info->y + i][piece_info->x + k] = 0;
            }
        }
    }
}

void setPos(PieceInfo_t *piece_info, GameInfo_t *game_info) {
    for (int i = 0; i < 4; i++) {
        for (int k = 0; k < 4; k++) {
            if (piece_info->piece[i][k]) {
                game_info->field[piece_info->y + i][piece_info->x + k] =
                    piece_info->color;
            }
        }
    }
}

void rotatePiece(PieceInfo_t *piece_info, GameInfo_t *game_info) {
    int **rotated = piece_init();

    for (int i = 0; i < 4; i++) {
        for (int k = 0; k < 4; k++) {
            rotated[i][k] = piece_info->piece[3 - k][i];
        }
    }
    if (canMove(piece_info->y, piece_info->x, rotated, game_info)) {
        copyPiece(piece_info->piece, rotated);
    }
}

int canMove(int y, int x, int **piece, GameInfo_t *game_info) {
    for (int i = 0; i < 4; i++) {
        for (int k = 0; k < 4; k++) {
            if (piece[i][k] &&
                (y + i < 0 || y + i >= FIELD_Y || x + k < 0 ||
                 x + k >= FIELD_X || game_info->field[y + i][x + k])) {
                return 0;
            }
        }
    }

    return 1;
}

int getHighScore(char *src) {
    int highScore = 0;
    FILE *f = fopen(src, "r");

    if (f == NULL) {
        printf("Error opening high score file.\n");
        return 0;
    }

    fscanf(f, "%d", &highScore);

    fclose(f);
    return highScore;
}

void setHighScore(int score, char *src) {
    FILE *f = fopen(src, "w");

    fprintf(f, "%d", score);

    fclose(f);
}

void removeLine(int line, GameInfo_t *game_info) {
    for (int k = 0; k < FIELD_X; k++) {
        game_info->field[line][k] = 0;
    }
}

void dropLinesAbove(int line, GameInfo_t *game_info) {
    for (int i = line; i > 0; i--) {
        for (int k = 0; k < FIELD_X; k++) {
            game_info->field[i][k] = game_info->field[i - 1][k];
        }
    }

    for (int k = 0; k < FIELD_X; k++) {
        game_info->field[0][k] = 0;
    }
}

void scoreUpdate(int fullLines, GameInfo_t *game_info) {
    switch (fullLines) {
        case 1:
            game_info->score += 100;
            break;
        case 2:
            game_info->score += 300;
            break;
        case 3:
            game_info->score += 700;
            break;
        case 4:
            game_info->score += 1500;
            break;
        default:
            break;
    }
}

void highScoreUpdate(GameInfo_t *game_info) {
    if (game_info->score > game_info->high_score) {
        setHighScore(game_info->score, "high_score/HS");
        game_info->high_score = getHighScore("high_score/HS");
    }
}

void lvlUpdate(GameInfo_t *game_info) {
    if (game_info->score >= 600) {
        game_info->level = game_info->score / 600;
        game_info->speed = 100000 - (game_info->level) * 10000;
    }
}

void lvlTen(PieceInfo_t *piece_info, GameInfo_t *game_info) {
    if (game_info->level > 10) {
        freeFieldAndPiece(piece_info, game_info);
        endwin();
        system("clear");
        printf("\nCongratulation, you won. Level: 10\n\n");
        exit(0);
    }
}

void checkAndRemoveFullLines(PieceInfo_t *piece_info, GameInfo_t *game_info) {
    int fullLines = 0;

    for (int i = 0; i < FIELD_Y; i++) {
        int isFullLine = 1;
        for (int k = 0; k < FIELD_X; k++) {
            if (game_info->field[i][k] == 0) {
                isFullLine = 0;
                break;
            }
        }
        if (isFullLine) {
            fullLines++;
            removeLine(i, game_info);
            dropLinesAbove(i, game_info);
        }
    }

    scoreUpdate(fullLines, game_info);

    highScoreUpdate(game_info);

    lvlUpdate(game_info);

    lvlTen(piece_info, game_info);
}

void moveDown(int *newY, int *newX, tetris_state *game_state,
              PieceInfo_t *piece_info, GameInfo_t *game_info) {
    if (canMove(*newY + 1, *newX, piece_info->piece, game_info)) {
        (*newY)++;
    } else {
        if (*newY <= 0) {
            *game_state = GAMEOVER;
        }

        setPos(piece_info, game_info);
        *newY = -1;
        *newX = (FIELD_X - 4) / 2;
        copyPiece(piece_info->piece, game_info->next);
        piece_info->color = piece_info->next_color;

        copyRandomPiece(game_info->next, pieces[getRandomNum()]);
        piece_info->next_color = getRandomNum() + 1;

        checkAndRemoveFullLines(piece_info, game_info);
    }
}

void gameInit(PieceInfo_t *piece_info, GameInfo_t *game_info) {
    int **field = field_init();
    int **next = piece_init();

    copyRandomPiece(next, pieces[getRandomNum()]);

    game_info->field = field,
    game_info->high_score = getHighScore("high_score/HS"),
    game_info->level = 1, game_info->next = next, game_info->pause = 0,
    game_info->score = 0, game_info->speed = 100000 - 1 * 10000;

    int **piece = piece_init();
    copyPiece(piece, game_info->next);

    copyRandomPiece(game_info->next, pieces[getRandomNum()]);

    piece_info->x = (FIELD_X - 4) / 2, piece_info->y = -1,
    piece_info->color = getRandomNum() + 1,
    piece_info->next_color = getRandomNum() + 1, piece_info->piece = piece;
}

void freeFieldAndPiece(PieceInfo_t *piece_info, GameInfo_t *game_info) {
    for (int i = 0; i < 4; i++) {
        free(piece_info->piece[i]);
        free(game_info->next[i]);
    }
    free(game_info->next);
    free(piece_info->piece);

    piece_info->color = 0;
    piece_info->next_color = 0;
    piece_info->x = 0;
    piece_info->y = 0;

    for (int i = 0; i < 10; i++) {
        free(game_info->field[i]);
    }
    free(game_info->field);

    game_info->high_score = 0;
    game_info->level = 0;
    game_info->score = 0;
    game_info->speed = 0;
    game_info->pause = 0;
}
