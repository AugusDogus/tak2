#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern F32 lbl_803472E4[];
void ts_PushFloat(void*, void*, float);
int fn_8012A3F8(void*);
char* CAvatar_GetMount(void*);
float CPath_GetLength(void*);
}
struct Obj { char pad[0x40c]; GP(void) parts[5]; };
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: push the progress (0..1) of the player's current weapon animation in weapon mode 4.
extern "C" void Planetarium__GetNtcrkrDistFromT(char* a, void* b) {
    char* p = Player0();
    float f = lbl_803472E4[0];
    if (F(int, p, 0x32c) == 4) {
        GP(void)* parts = ((Obj*)p)->parts;
        if (fn_8012A3F8(parts[4]) == 2) {
            char* w = CAvatar_GetMount(parts[F(int, p, 0x32c)]) + 0x40c;
            f = F(float, w, 0x1c) / CPath_GetLength(F(void*, w, 0x4));
        }
    }
    ts_PushFloat(a, b, f);
}
