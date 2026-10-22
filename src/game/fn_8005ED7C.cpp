#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" {
extern char* const lbl_80404F64;
void fn_802CDD90(void*, float, int);
void fn_8010F108(char*, int);
void fn_801AB17C(void*);
void fn_801BAC74(void*);
}
struct TimeCtl {
    char pad[0x28];
    F32 dt;          // +0x28
    char pad2[0x10];
    S32 mode;          // +0x3c
    S32 power;         // +0x40
};
extern "C" TimeCtl lbl_803D525C;
struct Pad {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Get(int);   // +0x58
};
extern "C" Pad* lbl_804055C4;

static inline void Restore(TimeCtl* t) {
    switch (t->mode) {
    case 0:
        t->dt = 0.017f;
        break;
    case 1:
        for (int k = 0; k < t->power; k++) t->dt += t->dt;
        break;
    case 2:
        for (int k = 0; k < t->power; k++) t->dt *= 0.5f;
        break;
    }
}
static inline void SetScale(float v) {
    char* g = lbl_80404F64;
    F(float, g, 0x3fc) = v;
    F(float, g, 0x404) = v;
}

// Close the level-select box: give the players back control, release the pads, free the entry
// list, and set game time back to normal (owns its literals).
extern "C" void fn_8005ED7C(char* s)
{
    fn_802CDD90(s + 0x6d6e8, 0.2f, 0);
    F(int, s, 0x6cf28) = 0;
    for (int i = 0; i < F(int, F(char*, lbl_80404F64, 0x3a0), 0x10); i++) {
        fn_8010F108(((Globals*)lbl_80404F64)->Get(i), 1);
        fn_801AB17C(lbl_804055C4->Get(i));
    }
    if (F(void*, s, 0x757c8)) {
        fn_801BAC74(F(void*, s, 0x757c8));
        F(void*, s, 0x757c8) = 0;
    }
    Restore(&lbl_803D525C);
    lbl_803D525C.mode = 3;
    SetScale(1.0f);
}
