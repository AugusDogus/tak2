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

void Heap_DeleteArray(void*);
int Sfx_Play3DAtPos(char*, Vec3f*, int);
}

// Script (name, x, y, z): Sfx_Play3DAtPos(name, (x, y, z), 0). Note: the original frees an owned
// name before passing it on.
extern "C" void DinkyTemple__Play3DSound(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    Vec3f p(x, y, z);
    if (own && name) delete[] name;
    Sfx_Play3DAtPos(name, &p, 0);
}
