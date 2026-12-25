#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern char gVoiceOver[];
char* ts_PopString(void*, void*, S32*);
void fn_8003371C(void*, const char*, int);
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo gLevels[];
}

// Script (name): fn_8003371C(gVoiceOver, name, 0) unless the level has flag 0x80.
extern "C" void Avatar__PlayVoiceOver(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    if (!(gLevels[F(int, F(char*, gWorld, 0x3a0), 0x4)].flags & 0x80)) fn_8003371C(gVoiceOver, name, 0);
    if (own && name) delete[] name;
}
