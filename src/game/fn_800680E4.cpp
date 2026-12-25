#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 gRequestedLevel[];
extern GP(char) gGame;
extern GP(char) gSound;
extern char lbl_80351DDC[];
int Fade__IsFadingOut(int);
int fn_80299838(int);
void fn_80299590(int, int, int);
int fn_802602B8(char*, float);
void fn_80055000(char*, char*, int);
}
struct Fade { char pad[0x28]; F32 level; char pad2c[0x3c - 0x2c]; S32 mode; S32 steps; };
extern "C" Fade gTime;
struct Obj { char pad[0xe8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void Enable(int); };
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual int Active(unsigned); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Obj* Get(unsigned); };
extern "C" Pads* gInput;
struct LevelInfo { char pad[0x10]; U32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Start a level (or restart when b == -1): music, "last_fade" setting, fade reset, enable every pad (owns its literals).
extern "C" void fn_800680E4(Game* g, int a, int b)
{
    if (a != -1) gRequestedLevel[0] = a;
    if (b == -1) {
        if (F(int, g, 0x38b0) == 0) F(int, g, 0x38ac) = 1;
        F(int, g, 0x28) = 1;
    } else {
        if (!Fade__IsFadingOut(0) && !fn_80299838(0)) {
            fn_80299590(b, 0, 0);
            fn_802602B8(gSound, 1.0f);
        }
        char* m = gGame;
        F(int, g, 0x40) = 1;
        fn_80055000(m + 0x15c, lbl_80351DDC, b);
        Fade* f = &gTime;
        switch (f->mode) {
        case 0:
            f->level = 0.017f;
            break;
        case 1:
            for (int i = 0; i < f->steps; i++) f->level = f->level * 2.0f;
            break;
        case 2:
            for (int i = 0; i < f->steps; i++) f->level = f->level * 0.5f;
            break;
        }
        f->mode = 0;
        f->level = 0.0f;
        F(float, g, 0x3fc) = 0.0f;
        F(float, g, 0x404) = 0.0f;
    }
    for (unsigned i = 0; i < g->info->players; i++)
        if (gInput->Active(i)) gInput->Get(i)->Enable(1);
}
