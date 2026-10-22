#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern int lbl_80405F88;                // random seed
extern float lbl_80406F88;              // degrees -> radians
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
float fn_801CDFCC(int* seed, float lo, float hi);    // random float in [lo, hi]
float fn_8018D424(float);               // sinf
float fn_8018D25C(float);               // cosf
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

// Script (object, time, spread): move the caller (mode 0) to a point at the object's distance,
// rotated about Y by a random angle in +-spread degrees.
extern "C" void fn_8001373C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    float t = fn_802AB6B8(a, b);
    float r = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
    if (o) {
        Vec3f p = *F(Vec3f*, o, 0x15c);
        Vec3f* pp = &p;
        Vec3f d;
        d = *pp - F(Vec3f, self, 0x34);
        float ang = fn_801CDFCC(&lbl_80405F88, -r, r) * lbl_80406F88;
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        Mtx33 m;
        m.m[0] = c; m.m[1] = 0.0f; m.m[2] = -s;
        m.m[3] = 0.0f; m.m[4] = 1.0f; m.m[5] = 0.0f;
        m.m[6] = s; m.m[7] = 0.0f; m.m[8] = c;
        d = d * m;
        *pp = F(Vec3f, self, 0x34) + d;
        fn_80093A50(self, pp, 0, t);
    } else {
        fn_80093A50(self, 0, 0, t);
    }
}
