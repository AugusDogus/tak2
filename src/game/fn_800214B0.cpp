#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo lbl_80399440[];

extern S32 lbl_80405F88;
int fn_801CDEFC(S32*, int, int);
}
struct DinkyState { char pad[0x28]; S32 levels[18]; S32 count; S32 cursor; };

// Script: pick a random dinky level that fits the player count; push its cursor.
extern "C" void fn_800214B0(char* a, void* b) {
    int i;
    char* g;
    do {
        i = fn_801CDEFC(&lbl_80405F88, 0, F(DinkyState*, lbl_80404EDC, 0xdc)->count - 1);
        g = lbl_80404EDC;
        F(int, g, 0xb0) = F(DinkyState*, g, 0xdc)->levels[i];
    } while (!F(int, g, 0xf0) ? (lbl_80399440[F(int, g, 0xb0)].flags & 0x10)
                              : !(lbl_80399440[F(int, g, 0xb0)].flags & 0x10) && !(lbl_80399440[F(int, g, 0xb0)].flags & 0x40));
    F(DinkyState*, lbl_80404EDC, 0xdc)->cursor = i;
    fn_802AB564(a, b, i);
}
