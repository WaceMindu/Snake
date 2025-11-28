#include <stdbool.h>

struct pos {
    int x, y;
};
typedef struct pos pos;

typedef pos vector2;

pos position(int x, int y);
vector2 asVec(int x, int y);
pos invertPos(pos p);
pos addVec(pos p, vector2 v);
bool cmpVec(vector2 v1, vector2 v2);