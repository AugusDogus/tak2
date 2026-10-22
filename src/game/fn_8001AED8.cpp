#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern float lbl_80346854[], lbl_80346858[];  // 1.0, 0.97
}

struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};

// Script (a, b): 1 if b lies within ~14 degrees of a's facing (cos > 0.97).
extern "C" void fn_8001AED8(char* a, void* b) {
    char* o1 = fn_801D5FBC(a, b, 0);
    char* o2 = fn_801D5FBC(a, b, 0);
    Vec3f fwd = ((Rot*)(o1 + 0x40))->Fwd();
    Vec3f d = F(Vec3f, o2, 0x34) - F(Vec3f, o1, 0x34);
    float len = d.Length();
    d *= lbl_80346854[0] / len;
    fn_802AB564(a, b, (d * fwd).Ref().Sum() > lbl_80346858[0]);
}
