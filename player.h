#include "board.h"

enum object {
    PLAYER,
    WALL,
    CELL,
    FRUIT,
    ERROR = -1
};

enum direction {
    N, E, S, W, None
};
typedef enum direction direction;

typedef struct player {
    pos head;
    direction* snake;
    direction dir;
    int length;
    bool dead;
    bool win;
} player;

// allocates and initialises a new player onto a "board"
player *newPlayer(board *b, direction initial);

// frees the memory allocated by a player object
void freePlayer(player *p);

// sets the direction the player is heading in
void setDirection(player *p, direction d); 

// moves a player 1 cell in the direction it is currently facing
void movePlayer(board *b, player *p);

// extends the snake by 1
void extendPlayer(player *p);
void placeFruit(board *b);

// returns the position of the players head and tail
pos getHead(player *p);
pos getTail(player *p);

// returns a given players length
int getLength(player *p);

// initialises the board state in terms of snake 
// setting the surrounding area to walls and setting all other
// cells to empty CELLs
void initialiseBoard(board *b);

// randomly places a fruit on the board
void placeFruit(board *b);
