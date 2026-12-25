#include "port/types.h"
extern "C" U32 lbl_8040518C;
struct Combo { char pad[0x14]; S32 kind; };
struct Vec3 { F32 v[3]; };
struct Trail {
    S32 a, b;
    Vec3 pos;
    char p14[0x10];
    GP(char) zones;
    char p28[0x20];
    S32 on;
    char p4c[0x10];
    GP(Combo) combo;
    char p60[0x104];
    GP(char) segs;
    Vec3 last;
};
struct Result { U32 flags; S32 r[4]; };
extern "C" void* memset(void*, int, U32);
extern "C" int fn_801797C4(Trail*, int, int, Result*);
extern "C" void fn_80178BB0(Trail*, Result*, float, char*, char*, int);
extern "C" void fn_80178F1C(Trail* p, Result* out, char* pad, float dt) {
    memset(out, 0, sizeof(Result));
    if (p->on) {
        if (p->a == 2 || (p->combo && p->combo->kind != 5) || p->segs) fn_801797C4(p, 1, 0, out);
        fn_80178BB0(p, out, dt, pad, p->zones, 6);
    }
    for (int i = 0; i < 3; i++) {
        if (!(__builtin_fabsf(p->pos.v[i] - p->last.v[i]) < 170.0f)) {
            p->last.v[i] = p->pos.v[i];
            out->flags |= lbl_8040518C;
        }
    }
}
