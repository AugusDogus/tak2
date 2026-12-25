#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

int fn_8013D230(void*);
void fn_80130734(void*);
}
struct Obj { char pad[0x40c]; GP(void) parts[12]; };

// Script (object): in weapon mode 11 with the weapon in state 6, fn_80130734(weapon).
extern "C" void Avatar__ExitProne(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if (F(int, o, 0x32c) == 0xb) {
        GP(void)* parts = ((Obj*)o)->parts;
        if (fn_8013D230(parts[11]) == 6) fn_80130734(parts[11]);
    }
}
