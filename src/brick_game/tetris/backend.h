#ifndef BACKEND_H
#define BACKEND_H

#include "tetris.h"

int **field_init();
int **piece_init();
void copyPiece(int **dest, int **src);
void clearPos(PieceInfo_t *piece_info, GameInfo_t *game_info);
void setPos(PieceInfo_t *piece_info, GameInfo_t *game_info);
void rotatePiece(PieceInfo_t *piece_info, GameInfo_t *game_info);
int canMove(int y, int x, int **piece, GameInfo_t *game_info);
int getHighScore(char *src);
void setHighScore(int score, char *src);
void removeLine(int line, GameInfo_t *game_info);
void dropLinesAbove(int line, GameInfo_t *game_info);
void scoreUpdate(int fullLines, GameInfo_t *game_info);
void highScoreUpdate(GameInfo_t *game_info);
void lvlUpdate(GameInfo_t *game_info);
void lvlTen(PieceInfo_t *piece_info, GameInfo_t *game_info);
void checkAndRemoveFullLines(PieceInfo_t *piece_info, GameInfo_t *game_info);
void moveDown(int *newY, int *newX, tetris_state *game_state,
              PieceInfo_t *piece_info, GameInfo_t *game_info);
void gameInit(PieceInfo_t *piece_info, GameInfo_t *game_info);
void freeFieldAndPiece(PieceInfo_t *piece_info, GameInfo_t *game_info);

#endif