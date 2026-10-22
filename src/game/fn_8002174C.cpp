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

extern float lbl_80346E18[], lbl_80346E1C[];
void fn_801C09A4(char*, int, float, float);
}

// Script (name): fn_801C09A4(name, 0, ...).
extern "C" void fn_8002174C(char* a, void* b) {
    int own;
    fn_801C09A4(fn_802AB73C(a, b, &own), 0, lbl_80346E18[0], lbl_80346E1C[0]);
}
