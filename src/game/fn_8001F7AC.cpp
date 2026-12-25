#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern GP(char) gActorMgr;
extern S32 lbl_803A150C[];   // player colours
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* Heap_New(int);                 // new
int sprintf(char*, const char*, ...);     // sprintf

extern F32 lbl_80346A28[];
extern char lbl_803469CC[];   // "worlds\\d_phnx\\meters.dbl"
char* fn_800EF2BC(void*, int, int, int, int, float);
int dblLoad(const char*, int, int);
}
struct Meter {
    char pad[0xc];
    virtual void v0(); virtual void v1();
    virtual void Show(int);   // +0x18
};

// Script (player): create the player's 0x38-byte meter from meters.dbl and show it.
extern "C" void DinkyGames__ShowScoreWithIcon(char* a, void* b) {
    int i = ts_PopInt(a, b);
    char* m = fn_800EF2BC(Heap_New(0x38), i, i * 0x1f4 + 0x37, 0x28, lbl_803A150C[i], lbl_80346A28[0]);
    F(int, m, 0x10) = dblLoad(lbl_803469CC, 0, 0);
    ((Meter*)m)->Show(i);
}
