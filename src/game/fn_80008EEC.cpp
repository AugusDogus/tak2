#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0x40a00000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40400000,0x92700038=0,0x9270003c=0x40800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0x92700000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0x40a00000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40400000,0x92700038=0,0x9270003c=0x40800000
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000,fn_802ABAD4=0x92700000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0x40a00000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92700034=0x40400000,0x92700038=0,0x9270003c=0x40800000,0x92700034=0x3f800000 PPC_SEEDSTUB=1
#include "math/vec.h"
struct Actor {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(void) model;
};
struct Script { char p0[0xc8]; GP(Actor) self; };
extern "C" {
Actor* fn_802AB650(void*, void*);
Actor* fn_802ABAD4(void*, int, const char*);
void fn_802AB5A4(void*, void*, float);
}
// Script: point at a fixed distance from object arg0, away from its attachment (or from the
// caller), in the horizontal plane; returns x and z.
extern "C" void fn_80008EEC(Script* a, void* b) {
    Actor* o = fn_802AB650(a, b);
    Actor* self = a->self;
    Actor* att = fn_802ABAD4(o->model, 3, "pDeadTree");
    Vec3f dir;
    if (att) dir = o->pos - att->pos;
    else dir = self->pos - o->pos;
    Vec3f& v = dir;
    v.y = 0.0f;
    v.Normalize();
    dir *= 1.5f;
    dir += o->pos;
    fn_802AB5A4(a, b, dir.x);
    fn_802AB5A4(a, b, v.z);
}
