#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

// Script (object, time, lead): move the caller to the object's position within time; with lead,
// aim where the object will be (its velocity +0x64 times distance / time).
extern "C" void Fighter__FireWeapon(char* a, void* b) {
    char* o = PORT_PTR(char, ts_PopInt(a, b));
    float t = ts_PopFloat(a, b);
    int lead = ts_PopInt(a, b) ? 1 : 0;
    char* self = F(char*, a, 0xc8);
    if (o) {
        Vec3f p = *F(Vec3f*, o, 0x15c);
        Vec3f* pp = &p;
        if (lead) {
            float k = (*F(Vec3f*, self, 0x15c) - *pp).Length() / t;
            *pp += F(Vec3f, o, 0x64) * k;
        }
        fn_80093A50(self, pp, 0, t);
    } else {
        fn_80093A50(self, 0, 0, t);
    }
}
