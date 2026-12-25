// ppcdiff: vfill=0 vstk=3
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0
// ppcdiff-run: --sane PPC_VRET=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_VRET=0x92000000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Rot33 : Mtx33 {
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct View { char pad[0x4c]; Rot33 rot; };
extern "C" GP(View) lbl_8040572C;        // current view
extern "C" F32 lbl_80405710;             // marker distance ahead of the camera
struct Actor { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Centre(); };
struct Node { char pad[0xc]; VS5(a) virtual void Place(Vec3f* p); };
struct Marker : Node { GP(Actor) target; F32 height; };
static inline void AddY(Vec3f& v, float k) { v.y += k; }
// Places a marker at its target's centre pushed lbl_80405710 along the camera's forward axis and raised by
// its height.
extern "C" void fn_80101A68(Marker* s)
{
    Actor* target = s->target;
    if (target) {
        PORT_TEMP0(Vec3f, p);
        p = lbl_8040572C->rot.Fwd();
        p *= lbl_80405710;
        p += *target->Centre();
        AddY(p, s->height);
        s->Place(&p);
    }
}
