#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct M4 { F32 m[16]; };
struct Obj;
struct Par { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS4(i) virtual M4 Mtx(); virtual M4 Mtx2(); };
struct Obj { GP(Par) parent; char pad[0x194]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS4(i) virtual M4 Mtx(); };
extern "C" {
F32* fn_8000FBA0(F32* d, const F32* s);   // 4x4 copy   // out pointer like its definition (was declared returning by value; host ABI, 2026-10-07)
extern const F32 lbl_803853D8[];
extern const F32 lbl_803853DC[];
}
extern "C" M4 fn_802D46E4(Obj* o)
{
    if (!o->parent)
        return o->Mtx();
    M4 a = o->Mtx();
    M4 b = o->parent->Mtx2();
    M4 c;
    for (int i = 0; i < 3; i++) {
        c.m[i * 4 + 0] = a.m[i * 4] * b.m[0] + a.m[i * 4 + 1] * b.m[4] + a.m[i * 4 + 2] * b.m[8];
        c.m[i * 4 + 1] = a.m[i * 4] * b.m[1] + a.m[i * 4 + 1] * b.m[5] + a.m[i * 4 + 2] * b.m[9];
        c.m[i * 4 + 2] = a.m[i * 4] * b.m[2] + a.m[i * 4 + 1] * b.m[6] + a.m[i * 4 + 2] * b.m[10];
        c.m[i * 4 + 3] = lbl_803853D8[0];
    }
    c.m[12] = a.m[12] * b.m[0] + a.m[13] * b.m[4] + a.m[14] * b.m[8] + b.m[12];
    c.m[13] = a.m[12] * b.m[1] + a.m[13] * b.m[5] + a.m[14] * b.m[9] + b.m[13];
    c.m[14] = a.m[12] * b.m[2] + a.m[13] * b.m[6] + a.m[14] * b.m[10] + b.m[14];
    c.m[15] = lbl_803853DC[0];
    M4 t;
    fn_8000FBA0(t.m, c.m);
    return t;
}
