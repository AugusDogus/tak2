#include "port/types.h"
struct Color {
    U8 r, g, b, a;
};
struct S {
    S32 tex;
    F32 f4, size;
    Color col;
    S32 i10, i14;
    F32 f18, f1c, f20, f24, f28;
};
struct V3 { F32 x, y, z; };
struct V2 {
    F32 x, y;
    void Set(float a, float b) { x = a; y = b; }
};
struct O {
    S32 tex;
    V2 half;
    F32 fc;
    S32 i10, i14;
    F32 f18, f1c, alpha, f24, f28, f2c, f30;
    S32 prim;
    V3 pos[4];
    V2 uv[4];
    Color col[4];
};
extern "C" int fn_8029F2E4(int, int, int, int, V3*, V2*, Color*, int);
extern "C" void fn_802F1B8C(O* o, S* s, float scale) {
    o->tex = s->tex;
    o->col[0].r = s->col.r;
    o->col[0].g = s->col.g;
    o->col[0].b = s->col.b;
    o->col[0].a = s->col.a;
    o->col[1] = o->col[0];
    o->col[2] = o->col[0];
    o->col[3] = o->col[0];
    o->half.Set(s->size * 0.5f, s->size * 0.5f * scale);
    o->fc = s->f4;
    o->i10 = s->i10;
    o->f18 = s->f18;
    o->f1c = s->f1c;
    o->i14 = o->f18 != o->f1c;
    o->f24 = s->f20;
    o->f28 = s->f24;
    o->alpha = (float)s->col.a * 0.003921569f;
    o->f2c = 0.0f;
    o->f30 = s->f28;
    o->prim = fn_8029F2E4(o->tex, 0x44, 0x8000, 0x123, o->pos, o->uv, o->col, -1);
}
