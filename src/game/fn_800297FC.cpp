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

// Script (object): push the object's model position (+0x80 -> +0x50).
extern "C" void Actor__GetColSpherePos(char* a, void* b) {
    Vec3f p = F(Vec3f, F(char*, ts_PopActor(a, b, 0), 0x80), 0x50);
    Vec3f* pp = &p;
    ts_PushFloat(a, b, p.x);
    ts_PushFloat(a, b, pp->y);
    ts_PushFloat(a, b, pp->z);
}
