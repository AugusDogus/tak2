#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=1 PPC_POKE=a1+0x388c=0x92600000,a1+0x3890=0x92700000,0x803D5298=1,0x803D529C=2,a1+0x3a0=0x92800000,0x92800010=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=a1+0x388c=0x92600000,a1+0x3890=0x92700000,0x803D5298=1,0x803D529C=2,a1+0x3a0=0x92800000,0x92800010=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80405788;
void fn_8025B510(char*, int);
void fn_80066AC8(void*, int);
void fn_802D1DAC(int);
void fn_80061884(char*);
void fn_800611DC(char*);
void fn_80061280(char*);
}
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
extern "C" Fade lbl_803D525C;
struct Obj { char pad[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void Enable(int); };
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual int Active(unsigned); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Obj* Get(unsigned); };
extern "C" Pads* lbl_804055C4;
struct LevelInfo { char pad[0x10]; U32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3fc - 0x3a4]; F32 fadeA; F32 pad400; F32 fadeB; };
// Leave (on) or enter the pause/HUD state: reset the fade, re-enable every pad, refresh the meter (owns its literals).
extern "C" void fn_8006871C(Game* g, int on)
{
    if (on) {
        lbl_803D525C.SetMode(0);
        g->fadeB = 0.0f;
        g->fadeA = 0.0f;
        unsigned i = 0;
        fn_8025B510(lbl_80405788, 0);
        F(int, F(char*, g, 0x388c), 0x6cf28) = 1;
        while (i < g->info->players) lbl_804055C4->Get(i++)->Enable(1);
        fn_80066AC8(g, 0);
        fn_802D1DAC(F(int, F(char*, g, 0x388c), 0x6d09c));
        fn_80061884(F(char*, g, 0x388c) + 0x276e0);
        fn_800611DC(F(char*, g, 0x388c) + 0x276e0);
    } else
        fn_80061280(F(char*, g, 0x388c) + 0x276e0);
}
