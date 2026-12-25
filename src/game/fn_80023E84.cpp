#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad0[0x34]; Vec3f pos; };
struct Ctx { char pad0[0xc8]; GP(Obj) self; };
struct Game {
    char pad0[0x3dc];
    GP(Obj) players[2];                 // +0x3dc
    U32 count;                          // +0x3e4
};
extern "C" {
extern GP(Game) gWorld;
float ts_PopFloat(void*, void*);
void fn_8010F39C(Obj*, Vec3f*, float);
}
static inline Obj* Player0() {
    Game* g = gWorld;
    return g->count ? g->players[0] : 0;
}
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
static inline void AddXZ(Vec3f& p, const Vec3f& d) {
    p.x += d.x;
    p.z += d.z;
}

// Script (range, speed): when the player is within sqrt(range) of the caller, push the player
// away horizontally by speed.
extern "C" void TVillage__ThrowAvatar(Ctx* a, void* b) {
    float range = ts_PopFloat(a, b);
    float speed = ts_PopFloat(a, b);
    Obj* self = a->self;
    Obj* p = Player0();
    Vec3f pos = p->pos;
    Vec3f d0 = p->pos - self->pos;
    if (LenSq(d0) < range) {
        Vec3f d = p->pos - self->pos;
        d.Normalize();
        d *= speed;
        AddXZ(pos, d);
        fn_8010F39C(p, &pos, 0.5f);
    }
}
