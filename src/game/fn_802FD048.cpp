#include "port/types.h"
struct V3 { F32 x, y, z; };
struct M3 {
    F32 m[9];
    M3& operator=(const M3& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Frame { V3 a, b; F32 c; char pad[8]; M3 rot; V3 pos; S32 f54; };
struct Tex;
struct Ring {
    GP(GP(Tex)) data;
    S32 count;
    GP(Tex)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(Tex)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Water {
    GP(Ring) texs;
    char pad4[0x1c - 0x4];
    Frame cur;     // +0x1c
    Frame prev;    // +0x74
    char padcc[0x138 - 0xcc];
    F32 level, target, rate;
    char pad144[0x154 - 0x144];
    F32 time, dt;
};
extern "C" {
void fn_802FF5FC(Water*, float);
void fn_802FF800(Water*, float);
void fn_8030033C(Water*);
void fn_80305BB0(Tex*, float, void*);
}
extern "C" void fn_802FD048(Water* o, float dt, void* a)
{
    unsigned n = o->texs->count;
    o->time += dt;
    o->dt = dt;
    if (o->level != o->target) {
        if (!(o->target >= o->level)) {
            o->level -= o->rate * dt;
            if (!(o->level >= o->target)) o->level = o->target;
        } else {
            o->level += o->rate * dt;
            if (!(o->level <= o->target)) o->level = o->target;
        }
    }
    o->prev.a = o->cur.a;
    o->prev.b = o->cur.b;
    o->prev.c = o->cur.c;
    o->prev.rot = o->cur.rot;
    o->prev.pos = o->cur.pos;
    V3& p = o->prev.pos;
    p.y += o->level;
    fn_802FF5FC(o, dt);
    fn_802FF800(o, dt);
    fn_8030033C(o);
    for (unsigned i = 0; i < n; i++)
        fn_80305BB0(o->texs->At(i), dt, a);
}
