#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

}
struct Mover {
    char pad[0x14];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float At(Vec3f p);   // vtable +0x20
};
extern "C" float CPath_GetLength(Mover*);

// Script (object, x, y, z): object->At(p) / CPath_GetLength(object).
extern "C" void Path__TFromPoint(char* a, void* b) {
    Mover* o = (Mover*)ts_PopInt(a, b);
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    float t = o->At(p);
    ts_PushFloat(a, b, t / CPath_GetLength(o));
}
