#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LevelInfo { char pad[0x10]; U32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3fc - 0x3a4]; F32 fadeA; F32 pad400; F32 fadeB; };
extern "C" {
extern GP(Game) lbl_80404F64;
extern char lbl_8034BB90[];   // ""
void fn_802CEA2C(void*);
void fn_802CDFF0(void*, const char*);
void fn_802CED68(void*, const char*);
void fn_802CE8B8(void*, char*, int);
void fn_802CF0E8(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_802CEAD4(void*, int);
void fn_80066AC8(void*, int);
void fn_802CF0D8(void*, void*, void*);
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
struct Rumble { char d[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void Stop(int); };   // vptr +0xe8, +0x40
struct Pad {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Rumble* Get(int);   // +0x58
};
extern "C" Pad* lbl_804055C4;

// Open the pause message box (no text, title + two buttons), freeze game time and stop every
// pad's rumble, then install the callback (context: the screen if none). Owns its literals.
extern "C" void fn_8005C8B0(char* s, const char* title, char* tex1, char* tex2, int id1, int id2,
                            void* cb, void* ctx)
{
    char* d = s + 0x1c558;
    fn_802CEA2C(d);
    fn_802CED68(d, lbl_8034BB90);
    fn_802CDFF0(d, title);
    fn_802CE8B8(d, tex1, id1);
    fn_802CE8B8(d, tex2, id2);
    fn_802CF0E8(d, id1);
    fn_802CDA1C(d, 0.75f, 0);
    fn_802CEAD4(d, id2);
    F(int, s, 0x6cf28) = 1;
    lbl_803D525C.SetMode(0);
    lbl_80404F64->fadeB = 0.0f;
    lbl_80404F64->fadeA = 0.0f;
    for (unsigned i = 0; i < lbl_80404F64->info->players; i++) lbl_804055C4->Get(i)->Stop(1);
    fn_80066AC8(lbl_80404F64, 0);
    if (!ctx) ctx = s;
    fn_802CF0D8(s + 0x1c558, cb, ctx);
}
