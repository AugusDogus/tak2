#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern GP(char) lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_8006CBE0(void*, int);
void fn_80071874(void*);
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];
}

static inline int LevelA(char* g, char* g2) {
    int ok = 0;
    unsigned fl = lbl_80399440[F(int, F(char*, g, 0x3a0), 0x4)].flags;
    if ((fl & 0x10) || (F(int, g2, 0xf0) && (fl & 0x40))) ok = 1;
    return ok;
}

// Script: fn_8006CBE0(globals, 0), again with 1 when the level allows it; fn_80071874.
extern "C" void fn_8001C0EC(void) {
    fn_8006CBE0(lbl_80404F64, 0);
    if (LevelA(lbl_80404F64, lbl_80404EDC)) fn_8006CBE0(lbl_80404F64, 1);
    fn_80071874(F(void*, lbl_80404EDC, 0x54a4));
}
