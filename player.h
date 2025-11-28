#include "board.h"

enum direction;
typedef enum direction direction;

struct segment;
typedef struct segment segment;

struct player;
typedef struct player player;

player *newPlayer(board *b);

void freePlayer(player *p);

void setDirection(player *p, direction d); 
void movePlayer(board *b, player *p);

void extendPlayer(board *b, player *p);

pos getHead(player *p);

int getLength(player *p);