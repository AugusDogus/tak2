#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
char* fn_80055060(void*, const char*, const char*, int, int, int);
char* fn_80055084(void*, const char*, const char*, int, int, int, char*);
void* fn_801BA0CC(unsigned, int);
void fn_802CD864(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_8010F108(char*, int);
}
struct LevelInfo { S32 pad0; S32 world; char pad8[8]; S32 players; };
struct Game {
    char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3dc - 0x3a4]; GP(char) players[2]; U32 count;
    char pad3e8[0x3fc - 0x3e8]; F32 fadeA; F32 pad400; F32 fadeB;
    char* Get(unsigned i) { return i < count ? players[i] : 0; }
};
extern "C" GP(Game) lbl_80404F64;
// Frame clock: SetMode undoes the scaling of the old mode, then enters the new one.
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
extern "C" Fade lbl_803D525C;
struct Rumble { char d[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void Stop(int); };
struct Pad {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Rumble* Get(int);   // +0x58
};
extern "C" Pad* lbl_804055C4;
struct Hud {
    char pad0[0x6cf24]; S32 f6cf24; S32 frozen; char pad1[0x6d6e8 - 0x6cf2c]; char box[0x757c8 - 0x6d6e8];
    GP(GP(char)) list; S32 count; S32 current; GP(char) self;
};
extern "C" void fn_8005E49C(Hud*, char*);

// Open the level-select box: collect the unlocked entries other than the current one (current
// one's index remembered), show the box, freeze time, stop rumble for every player (owns its
// literals).
extern "C" void fn_8005EA18(Hud* s, char* obj)
{
    s->self = 0;
    if (obj)
        s->self = fn_80055060(lbl_80404EDC + 0x15c, "warp", F(char*, F(char*, obj, 0x80), 0x94) + 0x20,
                              lbl_80404F64->info->world, 0, 7);
    s->count = 0;
    char* e;
    for (e = fn_80055060(lbl_80404EDC + 0x15c, "warp", "", 0, 0, 1); e; e = fn_80055084(lbl_80404EDC + 0x15c, "warp", "", 0, 0, 1, e)) {
        if (e != s->self && (F(int, e, 0x3c) & 2)) s->count++;
    }
    if (s->count) {
        s->list = (GP(char)*)fn_801BA0CC(s->count * 4, 8);
        if (!s->list) return;
        s->count = 0;
        s->current = 0;
        for (e = fn_80055060(lbl_80404EDC + 0x15c, "warp", "", 0, 0, 1); e; e = fn_80055084(lbl_80404EDC + 0x15c, "warp", "", 0, 0, 1, e)) {
            if (e != s->self && (F(int, e, 0x3c) & 2)) {
                if (e == F(char*, lbl_80404EDC, 0x160)) s->current = s->count;
                s->list[s->count++] = e;
            }
        }
    }
    fn_8005E49C(s, s->self);
    fn_802CD864(s->box, 1);
    fn_802CDA1C(s->box, 0.0f, 0);
    s->frozen = 1;
    lbl_803D525C.SetMode(0);
    lbl_80404F64->fadeB = 0.0f;
    lbl_80404F64->fadeA = 0.0f;
    for (int i = 0; i < lbl_80404F64->info->players; i++) {
        lbl_804055C4->Get(i)->Stop(1);
        fn_8010F108(lbl_80404F64->Get(i), 0);
    }
    s->f6cf24 = 0;
    F(float, lbl_80404EDC, 0x5198) = 4.0f;
}
