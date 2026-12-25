#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LevelInfo { char pad[0x10]; S32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x3dc - 0x3a4]; GP(char) players[2]; U32 count; char pad3e8[0x3fc - 0x3e8]; F32 fadeA; F32 pad400; F32 fadeB;
    char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" {
extern GP(Game) gWorld;
void BaseMenu_Transition(void*, float, int);
void fn_8010F108(char*, int);
void fn_801AB17C(void*);
int MemFree(void*);
}
// Frame clock: SetMode undoes the scaling of the old mode, then enters the new one (the entry code of modes 1 and 2 is unused here).
struct Hud { char pad0[0x6cf28]; S32 frozen; char pad1[0x6d6e8 - 0x6cf2c]; char box[0x757c8 - 0x6d6e8]; GP(void) list; };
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
extern "C" Fade gTime;
struct Pad {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Get(int);   // +0x58
};
extern "C" Pad* gInput;

// Close the level-select box: give the players back control, release the pads, free the entry
// list, and set game time back to normal (owns its literals).
extern "C" void fn_8005ED7C(Hud* s)
{
    BaseMenu_Transition(s->box, 0.2f, 0);
    s->frozen = 0;
    int i = 0;
    if (i < gWorld->info->players) do {
        fn_8010F108(gWorld->Get(i), 1);
        fn_801AB17C(gInput->Get(i));
    } while (++i < gWorld->info->players);
    if (s->list) {
        MemFree(s->list);
        s->list = 0;
    }
    gTime.SetMode(3);
    gWorld->fadeB = 1.0f;
    gWorld->fadeA = 1.0f;
}
