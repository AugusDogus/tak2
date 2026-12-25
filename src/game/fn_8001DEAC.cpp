#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80404E04;   // meters HUD
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern S32 lbl_80405F88;
float fn_801CDFCC(S32* seed, float lo, float hi);
}

static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void Norm(Vec3f& v) {
    float l = v.Length();
    v *= 1.0f / l;
}

// Script (x, -, z, -, -, -): push a random-length (2..8) horizontal offset from the caller
// toward (x, z).
extern "C" void fn_8001DEAC(char* a, void* b) {
    Vec3f p = F(Vec3f, F(char*, a, 0xc8), 0x34);
    Vec3f* pp = &p;
    float x = fn_802AB6B8(a, b);
    fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    fn_802AB6B8(a, b);
    fn_802AB6B8(a, b);
    fn_802AB6B8(a, b);
    Vec3f t;
    Zero(t);
    t.Set(x, pp->y, z);
    Vec3f d;
    Zero(d);
    d = t - *pp;
    Norm(d);
    d = d * fn_801CDFCC(&lbl_80405F88, 2.0f, 8.0f);
    float rx = d.x, ry = d.y, rz = d.z;
    fn_802AB5A4(a, b, rx);
    fn_802AB5A4(a, b, ry);
    fn_802AB5A4(a, b, rz);
}
