#include "port/types.h"
extern "C" { char* fn_802AD9D8(void* a, int b); F32* fn_802AE24C(void* a); }
struct V { F32 x, y, z; };
struct Ob { char pad[0xd8]; GP(char) pd8; };
extern "C" void fn_802AF580(void* a, int b, V* out) {
    Ob* o = (Ob*)fn_802AD9D8(a, b);   // the caller's own arguments pass through (protoscan PASS, 2026-10-07)
    if (o) {
        F32* m = fn_802AE24C(o);
        V* v = (V*)(o->pd8 + 0xa0);
        V r;
        r.x = v->x * m[0] + v->y * m[4] + v->z * m[8] + m[12];
        r.y = v->x * m[1] + v->y * m[5] + v->z * m[9] + m[13];
        r.z = v->x * m[2] + v->y * m[6] + v->z * m[10] + m[14];
        *out = r;
    }
}
