#include "port/types.h"
#include "math/vec.h"
struct Obj {
    char pad0[0x34];
    Vec3f pos;                          // +0x34
    Mtx33 rot;                          // +0x40
};
struct Ctx { char pad0[0xc8]; GP(Obj) self; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
float fn_8018D424(float);     // sinf
extern F32 lbl_803D5278[];  // frame time
extern F32 lbl_80406F6C;    // 2 pi
}

// Script (x, y, z, -, phase): figure-eight hover of the caller around (x, y, z) in its own
// frame; advances the phase by 2*dt and pushes (1, phase).
extern "C" void fn_8002BDD8(Ctx* a, void* b) {
    Obj* self = a->self;
    Vec3f c;
    Vec3f off;
    Vec3f d;                            // never used, but has a stack slot in the original
    Vec3f* pc = &c;
    Vec3f* sp = &self->pos;
    c.x = fn_802AB6B8(a, b);
    pc->y = fn_802AB6B8(a, b);
    pc->z = fn_802AB6B8(a, b);
    fn_802AB650(a, b);
    float ph = fn_802AB6B8(a, b) + (lbl_803D5278[0] + lbl_803D5278[0]);
    c - *sp;                            // result dropped in the original too
    if (ph > lbl_80406F6C) ph -= lbl_80406F6C;
    off.x = 0.0f; off.y = 0.0f; off.z = 0.0f;
    off.x = fn_8018D424(ph) * 3.0f;
    off.y = fn_8018D424(ph + ph) * 1.5f;
    off = off * self->rot;
    off = off + c;
    *sp = off;
    fn_802AB564(a, b, 1);
    fn_802AB5A4(a, b, ph);
}
