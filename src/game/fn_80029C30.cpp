#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);
int fn_80214620(void*, int);             // camera mode switch
char* CameraList_Find(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset

void fn_80207E18(char*);
}

// Script (object, value): object float +0x3a0, then fn_80207E18.
extern "C" void Simple__SetBoundingSphereRadius(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(float, o, 0x3a0) = ts_PopFloat(a, b);
    fn_80207E18(o);
}
