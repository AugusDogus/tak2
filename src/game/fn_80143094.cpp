// ppcdiff-run: --sane PPC_POKE=a1+0xa8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a8=0,0x9200007c=0x92100000,0x92100478=0,0x92000064=0x00020000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a8=0,0x9200007c=0x92100000,0x92100478=0x3c888889,0x92000064=0x00020000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xa8=0
#include "port/types.h"
#include "math/vec.h"
struct Point { char p0[0x28]; Vec3f pos; };                                  // 0x34 bytes
struct Seg { S32 f0; U32 flags; char p8[0x10]; Vec3f start; Vec3f vel; char p30[0x24]; F32 invLen; char p58[0x14]; };   // 0x6c bytes
struct Path {
    char p0[8]; S32 n; GP(Point) pts; char p10[0x2c]; GP(Seg) segs; char p40[0x2c]; F32 step;
    // Velocity along segment i: the stored one when the time step is unusable.
    Vec3f Vel(int i)
    {
        if (IsZero(step, 1.0f)) return segs[i].vel;
        float inv = 1.0f / step;
        return (pts[i].pos - segs[i].start).Ref() * inv;
    }
};
struct Owner { char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; };
struct Vehicle { char p0[0x40c]; Path path; Vec3f Vel(int i) { return path.Vel(i); } };
struct Follower { GP(Owner) o; char p4[0x60]; S16 seg; char p66[0x12]; S32 f78; GP(Vehicle) veh; char p80[0x28]; S32 held; };
extern "C" void fn_801435F0(Follower*);
// Velocity of the path follower's owner (s; owner at +0): nothing but +0x78 cleared while held (+0xa8). Otherwise
// the follower is advanced and the owner's velocity (+0x64) becomes the velocity of its path segment.
extern "C" void fn_80143094(Follower* s)
{
    if (s->held != 0) {
        s->f78 = 0;
        return;
    }
    fn_801435F0(s);
    s->o->vel = s->veh->Vel(s->seg);
}
