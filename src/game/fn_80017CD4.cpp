#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // camera
extern GP(char) lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_8021467C(void*, int);          // camera mode object by id
extern F32 lbl_80346778[];
}

struct Rot {
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};

// Script: the point k units ahead of the global camera (+0x1c50 position, +0x1c5c matrix).
extern "C" void fn_80017CD4(char* a, void* b) {
    char* g = lbl_80404F64;
    Vec3f v;
    Vec3f* pv = &v;
    Vec3f f = ((Rot*)(g + 0x1c5c))->Fwd();
    v = F(Vec3f, g, 0x1c50) + f * lbl_80346778[0];
    fn_802AB5A4(a, b, pv->x);
    fn_802AB5A4(a, b, pv->y);
    fn_802AB5A4(a, b, pv->z);
}
