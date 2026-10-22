#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=2 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=3 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=4 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_RET=fn_802AB650=7 PPC_POKE=0x803D5298=3,0x803D529C=1
// ppcdiff-run: PPC_RET=fn_802AB650=1 PPC_POKE=0x803D5298=0
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern float lbl_803471F4[], lbl_803471F8[], lbl_803471FC[], lbl_80347200[], lbl_80347204[], lbl_80347208[];
int fn_802AB650(void*, void*);
}
struct TimeCtl {
    char pad[0x28];
    F32 dt;          // +0x28
    char pad2[0x10];
    S32 mode;          // +0x3c: 0 off, 1 slowed, 2 sped up, 3 normal
    S32 power;         // +0x40
};
extern "C" TimeCtl lbl_803D525C;

// Undo the current time scaling.
static inline void Restore(TimeCtl* t) {
    switch (t->mode) {
    case 0:
        t->dt = lbl_803471F4[0];
        break;
    case 1:
        for (int k = 0; k < t->power; k++) t->dt += t->dt;
        break;
    case 2:
        if (t->power > 0) {
            float dt = t->dt;
            for (int k = 0; k < t->power; k++) dt *= lbl_803471F8[0];
            t->dt = dt;
        }
        break;
    }
}

static inline void Slow(TimeCtl* t, int n) {
    Restore(t);
    t->mode = 1;
    t->power = n;
    float dt = t->dt;
    for (int k = 0; k < n; k++) dt *= lbl_803471F8[0];
    t->dt = dt;
}

static inline void SetScale(float s) {
    char* g = lbl_80404F64;
    F(float, g, 0x3fc) = s;
    F(float, g, 0x404) = s;
}

// Script (level): slow motion. Levels 1..4 halve the time step 4..1 times (scale 1/16..1/2);
// anything else restores normal speed.
extern "C" void fn_80025A4C(char* a, void* b) {
    int n = fn_802AB650(a, b);
    TimeCtl* t = &lbl_803D525C;
    if (t->mode == 0) return;
    switch (n) {
    case 1: Slow(t, 4); SetScale(lbl_803471FC[0]); break;
    case 2: Slow(t, 3); SetScale(lbl_80347200[0]); break;
    case 3: Slow(t, 2); SetScale(lbl_80347204[0]); break;
    case 4: Slow(t, 1); SetScale(lbl_803471F8[0]); break;
    default:
        Restore(t);
        t->mode = 3;
        SetScale(lbl_80347208[0]);
        break;
    }
}
