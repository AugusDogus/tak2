#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
extern F32 lbl_803D5278[];  // frame time
float sinf(float);     // sinf

}

// Script (object, speed, strafe): move the caller in its own frame: forward at speed, sideways
// at strafe * dt, and down toward the object when above it; speed ramps up by 0.45 per call
// until 5. Pushes the new speed.
extern "C" void Dummy__ProcessSwoop(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float t = ts_PopFloat(a, b);
    int speed = ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f* sp = &F(Vec3f, self, 0x34);
    Vec3f v(0.0f, 0.0f, t);
    Vec3f* pv = &v;
    if (F(float, o, 0x38) < sp->y) pv->y = (F(float, o, 0x38) - sp->y) * 1.5f;
    float dt = lbl_803D5278[0];
    v.x = (float)speed * dt + v.x;
    v = *pv * F(Mtx33, self, 0x40);
    *sp = *sp + *pv * dt;
    if (t < 5.0f) t += 0.45f;
    ts_PushFloat(a, b, t);
}
