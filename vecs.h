#include <stdbool.h>

struct vector2 {
    int x, y;
};
typedef struct vector2 vector2;
typedef vector2 pos;

pos position(int x, int y);
vector2 asVec(int x, int y);
pos invertPos(pos p);
vector2 invertVec(pos v);
pos addVec(pos p, vector2 v);
bool cmpVec(vector2 v1, vector2 v2);
bool cmpPos(pos p1, pos p2);
void printVec(vector2 v);

