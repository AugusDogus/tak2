#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_803BF0E0[];
char* fn_802AB73C(void*, void*, S32*);
void fn_8003371C(void*, const char*, int);
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];
}

// Script (name): fn_8003371C(lbl_803BF0E0, name, 0) unless the level has flag 0x80.
extern "C" void fn_8002E6FC(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    if (!(lbl_80399440[F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)].flags & 0x80)) fn_8003371C(lbl_803BF0E0, name, 0);
    if (own && name) delete[] name;
}
