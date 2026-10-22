#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern F32 lbl_803472E4[];
void fn_802AB5A4(void*, void*, float);
int fn_8012A3F8(void*);
char* fn_8012A244(void*);
float fn_8026BB1C(void*);
}
struct Obj { char pad[0x40c]; GP(void) parts[5]; };
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: push the progress (0..1) of the player's current weapon animation in weapon mode 4.
extern "C" void fn_80027EA8(char* a, void* b) {
    char* p = Player0();
    float f = lbl_803472E4[0];
    if (F(int, p, 0x32c) == 4) {
        GP(void)* parts = ((Obj*)p)->parts;
        if (fn_8012A3F8(parts[4]) == 2) {
            char* w = fn_8012A244(parts[F(int, p, 0x32c)]) + 0x40c;
            f = F(float, w, 0x1c) / fn_8026BB1C(F(void*, w, 0x4));
        }
    }
    fn_802AB5A4(a, b, f);
}
