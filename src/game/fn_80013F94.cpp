#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern int lbl_80405F88;                // random seed
extern float lbl_8034668C[];            // 0.0f
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
float RandRange(int* seed, float lo, float hi);    // random float in [lo, hi]
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

// Script (object, time, jitter): move the caller to the object's position plus a random offset
// of up to +-jitter per axis.
extern "C" void Fighter__FireWeaponRandomCube(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    float t = ts_PopFloat(a, b);
    float r = ts_PopFloat(a, b);
    char* self = F(char*, a, 0xc8);
    if (o) {
        Vec3f p = *F(Vec3f*, o, 0x15c);
        Vec3f* pp = &p;
        if (r != lbl_8034668C[0]) {
            float x = RandRange(&lbl_80405F88, -r, r);
            float y = RandRange(&lbl_80405F88, -r, r);
            float z = RandRange(&lbl_80405F88, -r, r);
            Vec3f j(x, y, z);
            *pp += j;
        }
        fn_80093A50(self, pp, 0, t);
    } else {
        fn_80093A50(self, 0, 0, t);
    }
}
