#include "player.h"
#include "board.h"
#include "vecs.h"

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

struct player {
    pos head;
    vector2* snake;
    direction dir;
    int length;
};

const vector2 END = (vector2) {0 , 0};

player *newPlayer(board *b) {
    player *p = (player *) malloc(sizeof(player));
    pos center = getCenter(b);

    p->head = center;
    p->length = 0;

    int sz = getSize(b);
    vector2 *snake = (vector2 *) malloc(sizeof(vector2) * sz);
    for (int i = 0; i < sz; i++) snake[i] = END;
    
    setCell(b, center, PLAYER);

    return p;
}

void freePlayer(player *p) {
    free(p->snake);
    free(p);
}

pos getHead(player *p) {
    return p->head;
}

pos getTail(player *p) {
    pos head = p->head;
    pos tail = p->head;
    vector2 vs[] = p->snake;
    
    int i = 0;
    vector2 v = vs[0];
    while (!cmpVec(v, END)) {
        v = vs[i];
        addVec(tail, v);
        i++;
    }

    return tail;
}

int getLength(player *p) {
    return p->length;
}

void initialiseBoard(board *b) {
    for (int i = 0; i < b->h * b->w; i++) b->arr[i] = CELL;
    
    for (int i = 0; i < b->w; i++) {
        setCell(b, position(i, b->h-1), WALL);
        setCell(b, position(i, 0), WALL);
    }

    for (int i = 0; i < b->h; i++) {
        setCell(b, position(0, i), WALL);
        setCell(b, position(b->w-1, i), WALL);
    }
}

void setDirection(player *p, direction d) {
    p->dir = d;
}

vector2 dirToVec(direction d) {
    switch (d) {
        case N: return asVec(0, -1);
        case S: return asVec(0, 1);
        case E: return asVec(1, 0);
        case W: return asVec(-1, 0);
    }
}

void movePlayer(board *b, player *p) {
    pos tail = getTail(p);
    pos head = getHead(p);
    
    vector2 delta = invert(dirToVec(p->dir));

    setCell(b, tail, CELL);
    pos newHead = addVec(head, delta);
    setCell(b, newHead, PLAYER);
}

void extendPlayer(player *p) {
    int l = p->length;
    vector2 delta = dirToVec(p->dir);

    p->snake[l] = delta;

    p->length++;
}


