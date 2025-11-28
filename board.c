#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "board.h"
#include "vecs.h"

board *newBoard(int height, int width) {
    int arraySize = sizeof(object) * height * width;
    board *b = (board *) malloc(sizeof(board));

    if (b == NULL) {
        printf("Error: Failed to allocate memory for board");
        return NULL;
    }

    b->h = height;
    b->w = width;

    object *array = (object *) malloc(arraySize);

    b->arr = array;

    return b;
}

void printBoard(board *b, char rep(object o)) {
    int l = b->h * b->w;

    for (int i = 0; i < l; i++) {
        char cell = rep(b->arr[i]);
        if (i % b->w == 0 && i != 0) printf("\n");
        printf("%c ", cell);
    }
    printf("\n\n");
}

void freeBoard(board *b) {
    free(b->arr);
    free(b);
}

object getCellXY(board *b, int x, int y) {
    if (x >= b->w) return -1;
    if (y >= b->h) return -1;

    int ix = (x % b->w) + (y * b->w);

    return b->arr[ix];
}

object getCell(board *b, pos ps) {
    return getCellXY(b, ps.x, ps.y);
}

void setCellXY(board *b, int x, int y, object o) {
    if (x >= b->w) return;
    if (y >= b->h) return;

    int ix = (x % b->w) + (y * b->w);
    b->arr[ix] = o;
}

void setCell(board *b, pos ps, object o) {
    setCellXY(b, ps.x, ps.y, o);
}

pos getCenter(board *b) {
    pos ps;

    ps.x = (b->w / 2);
    ps.y = (b->h / 2);

    return ps;
}

int getHeight(board *b) { return b->h; }
int getwidth(board *b) { return b->w; }
int getSize(board *b) {return (b->w * b->h); }


#ifdef TEST

static void assert(int line, bool b) {
  if (b) return;
  fprintf(stderr, "ERROR: The test on line %d in test.c fails.\n", line);
  exit(1);
}

void testBoard() {
    board *b = newBoard(10, 10);
    printBoard(b);
    pos c = getCenter(b);
    pos cr = { 5, 5 };

    assert(__LINE__, c.x == cr.x);
    assert(__LINE__, c.y == cr.y);

    setCell(b, c, PLAYER);
    assert(__LINE__, getCellXY(b, 5, 5) == PLAYER);
    assert(__LINE__, getCell(b, c) == PLAYER);

    setCell(b, (pos) {3,6}, WALL);
    object cell = getCellXY(b, 3, 6);
    assert(__LINE__, cell == WALL);
    assert(__LINE__, getCell(b, (pos) {3,6}) == WALL);

    freeBoard(b);
}

int main() {
    testBoard();
    testPlayer();
}

#endif
