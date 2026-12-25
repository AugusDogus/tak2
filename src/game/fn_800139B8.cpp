#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

// Script (object, time): move the caller (mode 1) to the object within time.
extern "C" void Fighter__LobWeapon(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float t = ts_PopFloat(a, b);
    char* self = F(char*, a, 0xc8);
    if (o) fn_80093A50(self, F(Vec3f*, o, 0x15c), 1, t);
    else fn_80093A50(self, 0, 1, t);
}
