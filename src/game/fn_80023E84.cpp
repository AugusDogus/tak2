#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92500034=0x3f800000,0x92500038=0,0x9250003c=0,a1+0xc8=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=10.0/2.0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92500034=0x3f800000,0x92500038=0,0x9250003c=0,a1+0xc8=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0.5/2.0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003e4=1,0x924003dc=0x92500000,0x92500034=0x3f800000,0x92500038=0,0x9250003c=0,a1+0xc8=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0,0x924003e4=0 PPC_RETFSEQ=fn_802AB6B8=10.0/2.0
#include "math/vec.h"
struct Obj { char pad0[0x34]; Vec3f pos; };
struct Ctx { char pad0[0xc8]; GP(Obj) self; };
struct Game {
    char pad0[0x3dc];
    GP(Obj) players[2];                 // +0x3dc
    U32 count;                          // +0x3e4
};
extern "C" {
extern GP(Game) lbl_80404F64;
float fn_802AB6B8(void*, void*);
void fn_8010F39C(Obj*, Vec3f*, float);
}
static inline Obj* Player0() {
    Game* g = lbl_80404F64;
    return g->count ? g->players[0] : 0;
}
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
static inline void AddXZ(Vec3f& p, const Vec3f& d) {
    p.x += d.x;
    p.z += d.z;
}

// Script (range, speed): when the player is within sqrt(range) of the caller, push the player
// away horizontally by speed.
extern "C" void fn_80023E84(Ctx* a, void* b) {
    float range = fn_802AB6B8(a, b);
    float speed = fn_802AB6B8(a, b);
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
