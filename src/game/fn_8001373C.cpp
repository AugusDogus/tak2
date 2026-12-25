#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern int lbl_80405F88;                // random seed
extern float lbl_80406F88;              // degrees -> radians
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
float RandRange(int* seed, float lo, float hi);    // random float in [lo, hi]
float sinf(float);               // sinf
float cosf(float);               // cosf
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

static inline void SetRotY(Mtx33& r, float a) {
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}

// Script (object, time, spread): move the caller (mode 0) to a point at the object's distance,
// rotated about Y by a random angle in +-spread degrees.
extern "C" void Fighter__FireWeaponInAccurately(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    float t = ts_PopFloat(a, b);
    float r = ts_PopFloat(a, b);
    char* self = F(char*, a, 0xc8);
    if (o) {
        Vec3f p = *F(Vec3f*, o, 0x15c);
        Vec3f* pp = &p;
        Vec3f d;
        d = *pp - F(Vec3f, self, 0x34);
        float ang = RandRange(&lbl_80405F88, -r, r) * lbl_80406F88;
        Mtx33 m;
        SetRotY(m, ang);
        d = d * m;
        *pp = F(Vec3f, self, 0x34) + d;
        fn_80093A50(self, pp, 0, t);
    } else {
        fn_80093A50(self, 0, 0, t);
    }
}
