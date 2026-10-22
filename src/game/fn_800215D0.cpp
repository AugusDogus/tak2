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

}

// Script: reset both players' win counts.
extern "C" void fn_800215D0(void) {
    char* g = lbl_80404EDC;
    F(int, F(char*, g, 0xdc), 0x8c) = 0;
    F(int, F(char*, g, 0xdc), 0x90) = 0;
}
