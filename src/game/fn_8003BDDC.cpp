#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029989C=0,fn_8003B160=1 PPC_POKE=0x803D5298=1,a1+0x50=0xffffffff,a1+0x80=0,a1+0x4c=0x4804
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8029989C=0,fn_8003B160=1 PPC_POKE=0x803D5298=1,a1+0x50=0xffffffff,a1+0x80=0,a1+0x4c=0x4904
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct PadState { char pad[0x30]; S32 connected; S32 pressed; };
struct Pads {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual PadState* Get(int);     // vtable +0x58
};
// Frame clock: SetMode undoes the scaling of the old mode, then enters the new one (the entry code of modes 1 and 2 is unused here).
struct Fade {
    char pad[0x28]; F32 level; char pad2c[0x3c - 0x2c]; S32 mode; S32 steps;
    void SetMode(int m, int n = 0)
    {
        switch (mode) {
        case 0: level = 0.017f; break;
        case 1: for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        case 2: for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        }
        switch (m) {
        case 3: mode = 3; break;
        case 0: mode = 0; level = 0.0f; break;
        case 1: mode = 1; steps = n; for (int i = 0; i < steps; i++) level = level * 0.5f; break;
        case 2: mode = 2; steps = n; for (int i = 0; i < steps; i++) level = level * 2.0f; break;
        }
    }
};
struct Hud { char pad[0x13c]; F32 musicVol; };
struct Game { char pad[0x3fc]; F32 fadeA; F32 pad400; F32 fadeB; char pad408[0x388c - 0x408]; GP(void) hud; };
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
extern S32 lbl_803D5298[];              // skip-allowed flag
extern GP(Pads) lbl_804055C4;
extern GP(Game) lbl_80404F64;              // game globals
extern GP(Hud) lbl_80404EDC;              // HUD
extern GP(char) lbl_8040572C;              // spawn point table (0xe0-byte entries)
extern GP(char) lbl_80405788;
extern Fade lbl_803D525C;
extern F32 lbl_803D5278[];            // frame time
void fn_801CA6EC(void*, int, void*, void*, void*);   // broadcast message
int fn_8003B160(char*);                 // finish starting
int fn_8003B564(char*, int);            // end
int fn_8029989C(int);
void fn_80260484(void*);
int fn_80261180(void*, char*, void (*)(char*, int), int, char*, int, float, float);
void fn_8003C24C(char*, int);
unsigned fn_801BC6C4(void);             // milliseconds
void fn_80299610(int, int, int);
void fn_8003B8E8(char*);                // letterbox bars
void fn_802152F4(void*, int);
void fn_8003BAA0(char*);
void fn_8005F40C(void*);
void fn_8025BC0C(void*, float);
void fn_8006D900(void*, float, float, int, int);
void fn_8029BD18(int);
void fn_8026063C(void*, int);
int fn_80035CD0(char*, float);          // update a command
void fn_8003C25C(char*);
void fn_8023B864(void*, int, int);
}
static inline bool Updated(char* c) {
    bool r = true;
    if (!(F(unsigned, c, 0x130) & 0x400)) r = false;
    return r;
}

// Per-frame cutscene update: finish loading, allow skipping, play the music cue, set up the
// cutscene look once, advance the time, update all commands, and end at the end.
extern "C" void fn_8003BDDC(char* p) {
    if (F(unsigned, p, 0x4c) & 0x80000) {
        fn_801CA6EC(lbl_803D5340, 0x800a4, p + 0x20, 0, 0);
        F(unsigned, p, 0x4c) &= ~0x80000;
    }
    unsigned f = F(unsigned, p, 0x4c);
    if (!(f & 0x800)) return;
    if (!lbl_803D5298[0] && !(f & 0x10000)) return;
    if (f & 0x400) {
        if (!fn_8003B160(p)) return;
    }
    if (F(unsigned, p, 0x4c) & 0x10000) {
        PadState* s = lbl_804055C4->Get(0);
        int skip = 0;
        if (!s->connected) skip = s->pressed == 1;
        if (skip && fn_8003B564(p, 0) == 1) return;
    }
    if ((F(unsigned, p, 0x4c) & 4) && fn_8029989C(0)) return;
    if (F(unsigned, p, 0x4c) & 0x4000) {
        F(unsigned, p, 0x4c) &= ~0x4000;
        if (F(char, p, 0x80)) {
            fn_80260484(lbl_80405788 + 0xcc);
            if (fn_80261180(lbl_80405788 + 0xcc, p + 0x80, fn_8003C24C, 0, p, 0, 0.0f, 0.0f)) {
                F(unsigned, p, 0x4c) |= 0x8000;
                F(unsigned, p, 0xa0) = fn_801BC6C4() + 3000;
            }
        }
    }
    if (F(unsigned, p, 0x4c) & 0x8000) {
        if (fn_801BC6C4() > F(unsigned, p, 0xa0)) fn_8003C24C(p, 0);
        return;
    }
    if (F(unsigned, p, 0x4c) & 1) {
        fn_80299610(0, 1, 0);
        F(unsigned, p, 0x4c) &= ~1;
    }
    if (!(F(unsigned, p, 0x4c) & 0x10000)) {
        if (!(F(unsigned, p, 0x4c) & 0x100)) fn_8003B8E8(p);
        fn_802152F4(lbl_8040572C + F(int, p, 0x64) * 0xe0, 0);
        fn_8003BAA0(p);
        fn_8005F40C(lbl_80404F64->hud);
        lbl_803D525C.SetMode(3);
        lbl_80404F64->fadeB = 1.0f;
        lbl_80404F64->fadeA = 1.0f;
        fn_8025BC0C(lbl_80405788, lbl_80404EDC->musicVol);
        if (F(char, p, 0x80)) fn_8006D900(lbl_80404F64, 0.2f, 0.3f, 1, 1);
        if (F(unsigned, p, 0x4c) & 0x4000000) fn_8029BD18(2);
        F(unsigned, p, 0x4c) |= 0x10000;
    }
    if (F(int, p, 0xa4) > 0 && --F(int, p, 0xa4) == 0) fn_8026063C(lbl_80405788, 0);
    float t = F(float, p, 0x1c) + lbl_803D5278[0];
    F(float, p, 0x1c) = t;
    if (!(t <= F(float, p, 0x18))) F(float, p, 0x1c) = F(float, p, 0x18);
    char* c;
    for (c = F(char*, p, 0x5c); c; c = F(char*, c, 0x4)) F(unsigned, c, 0x130) &= ~0x400;
    for (c = F(char*, p, 0x5c); c; c = F(char*, c, 0x4))
        if (!Updated(c)) fn_80035CD0(c, F(float, p, 0x1c));
    if (F(float, p, 0x1c) < F(float, p, 0x18)) return;
    if (F(unsigned, p, 0x4c) & 2) {
        fn_8003C25C(p);
        F(unsigned, p, 0x4c) &= ~6;
        for (c = F(char*, p, 0x5c); c; c = F(char*, c, 0x4))
            if (F(int, c, 0x18) == 2 && F(void*, c, 0x28)) fn_8023B864(F(void*, c, 0x28), -1, 0);
    }
    if (!fn_8029989C(0)) fn_8003B564(p, 1);
}
