#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_8034BB90[];   // ""
void fn_802CEA2C(void*);
void fn_802CDFF0(void*, const char*);
void fn_802CED68(void*, const char*);
void fn_802CE8B8(void*, char*, int);
void fn_802CF0E8(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_802CEAD4(void*, int);
void fn_80066AC8(char*, int);
void fn_802CF0D8(void*, void*, void*);
}
struct TimeCtl {
    char pad[0x28];
    F32 dt;          // +0x28
    char pad2[0x10];
    S32 mode;          // +0x3c: 0 off, 1 slowed, 2 sped up, 3 normal
    S32 power;         // +0x40
};
extern "C" TimeCtl lbl_803D525C;
struct Rumble { char d[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void Stop(int); };   // vptr +0xe8, +0x40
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
    Restore(&lbl_803D525C);
    TimeCtl* t = &lbl_803D525C;
    t->mode = 0;
    t->dt = 0.0f;
    SetScale(0.0f);
    for (unsigned i = 0; i < F(unsigned, F(char*, lbl_80404F64, 0x3a0), 0x10); i++)
        lbl_804055C4->Get(i)->Stop(1);
    fn_80066AC8(lbl_80404F64, 0);
    if (!ctx) ctx = s;
    fn_802CF0D8(s + 0x1c558, cb, ctx);
}
