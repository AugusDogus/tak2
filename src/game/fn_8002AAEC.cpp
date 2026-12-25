#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
char* CameraList_Find(void*, int);           // camera mode object by id

extern F32 lbl_803473A8[];
int fn_801B6534(void*, Vec3f*, Vec3f*, Vec3f*, int, int, float);
}

// Script (object, tx, ty, tz, vy): launch the object at (tx, ty, tz) with initial vertical speed
// vy (+0x64 velocity); push the flight time (+0x538 + 0x2c).
extern "C" void DreamTower__BallisticToTarget(char* a, void* b) {
    Vec3f t;
    Vec3f* pt = &t;
    char* o = ts_PopActor(a, b, 0);
    char* bal = o + 0x538;
    t.x = ts_PopFloat(a, b);
    pt->y = ts_PopFloat(a, b);
    pt->z = ts_PopFloat(a, b);
    float vy = ts_PopFloat(a, b);
    Vec3f* v = &F(Vec3f, o, 0x64);
    v->Set(lbl_803473A8[0], vy, lbl_803473A8[0]);
    fn_801B6534(bal, &F(Vec3f, o, 0x34), pt, v, 0, 0, F(float, o, 0x534));
    ts_PushFloat(a, b, F(float, bal, 0x2c));
}
