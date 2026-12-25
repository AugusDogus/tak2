#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gDinkMeters;   // meters HUD
extern GP(char) gActorMgr;   // object lists
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

extern F32 lbl_803469E8[];
void fn_800F1588(char*);
}
struct Meter { F32 frac; char pad[0x218]; };
struct Hud { char pad[0x24]; Meter m[2]; };

// Script (player): empty that player's meter and redraw.
extern "C" void DinkMeters__FightSetToZero(char* a, void* b) {
    int i = ts_PopInt(a, b);
    char* h = gDinkMeters;
    if (h) {
        ((Hud*)h)->m[i].frac = lbl_803469E8[0];
        fn_800F1588(h);
    }
}
