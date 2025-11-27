enum object;
typedef enum object object;

enum direction;
typedef enum direction direction;

struct board;
typedef struct board board;

struct player;
typedef struct player player;

struct pos;
typedef struct pos pos;

char repCell(object x);

board *newBoard(int h, int w);
player *newPlayer(board *b);

void printBoard(board *b);

object getCellXY(board *b, int x, int y);
object getCell(board *b, pos x);
pos getCenter(board *b);

void setCellXY(board *b, int x, int y, object o);
void setCell(board *b, pos ps, object o);

pos getHead(player *p);

int getLength(player *p);

void extendPlayer(board *b, player *p);

void freeBoard(board *b);
void freePlayer(player *p);