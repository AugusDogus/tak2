// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_ARGS=f1=-100.0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Creature {
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;
    char p64[0x27c - 0x64];
    Vec3f center, offset;
    char p294[0xa9c - 0x294];
    Vec3f half;
    F32 height;
    const Mtx33& Rot() const { return rot; }
 void Update() { center = offset * rot + pos; }
};
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
extern "C" void fn_80205134(Creature*, float, float, float);   // set the collision extents
// Sets the hit box of the creature (s): half extents e (ignored when zero), kept in +0xa9c with the centre height
// h in +0xaa8 and passed to the body. Unless h is -100 the local centre (0, h, 0) goes to +0x288 and its world
// position (through the matrix +0x40 and the position +0x34) to +0x27c.
extern "C" void fn_800D7C30(Creature* s, Vec3f* e, float h)
{
    Vec3f c;
    ZeroVec(c); SetY(c, h);
    if (e->Length() <= 0.0f) return;
    s->half = *e;
    s->height = h;
    fn_80205134(s, e->x, e->y, e->z);
    if (h == -100.0f) return;
    s->offset = c;
    s->Update();
}
