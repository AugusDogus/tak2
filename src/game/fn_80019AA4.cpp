#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8011167C(void*, Vec3f, float);
}

// Script (x, y, z, f, object): fn_8011167C(object, (x, y, z), f).
extern "C" void Avatar__SetSpawnPointPos(char* a, void* b) {
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    float f = ts_PopFloat(a, b);
    char* o = ts_PopActor(a, b, 0);
    fn_8011167C(o, *pp, f);
}
