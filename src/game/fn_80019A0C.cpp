#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8011167C(void*, Vec3f, float);
}

// Script (object, Vec3f* p, f): fn_8011167C(object, *p, f).
extern "C" void Avatar__SetSpawnPoint(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    Vec3f* v = (Vec3f*)ts_PopInt(a, b);
    float f = ts_PopFloat(a, b);
    Vec3f p;
    Vec3f* pp = &p;
    p.x = v->x;
    pp->y = v->y;
    pp->z = v->z;
    fn_8011167C(o, p, f);
}
