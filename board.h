typedef int object;

struct board {
    int h, w;
    int *arr;
};
typedef struct board board;

char repCell(object x);

board *newBoard(int h, int w);
void printBoard(board *b, char rep(object o));

object getCellXY(board *b, int x, int y);
object getCell(board *b, pos x);
pos getCenter(board *b);

void setCellXY(board *b, int x, int y, object o);
void setCell(board *b, pos ps, object o);

void freeBoard(board *b);

int getHeight(board *b);
int getWidth(board *b);
int getSize(board *b);

pos invert(pos p);