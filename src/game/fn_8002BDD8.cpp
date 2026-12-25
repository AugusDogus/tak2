#include "port/types.h"
#include "math/vec.h"
struct Obj {
    char pad0[0x34];
    Vec3f pos;                          // +0x34
    Mtx33 rot;                          // +0x40
};
struct Ctx { char pad0[0xc8]; GP(Obj) self; };
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
float sinf(float);     // sinf
extern F32 lbl_803D5278[];  // frame time
extern F32 lbl_80406F6C;    // 2 pi
}

// Script (x, y, z, -, phase): figure-eight hover of the caller around (x, y, z) in its own
// frame; advances the phase by 2*dt and pushes (1, phase).
extern "C" void Dummy__ProcessIdleMovement(Ctx* a, void* b) {
    Obj* self = a->self;
    Vec3f c;
    Vec3f off;
    Vec3f d;                            // never used, but has a stack slot in the original
    Vec3f* pc = &c;
    Vec3f* sp = &self->pos;
    c.x = ts_PopFloat(a, b);
    pc->y = ts_PopFloat(a, b);
    pc->z = ts_PopFloat(a, b);
    ts_PopInt(a, b);
    float ph = ts_PopFloat(a, b) + (lbl_803D5278[0] + lbl_803D5278[0]);
    c - *sp;                            // result dropped in the original too
    if (ph > lbl_80406F6C) ph -= lbl_80406F6C;
    off.x = 0.0f; off.y = 0.0f; off.z = 0.0f;
    off.x = sinf(ph) * 3.0f;
    off.y = sinf(ph + ph) * 1.5f;
    off = off * self->rot;
    off = off + c;
    *sp = off;
    ts_PushInt(a, b, 1);
    ts_PushFloat(a, b, ph);
}
