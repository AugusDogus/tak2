#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern F32 lbl_803472E0[];
int fn_8012A3F8(void*);
char* CAvatar_GetMount(void*);
}
struct Obj { char pad[0x40c]; GP(void) parts[5]; };
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: push the player's current weapon value (+0x684) when in weapon mode 4, else default.
extern "C" void Planetarium__GetNtcrkrSpeed(char* a, void* b) {
    char* p = Player0();
    float f = lbl_803472E0[0];
    if (F(int, p, 0x32c) == 4) {
        GP(void)* parts = ((Obj*)p)->parts;
        if (fn_8012A3F8(parts[4]) == 2) f = F(float, CAvatar_GetMount(parts[F(int, p, 0x32c)]), 0x684);
    }
    ts_PushFloat(a, b, f);
}
