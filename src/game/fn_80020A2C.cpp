#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/widget.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo lbl_80399440[];

}

// Script (on): dinky flag +0x78.
extern "C" void fn_80020A2C(char* a, void* b) {
    int on = fn_802AB650(a, b);
    F(int, F(char*, lbl_80404EDC, 0xdc), 0x78) = on != 0;
}
