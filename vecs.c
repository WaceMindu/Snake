#include <stdbool.h>
#include <stdio.h>
#include "vecs.h"

pos position(int x, int y) {
    pos p;
    p.x = x;
    p.y = y;
    return p;
}

vector2 asVec(int x, int y) {
    vector2 v;
    v.x = x;
    v.y = y;
    return v;
}

pos invertPos(pos p) {
    p.x = -1 * p.x;
    p.y = -1 * p.y;
    return p;
}
vector2 invertVec(pos v) {
    v.x = -1 * v.x;
    v.y = -1 * v.y;
    return v;
}

pos addVec(pos p, vector2 v) {
    p.x += v.x;
    p.y += v.y;
    return p;
}

bool cmpVec(vector2 v1, vector2 v2) {
    return (v1.x == v2.x && v1.y == v2.y);
}

bool cmpPos(pos p1, pos p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

void printVec(vector2 v) {
    printf("(%d, %d)\n", v.x, v.y);
}
