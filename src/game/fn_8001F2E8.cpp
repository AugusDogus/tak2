#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];

void fn_80065968(void*, int);
}

// Script (on): in two-player levels, fn_80065968(globals, on != 0).
extern "C" void fn_8001F2E8(char* a, void* b) {
    int on = fn_802AB650(a, b);
    char* g = lbl_80404F64;
    char* g2 = lbl_80404EDC;
    unsigned f = lbl_80399440[F(int, F(char*, g, 0x3a0), 0x4)].flags;
    int two = (f & 0x10) || (F(int, g2, 0xf0) && (f & 0x40));
    if (two) {
        if (on) fn_80065968(lbl_80404F64, 1);
        else fn_80065968(lbl_80404F64, 0);
    }
}
