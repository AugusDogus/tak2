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

extern TypeId kClass_Avatar[], kClass_Simple[];
void fn_800F131C(char*, int, int, int);
}

// Script (object, value, a, b, -): feed a meter: for the player in level 24 call
// fn_800F131C(hud, b, a); for type kClass_Simple objects in state 0x25/0x23 set meter 0x240/0x45c.
extern "C" void DinkMeters__UpdateMeters(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float v = ts_PopFloat(a, b);
    int p1 = ts_PopInt(a, b);
    int p2 = ts_PopInt(a, b);
    int p3 = ts_PopInt(a, b);
    char* h = gDinkMeters;
    if (h) {
        if ((F(unsigned, o, 0) & kClass_Avatar[0].mask) == kClass_Avatar[0].value) {
            if (F(int, F(char*, gWorld, 0x3a0), 0x4) == 0x18) fn_800F131C(h, p2, p1, p3);
        } else if ((F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value) {
            if (F(int, o, 0x1fc) == 0x25) F(float, h, 0x240) = v;
            else if (F(int, o, 0x1fc) == 0x23) F(float, h, 0x45c) = v;
        }
    }
}
