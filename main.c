#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include "player.h"
#include "displayfull.h"

#define HEIGHT 21
#define WIDTH 21
#define SCALE 40
#define PADDING 10

#define FRUIT_COL 0xff0000ff
#define WALL_COL 0x222222ff
#define CELL_COL 0x000000ff
#define OTHER_COL 0xffffffff
#define SNAKE_COL_A 0x00aa00ff
#define SNAKE_COL_B 0x00ff00ff

#define ANIM_FLASHES 5
#define ANIM_DELAY 100
#define WIN_COL 0xffff22ff
#define DEATH_COL 0x880000ff

#define INITIAL_LENGTH 5

#define Wkey 119
#define UP_ARROW 82
#define Dkey 100
#define RIGHT_ARROW 79
#define Skey 115
#define DOWN_ARROW 81
#define Akey 97
#define LEFT_ARROW 80
#define ESC 27

#define GAME_SPEED 10.0

const double SPF = (double) 1.0 / GAME_SPEED;

typedef struct state {
    board *b;
    player *p;
    double lastCall;
    double acc;
} state;

// Draws a given cell
void drawCell(display *d, object cell, pos pen) {
    int SNAKE_COL;
    int grid = (pen.x + pen.y) / SCALE;
    if (grid % 2 == 0) SNAKE_COL = SNAKE_COL_A;
    else SNAKE_COL = SNAKE_COL_B;

    switch (cell) {
        case CELL: colour(d, CELL_COL); break;
        case WALL: colour(d, WALL_COL); break;
        case PLAYER: colour(d, SNAKE_COL); break;
        case FRUIT: colour(d, FRUIT_COL); break;
        default: colour(d, OTHER_COL); break;
    }

    block(d, pen.x, pen.y, SCALE, SCALE);
}

// Draws the board onto the GUI
void drawBoard(display *d, board *b) {
    pos pen;
    
    for (int y = 0; y < getBoardHeight(b); y++) {
        
        pen.y = PADDING + SCALE * y;
        pen.x = PADDING;

        for (int x = 0; x < getBoardWidth(b); x++) {
            
            object cell = getCellXY(b, x, y);
            
            drawCell(d, cell, pen);
            pen.x += SCALE;
        }
    }

    show(d);
}

// Input Processor
void proccessInput(char c, player *p) {

    switch (c) {
        case Wkey:
        case UP_ARROW: 
            if (p->dir != S) setDirection(p, N); 
            break;
        case Dkey: 
        case RIGHT_ARROW: 
            if (p->dir != W) setDirection(p, E); 
            break;
        case Skey:
        case DOWN_ARROW: 
            if (p->dir != N) setDirection(p, S); 
            break;
        case Akey:
        case LEFT_ARROW: 
            if (p->dir != E) setDirection(p, W); 
            break;
        default: break;
    }
}

// Death Animation
void showDeath(display *d) {
    for (int i = 0; i < ANIM_FLASHES; i++) {
        
        if (i % 2 == 0) colour(d, DEATH_COL);
        else colour(d, 0);

        pause(d, ANIM_DELAY);
        
        block(d, 0, 0, 
            WIDTH * SCALE + 2 * PADDING, 
            HEIGHT * SCALE + 2 * PADDING
        );

        show(d);
    }
}

// Win Animation
void showWin(display *d) {
    for (int i = 0; i < ANIM_FLASHES; i++) {

        if (i % 2 == 0) colour(d, WIN_COL);
        else colour(d, 0);
        
        pause(d, ANIM_DELAY);
        
        block(d, 0, 0, WIDTH * SCALE + 2 * PADDING, HEIGHT * SCALE + 2 * PADDING);
        show(d);
    }
}


#ifdef CONSOLE
char repCell(object c) {
    switch (c) {
        case FRUIT: return 'A';
        case WALL: return '#';
        case CELL: return '.';
        case PLAYER: return 's';
        case ERROR: return 'E';
        default: return '-';
    }
}
#endif

void fixedUpdate(state *st) {
    player *p = st->p;
    board *b = st->b;

    movePlayer(b, p);
    if(p->length < INITIAL_LENGTH) extendPlayer(p);

    st->acc -= SPF;
}

bool update(const char pressedKey, void *data, display *d) {
    state *st = (state *) data;
    player *p = st->p;
    board *b = st->b;

    // Delta-Time Calc
    double currentTime = (double) clock() / CLOCKS_PER_SEC;
    double deltaTime = currentTime - st->lastCall;
    st->lastCall = currentTime;

    // Time Accumulator
    st->acc += deltaTime;

    // Process the input at a given time
    proccessInput(pressedKey, p);

    // Fixed Update every X seconds
    if (st->acc > SPF) {
        fixedUpdate(st);
    }
    
    drawBoard(d, b);

    #ifdef CONSOLE
    printBoard(b, repCell);
    #endif

    bool dead = p->dead;
    bool win = p->win;

    if (dead) showDeath(d);
    if (win) showWin(d);

    return (pressedKey == ESC || dead || win);
}

int main (int n, char *args[n]) {
    state *s = (state *) malloc(sizeof(state));

    board *b = newBoard(HEIGHT, WIDTH);
    initialiseBoard(b);

    player *p = newPlayer(b, N);
    
    s->b = b;
    s->p = p;

    // sets the seed to the current time
    srand(time(NULL)); 

    placeFruit(b);

    const int DISPLAY_WIDTH = (WIDTH * SCALE) + 2 * PADDING;
    const int DISPLAY_HEIGHT = (HEIGHT * SCALE) + 2 * PADDING;

    display *d = newDisplay("Snake v2", DISPLAY_WIDTH, DISPLAY_HEIGHT);
    
    run(d, s, update);

    free(s);
    freeBoard(b);
    freeDisplay(d);

    return 0;
}
