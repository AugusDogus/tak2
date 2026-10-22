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
}

// Script (x, y, z, t): fn_80103850(camera mode 0xd, (x, y, z), t).
extern "C" void fn_80017F44(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float t = fn_802AB6B8(a, b);
    char* c = fn_8021467C(lbl_8040572C + 0x70, 0xd);
    Vec3f p(x, y, z);
    fn_80103850(c, p, t);
}
