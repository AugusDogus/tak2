#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
void ts_PushFloat(void*, void*, float);
extern F32 lbl_803472A0[], lbl_803472A4[];
}

// Script (object): push the point half a second ahead of the object along its heading at its
// current speed.
extern "C" void Nightmare__SrlacGetAvatarTarget(char* a, void* b) {
    char* o = (char*)ts_PopInt(a, b);
    Vec3f v(lbl_803472A0[0], lbl_803472A0[0], lbl_803472A4[0]);
    Vec3f* pv = &v;
    v = *pv * F(Vec3f, o, 0x64).Length();
    v = *pv * F(Mtx33, o, 0x40);
    v = *pv + F(Vec3f, o, 0x34);
    ts_PushFloat(a, b, v.x);
    ts_PushFloat(a, b, pv->y);
    ts_PushFloat(a, b, pv->z);
}
