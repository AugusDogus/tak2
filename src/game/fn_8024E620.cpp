#include "port/types.h"
struct V { F32 x, y, z; };
extern "C" int fn_8024E620(int u, V* a, V* b) {
    V s;
    s.z = a->z + b->z; s.x = a->x + b->x; s.y = a->y + b->y;
    int best = 0;
    float m = s.x;
    if (s.y < m) { m = s.y; best = 1; }
    if (s.z < m) { m = s.z; best = 2; }
    V d;
    d.x = b->x - a->x; d.z = b->z - a->z; d.y = b->y - a->y;
    if (d.x < m) { m = d.x; best = 3; }
    if (d.y < m) { m = d.y; best = 4; }
    if (d.z < m) best = 5;
    return best;
}
