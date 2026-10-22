#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern char lbl_8034F4F0[];   // flag-store entry name
extern char lbl_8034BB90[];   // ""
char* fn_80055060(void*, const char*, const char*, int, int, int);
char* fn_80055084(void*, const char*, const char*, int, int, int, char*);
void* fn_801BA0CC(unsigned, int);
void fn_8005E49C(char*, char*);
void fn_802CD864(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_8010F108(char*, int);
}
struct TimeCtl {
    char pad[0x28];
    F32 dt;          // +0x28
    char pad2[0x10];
    S32 mode;          // +0x3c
    S32 power;         // +0x40
};
extern "C" TimeCtl lbl_803D525C;
struct Rumble { char d[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void Stop(int); };
struct Pad {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Rumble* Get(int);   // +0x58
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
static inline char* First(void) { return fn_80055060(lbl_80404EDC + 0x15c, lbl_8034F4F0, lbl_8034BB90, 0, 0, 1); }
static inline char* Next(char* e) { return fn_80055084(lbl_80404EDC + 0x15c, lbl_8034F4F0, lbl_8034BB90, 0, 0, 1, e); }

// Open the level-select box: collect the unlocked entries other than the current one (current
// one's index remembered), show the box, freeze time, stop rumble for every player (owns its
// literals).
extern "C" void fn_8005EA18(char* s, char* obj)
{
    F(char*, s, 0x757d4) = 0;
    if (obj)
        F(char*, s, 0x757d4) = fn_80055060(lbl_80404EDC + 0x15c, lbl_8034F4F0,
                                           F(char*, F(char*, obj, 0x80), 0x94) + 0x20,
                                           F(int, F(char*, lbl_80404F64, 0x3a0), 4), 0, 7);
    F(int, s, 0x757cc) = 0;
    for (char* e = First(); e; e = Next(e))
        if (e != F(char*, s, 0x757d4) && (F(int, e, 0x3c) & 2)) F(int, s, 0x757cc)++;
    if (F(int, s, 0x757cc)) {
        F(GP(char)*, s, 0x757c8) = (GP(char)*)fn_801BA0CC(F(int, s, 0x757cc) * 4, 8);
        if (!F(GP(char)*, s, 0x757c8)) return;
        F(int, s, 0x757d0) = 0;
        F(int, s, 0x757cc) = 0;
        for (char* e = First(); e; e = Next(e)) {
            if (e != F(char*, s, 0x757d4) && (F(int, e, 0x3c) & 2)) {
                if (e == F(char*, lbl_80404EDC, 0x160)) F(int, s, 0x757d0) = F(int, s, 0x757cc);
                int n = F(int, s, 0x757cc);
                F(GP(char)*, s, 0x757c8)[n] = e;
                F(int, s, 0x757cc) = n + 1;
            }
        }
    }
    fn_8005E49C(s, F(char*, s, 0x757d4));
    char* d = s + 0x6d6e8;
    fn_802CD864(d, 1);
    fn_802CDA1C(d, 0.0f, 0);
    F(int, s, 0x6cf28) = 1;
    Restore(&lbl_803D525C);
    TimeCtl* t = &lbl_803D525C;
    t->mode = 0;
    t->dt = 0.0f;
    SetScale(0.0f);
    for (int i = 0; i < F(int, F(char*, lbl_80404F64, 0x3a0), 0x10); i++) {
        lbl_804055C4->Get(i)->Stop(1);
        fn_8010F108(((Globals*)lbl_80404F64)->Get(i), 0);
    }
    F(int, s, 0x6cf24) = 0;
    F(float, lbl_80404EDC, 0x5198) = 4.0f;
}
