#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

}

// Script (object): push the object's position.
extern "C" void fn_80026498(char* a, void* b) {
    Vec3f& p = F(Vec3f, fn_801D5FBC(a, b, 0), 0x34);
    float x = p.x, y = p.y, z = p.z;
    fn_802AB5A4(a, b, x);
    fn_802AB5A4(a, b, y);
    fn_802AB5A4(a, b, z);
}
