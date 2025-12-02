#include <stdlib.h>
#include "player.h"
#include <stdio.h>

player *newPlayer(board *b, direction initial) {
    player *p = (player *) malloc(sizeof(player));
    pos center = getCenter(b);

    p->head = center;

    int sz = getSize(b);

    direction *snake = (direction *) malloc(sizeof(direction) * sz);

    for (int i = 0; i < sz; i++) snake[i] = None;
    p->snake = snake;

    p->length = 1;    
    snake[0] = initial;
    p->dir = initial;

    p->dead = false;

    setCell(b, center, PLAYER);

    return p;
}

void freePlayer(player *p) {
    free(p->snake);
    free(p);
}

static vector2 dirToVec(direction d) {
    switch (d) {
        case N: return asVec(0, 1);
        case S: return asVec(0, -1);
        case E: return asVec(1, 0);
        case W: return asVec(-1, 0);
        default: return asVec(0, 0);
    }
}

pos getHead(player *p) {
    return p->head;
}

pos getTail(player *p) {
    pos tail = p->head;
    direction *ds = p->snake;

    int i = 0;
    direction d = ds[0];
    vector2 v;

    while (d != None) {
        d = ds[i];
        v = invertVec(dirToVec(d));
        v.y *= -1;
        
        tail.x += v.x;
        tail.y += v.y;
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

static void updateTail(player *p) {
    direction new = p->dir;
    int i = 0;
    while (p->snake[i] != None) {
        direction old = p->snake[i];
        p->snake[i] = new;
        new = old;
        i++;
    }

}

static bool checkWin(board *b){
    bool win = true;

    for (int y = 0; y < getBoardHeight(b); y++) {
        for (int x = 0; x < getBoardWidth(b); x++) {
            if (getCellXY(b,x,y) == CELL) 
                win = false;
        }
    }

    return win;
}

static void eatFruit(board *b, player *p) {

    if (checkWin(b)) {
        p->win = true;
        return;
    }

    extendPlayer(p);
}

void placeFruit(board *b) {
    bool fruitPlaced = false;
    while (!fruitPlaced) {
        int cellX = rand() % getBoardWidth(b);
        int cellY = rand() % getBoardWidth(b);
        pos ps = position(cellX, cellY);

        if (getCell(b, ps) == CELL) {
            setCell(b, ps, FRUIT);
            fruitPlaced = true;
        }
    }
}

void movePlayer(board *b, player *p) {
    pos head = getHead(p);
    
    vector2 delta = dirToVec(p->dir);
    delta.y *= -1;

    pos newHead = addVec(head, delta);
    object cell = getCell(b, newHead);

    if (cell == WALL) {
        p->dead = true;
    }
    else {
        bool newFruitNeeded = false;
        if (cell == FRUIT) {
            eatFruit(b, p);
            newFruitNeeded = true;
        }

        updateTail(p);

        p->head = newHead;
        pos tail = getTail(p);

        if (!cmpPos(p->head, tail)) setCell(b, tail, CELL);
        
        if (getCell(b, p->head) == PLAYER) p->dead = true;

        setCell(b, p->head, PLAYER);
        
        if (newFruitNeeded && !p->win) placeFruit(b);

    }

}

void extendPlayer(player *p) {
    int l = p->length;

    switch (p->dir) {
        case N: p->snake[l] = S; break;
        case S: p->snake[l] = N; break;
        case W: p->snake[l] = E; break;
        case E: p->snake[l] = W; break;
        default: p->snake[l] = S; break;
    }
    
    p->length++;
}
