#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "model.h"

enum object {
    PLAYER,
    WALL,
    CELL,
    FRUIT,
    ERROR
};

enum direction {
    N, E, S, W, None
};

struct pos {
    int x, y;
};

struct board {
    int h, w;
    int *arr;
};

struct player {
    pos head;
    pos back;
    int length;
    direction direction;
};

char repCell(object x) {
    switch (x) {
        case PLAYER: return 's';
        case WALL: return '#';
        case CELL: return '.';
        case FRUIT: return 'O';
        case ERROR: return 'E';
    }
}

board *newBoard(int height, int width) {
    int arraySize = sizeof(int) * height * width;
    board *b = (board *) malloc(sizeof(board));

    if (b == NULL) {
        printf("Error: Failed to allocate memory for board");
        return NULL;
    }

    b->h = height;
    b->w = width;

    int *array = (int *) malloc(arraySize);

    b->arr = array;
    for (int i = 0; i < height * width; i++) array[i] = CELL;
    for (int i = 0; i < width; i++) {
        setCell(b, (pos) {i, height-1}, WALL);
        setCell(b, (pos) {i, 0}, WALL);
    }

    for (int i = 0; i < height; i++) {
        setCell(b, (pos) {0, i}, WALL);
        setCell(b, (pos) {width-1, i}, WALL);
    }

    return b;
}

void printBoard(board *b) {
    int l = b->h * b->w;

    for (int i = 0; i < l; i++) {
        char cell = repCell(b->arr[i]);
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
    if (x >= b->w) return ERROR;
    if (y >= b->h) return ERROR;

    int ix = (x % b->w) + (y * b->w);
    if (ix > (b->w * b->h)) return ERROR;
    else return b->arr[ix];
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

player *newPlayer(board *b) {
    player *p = (player *) malloc(sizeof(player));
    pos center = getCenter(b);

    p->head = center;
    p->back = center;
    p->length = 0;
    p->direction = None;

    setCell(b, center, PLAYER);

    return p;
}

void freePlayer(player *p) {
    free(p);
}

pos getHead(player *p) {
    return p->head;
}

int getLength(player *p) {
    return p->length;
}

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

void testPlayer() {
    board *b = newBoard(21, 21);
    player *p = newPlayer(b);
    printBoard(b);
}
int main() {
    testBoard();
    testPlayer();
}

#endif
