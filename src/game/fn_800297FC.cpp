#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void fn_801BBA44(void*);

}

// Script (object): push the object's model position (+0x80 -> +0x50).
extern "C" void fn_800297FC(char* a, void* b) {
    Vec3f p = F(Vec3f, F(char*, fn_801D5FBC(a, b, 0), 0x80), 0x50);
    Vec3f* pp = &p;
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, pp->y);
    fn_802AB5A4(a, b, pp->z);
}
