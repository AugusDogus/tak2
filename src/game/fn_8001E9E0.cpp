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

void fn_800F18B4(char*, int);
}

// Script (mode): set the meters HUD mode (0 means 2).
extern "C" void DinkMeters__ShowWhoWon(char* a, void* b) {
    int m = ts_PopInt(a, b);
    char* h = gDinkMeters;
    if (h) {
        if (m == 0) m = 2;
        fn_800F18B4(h, m);
    }
}
