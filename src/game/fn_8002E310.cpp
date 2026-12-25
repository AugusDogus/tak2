#include "port/types.h"
#include "math/vec.h"
struct Obj;
struct Shot {
    char pad0[0x19c];
    F32 scale;                          // +0x19c
    F32 invScale;                       // +0x1a0
    char pad1a4[0x3dc - 0x1a4];
    GP(Obj) target;                     // +0x3dc
    void SetScale(float s) { scale = s; invScale = 1.0f / s; }
};
struct Slot { GP(void) def; };
extern "C" {
float ts_PopFloat(void*, void*);
Obj* ts_PopActor(void*, void*, int);
void fn_800939A8(Obj*, int);
Slot* fn_800939CC(Obj*, int);
Shot* fn_80080810(void*, Mtx33*, Vec3f*, Vec3f*, Vec3f*, Obj*, Slot*, int, Obj*);  // fire projectile
}

// Script (object, x, y, z): spawn the object's effect 0x66 at (x, y, z) with identity
// orientation and an upward (0, k, 0) vector.
extern "C" void Tlaloc__FireGroundLightning(char* a, void* b) {
    Vec3f pos;
    Mtx33 M;
    Vec3f v0;
    Vec3f up;
    Vec3f* pu = &up;
    Obj* o = ts_PopActor(a, b, 0);
    Obj* target = 0;
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    M.m[0] = 1.0f; M.m[1] = 0.0f; M.m[2] = 0.0f;
    M.m[3] = 0.0f; M.m[4] = 1.0f; M.m[5] = 0.0f;
    M.m[6] = 0.0f; M.m[7] = 0.0f; M.m[8] = 1.0f;
    v0.x = 0.0f; v0.y = 0.0f; v0.z = 0.0f;
    pu->x = 0.0f; pu->y = 13.0f; pu->z = 0.0f;
    fn_800939A8(o, 0x66);
    Slot* s = fn_800939CC(o, 0x66);
    void* def = s->def;
    pos.Set(x, y, z);
    Shot* p = fn_80080810(def, &M, &pos, pu, &v0, o, s, 0, target);
    if (p) {
        p->target = target;
        p->SetScale(0.1f);
    }
}
