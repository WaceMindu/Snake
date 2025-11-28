#include <stdbool.h>

struct vector2 {
    int x, y;
};
typedef struct vector2 vector2;
typedef vector2 pos;

// Turns an X, Y into a Pos(X, Y)
pos position(int x, int y);

// Turns an X, Y into a Vector(X, Y)
vector2 asVec(int x, int y);

// Converts from X, Y to (-X, -Y)
pos invertPos(pos p);
vector2 invertVec(pos v);

// Adds 2 Vectors Together
pos addVec(pos p, vector2 v);

// Compares whether 2 vecotrs/positions are equal
bool cmpVec(vector2 v1, vector2 v2);
bool cmpPos(pos p1, pos p2);

// Prints out a vector in the form (x, y)
void printVec(vector2 v);
