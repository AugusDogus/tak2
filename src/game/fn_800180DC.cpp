#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_8040572C;              // camera
extern char* lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_8021467C(void*, int);          // camera mode object by id
void fn_80103850(void*, Vec3f, float);
void fn_801038A0(void*, Vec3f, float);
}

// Script (x, y, z, x2, y2, z2, t): camera mode 0xd: fn_80103850 to the first point and
// fn_801038A0 to the second over t.
extern "C" void fn_800180DC(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float x2 = fn_802AB6B8(a, b);
    float y2 = fn_802AB6B8(a, b);
    float z2 = fn_802AB6B8(a, b);
    float t = fn_802AB6B8(a, b);
    char* c = fn_8021467C(lbl_8040572C + 0x70, 0xd);
    Vec3f p(x, y, z);
    fn_80103850(c, p, t);
    Vec3f q(x2, y2, z2);
    fn_801038A0(c, q, t);
}
