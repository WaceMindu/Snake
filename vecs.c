#include <stdbool.h>

struct pos {
    int x, y;
};
typedef struct pos pos;

typedef pos vector2;

pos position(int x, int y) {
    return (pos) {x, y};
}

vector2 asVec(int x, int y) {
    return (vector2) {x,y};
}

pos invertPos(pos p) {
    return (pos) {-p.x, -p.y};
}

pos addVec(pos p, vector2 v) {
    p.x += v.x;
    p.y += v.y;
    return p;
}

bool cmpVec(vector2 v1, vector2 v2) {
    return (v1.x == v2.x && v1.y == v2.y);
}