#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
extern S32 gShadows;
extern GP(char) gActorMgr;              // object list
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* fn_800E1B18(void* mem, int, int, int, int, int, void*, Vec3f* pos, float, int);  // object ctor
void Cast__AddProtagonist(void* list, void* obj);  // add object
}
struct ObjMem { char data[0x2c0c]; };

// Script (x, y, z, f): create an object (0x2c0c bytes) at (x, y, z), add it to the object list,
// set its +0x88 flag; returns it.
extern "C" void Catapult__Create(char* a, void* b) {
    PORT_TEMP0(Vec3f, p);   // passed by address to the object ctor: guest memory
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    float f = ts_PopFloat(a, b);
    char* o = fn_800E1B18(PORT_NEW(ObjMem), 0, 0, 0, gShadows, F(int, gWorld, 0x1be8),
                          (char*)gWorld + 0x20, pp, f, -1);
    Cast__AddProtagonist(gActorMgr, o);
    F(int, o, 0x88) = 1;
    ts_PushInt(a, b, (int)PORT_ADDR(o));
}
