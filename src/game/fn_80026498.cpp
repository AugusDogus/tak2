#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

}

// Script (object): push the object's position.
extern "C" void Simple__GetPosition(char* a, void* b) {
    Vec3f& p = F(Vec3f, ts_PopActor(a, b, 0), 0x34);
    float x = p.x, y = p.y, z = p.z;
    ts_PushFloat(a, b, x);
    ts_PushFloat(a, b, y);
    ts_PushFloat(a, b, z);
}
