#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_803D527C[];
extern GP(char) lbl_804055C4;
void fn_802D2690(void*);
void fn_802D24E4(void*, int, int, int, int, int);
float fn_802D2388();
float fn_802D23D4();
void fn_802D3004(void*, float, float);
void fn_802D30C8(void*, float, float);
void fn_802D31F4(void*, int);
void fn_802D32EC(void*, float, float, float, float);
void fn_802D3EEC(void*, int);
void fn_802D1F1C(void*);
void fn_802C71CC(void*, int);
void fn_802C6DA8(void*, float, float);
void fn_802C722C(void*, int);
int fn_801C09A4(const char*, int, float, float);
}
struct Snd { char d[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void Play(int, int, int); };   // vptr +0xe8, Play +0x38
struct Pad {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Snd* Get(int);   // +0x58
};

// Show the "new record" banner once: build its sprite, start the flash, and (if the record beats
// the stored best) play the fanfare and the two sound cues.
extern "C" void fn_8005AC80(char* s)
{
    if (F(int, s, 0x2753c)) return;
    F(int, s, 0x2753c) = 1;
    char* spr = s + 0x27540;
    fn_802D2690(spr);
    fn_802D24E4(spr, F(int, s, 0x1a8), 0x12, 0, 1, 1);
    float x = fn_802D2388() * 0.8f - 25.0f;
    fn_802D3004(spr, x, fn_802D23D4() * 0.05f);
    fn_802D30C8(spr, 0.75f, 0.75f);
    fn_802D31F4(spr, 0x12c);
    fn_802D32EC(spr, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802D3EEC(spr, 0);
    fn_802D1F1C(F(char*, s, 0x276a4));
    fn_802C71CC(F(char*, s, 0x276a4) + 0x304, 1);
    fn_802C6DA8(F(char*, s, 0x276a4) + 0x304, 0.0f, 0.0f);
    fn_802C6DA8(F(char*, s, 0x276a4) + 0x304, 0.15f, 0.5f);
    fn_802C6DA8(F(char*, s, 0x276a4) + 0x304, 0.3f, 1.0f);
    fn_802C722C(F(char*, s, 0x276a4) + 0x304, 0);
    float best = lbl_803D527C[0];
    if (!(best <= F(float, s, 0x276dc))) {
        char* pad = lbl_804055C4;
        F(float, s, 0x276dc) = best + 10.0f;
        ((Pad*)pad)->Get(0)->Play(0x1f4, 0x150, 0);
        fn_801C09A4("Help_icon1", 0, 1.0f, 0.0f);
        fn_801C09A4("Help_icon2", 0, 1.0f, 0.0f);
    }
}
// ppcdiff-run: PPC_POKE=a1+0x2753c=0,0x803D527C=0x41200000,a1+0x276dc=0x40000000 PPC_VRET=0x92600000
// ppcdiff-run: PPC_POKE=a1+0x2753c=0,0x803D527C=0x41200000,a1+0x276dc=0x41a00000 PPC_VRET=0x92600000
// ppcdiff-run: PPC_POKE=a1+0x2753c=1
