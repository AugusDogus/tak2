#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern int lbl_80405F88;                // random seed
extern float lbl_8034668C[];            // 0.0f
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
float fn_801CDFCC(int* seed, float lo, float hi);    // random float in [lo, hi]
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

// Script (object, time, jitter): move the caller to the object's position plus a random offset
// of up to +-jitter per axis.
extern "C" void fn_80013F94(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    float t = fn_802AB6B8(a, b);
    float r = fn_802AB6B8(a, b);
    char* self = F(char*, a, 0xc8);
    if (o) {
        Vec3f p = *F(Vec3f*, o, 0x15c);
        Vec3f* pp = &p;
        if (r != lbl_8034668C[0]) {
            float x = fn_801CDFCC(&lbl_80405F88, -r, r);
            float y = fn_801CDFCC(&lbl_80405F88, -r, r);
            float z = fn_801CDFCC(&lbl_80405F88, -r, r);
            Vec3f j(x, y, z);
            *pp += j;
        }
        fn_80093A50(self, pp, 0, t);
    } else {
        fn_80093A50(self, 0, 0, t);
    }
}
