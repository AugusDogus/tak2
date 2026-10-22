#include "port/types.h"
struct V { F32 x, y; char pad[8]; F32 s; };
struct Q { F32 a, b, c, d; };
extern "C" void fn_802C5320(Q* o, V* v, int i, int j) {
    float s = v->s;
    float a = (float)i * s + v->x;
    float b = (float)j * s + v->y;
    o->a = a;
    o->b = b;
    o->d = b + s;
    o->c = a + s;
}
