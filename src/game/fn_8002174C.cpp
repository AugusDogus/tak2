#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo gLevels[];

extern float lbl_80346E18[], lbl_80346E1C[];
int Sfx_Play2D(char*, float, int, float);
}

// Script (name): Sfx_Play2D(name, 0, ...).
extern "C" void DinkyTemple__Play2DSound(char* a, void* b) {
    int own;
    Sfx_Play2D(ts_PopString(a, b, &own), lbl_80346E18[0], 0, lbl_80346E1C[0]);
}
