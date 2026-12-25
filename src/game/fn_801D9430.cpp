#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { char* ts_PopActor(void*, void*, int); void ts_PushFloat(void*, void*, float); }
extern "C" void Simple__GetRot(void* a, void* b) {
    Vec3f* v = (Vec3f*)(ts_PopActor(a, b, 0) + 0x2a0);
    ts_PushFloat(a, b, v->x);
    ts_PushFloat(a, b, v->y);
    ts_PushFloat(a, b, v->z);
}
