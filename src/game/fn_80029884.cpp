#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void Heap_DeleteArray(void*);

}

// Script (object, x, y, z): push (x, y, z) rotated into the object's frame.
extern "C" void Actor__VectorAtBodyToWorld(char* a, void* b) {
    Vec3f v;
    Vec3f* pv = &v;
    char* o = ts_PopActor(a, b, 0);
    v.x = ts_PopFloat(a, b);
    pv->y = ts_PopFloat(a, b);
    pv->z = ts_PopFloat(a, b);
    v = *pv * F(Mtx33, o, 0x40);
    ts_PushFloat(a, b, v.x);
    ts_PushFloat(a, b, pv->y);
    ts_PushFloat(a, b, pv->z);
}
