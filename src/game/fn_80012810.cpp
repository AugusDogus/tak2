#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern S32 lbl_8040594C;
extern GP(char) lbl_80405778;              // object list
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_800E1B18(void* mem, int, int, int, int, int, void*, Vec3f* pos, float, int);  // object ctor
void fn_80253E3C(void* list, void* obj);  // add object
}
struct ObjMem { char data[0x2c0c]; };

// Script (x, y, z, f): create an object (0x2c0c bytes) at (x, y, z), add it to the object list,
// set its +0x88 flag; returns it.
extern "C" void fn_80012810(char* a, void* b) {
    PORT_TEMP0(Vec3f, p);   // passed by address to the object ctor: guest memory
    Vec3f* pp = &p;
    pp->x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    float f = fn_802AB6B8(a, b);
    char* o = fn_800E1B18(PORT_NEW(ObjMem), 0, 0, 0, lbl_8040594C, F(int, lbl_80404F64, 0x1be8),
                          (char*)lbl_80404F64 + 0x20, pp, f, -1);
    fn_80253E3C(lbl_80405778, o);
    F(int, o, 0x88) = 1;
    fn_802AB564(a, b, (int)PORT_ADDR(o));
}
