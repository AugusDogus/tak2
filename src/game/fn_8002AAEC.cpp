#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
char* fn_8021467C(void*, int);           // camera mode object by id

extern F32 lbl_803473A8[];
int fn_801B6534(void*, Vec3f*, Vec3f*, Vec3f*, int, int, float);
}

// Script (object, tx, ty, tz, vy): launch the object at (tx, ty, tz) with initial vertical speed
// vy (+0x64 velocity); push the flight time (+0x538 + 0x2c).
extern "C" void fn_8002AAEC(char* a, void* b) {
    Vec3f t;
    Vec3f* pt = &t;
    char* o = fn_801D5FBC(a, b, 0);
    char* bal = o + 0x538;
    t.x = fn_802AB6B8(a, b);
    pt->y = fn_802AB6B8(a, b);
    pt->z = fn_802AB6B8(a, b);
    float vy = fn_802AB6B8(a, b);
    Vec3f* v = &F(Vec3f, o, 0x64);
    v->Set(lbl_803473A8[0], vy, lbl_803473A8[0]);
    fn_801B6534(bal, &F(Vec3f, o, 0x34), pt, v, 0, 0, F(float, o, 0x534));
    fn_802AB5A4(a, b, F(float, bal, 0x2c));
}
