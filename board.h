#include "vecs.h"

typedef int object;

struct board {
    int h, w;
    int *arr;
};
typedef struct board board;

// Allocates and initialises a New "Board"
board *newBoard(int h, int w);

// Frees the memory allocated by a board
void freeBoard(board *b);

// Given a function rep(object), prints out a board state
void printBoard(board *b, char rep(object o));

// Gets a cell given a value x, y
object getCellXY(board *b, int x, int y);

// gets a value given a position
object getCell(board *b, pos x);

// gets the center of the board
pos getCenter(board *b);

// Sets a cell given an x, y value
void setCellXY(board *b, int x, int y, object o);
void setCell(board *b, pos ps, object o);

// returns the various variables
int getBoardHeight(board *b);
int getBoardWidth(board *b);
int getSize(board *b);
