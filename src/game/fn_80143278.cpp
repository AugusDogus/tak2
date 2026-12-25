// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x00010000,0x9200007c=0x92100000,0x92100414=4,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.0 PPC_POKE=0x920000a0=0x00010000,0x920000a4=0x41200000,0x9200007c=0x92100000,0x92100414=6,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.0 PPC_POKE=0x920000a0=0x00010000,0x920000a4=0x40000000,0x9200007c=0x92100000,0x92100414=9,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.0 PPC_POKE=0x920000a0=0x00030000,0x920000a4=0x42c80000,0x9200007c=0x92100000,0x92100414=4,0x92100418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x00020000,0x9200007c=0x92100000,0x92100414=5,0x92100418=0x92200000 PPC_CMPVALS=1
// ppcdiff-plain: off the path index and point count are random (long loops)
#include "port/types.h"
#include "math/vec.h"
struct Point { char p0[0x28]; Vec3f pos; };                                  // 0x34 bytes
struct Path {
    char p0[8]; S32 n; GP(Point) pts;
    int Count() { return n; }
    const Vec3f& Pos(int i) const { return pts[i].pos; }
};
struct Vehicle { char p0[0x40c]; Path path; };
struct Follower {
    char p0[0x64]; S16 seg; char p66[0xa]; F32 dist; char p74[8]; GP(Vehicle) veh; char p80[0x1c];
    F32 speed; S16 seg0; char pa2[2]; F32 dist0; S32 held;
};
// Places a path follower (s) at its start (segment +0xa0, distance +0xa4) moved back by t * speed (+0x9c): the
// distance (+0x70) is carried over the following segments (+0x64) of the path (+0x7c: count +0x414, 0x34-byte
// points +0x418 with the position at +0x28) while it exceeds the segment length; at the end of the path the
// start is restored and +0xa8 is set.
extern "C" void fn_80143278(Follower* s, float t)
{
    s->seg = s->seg0;
    s->dist = s->dist0 - s->speed * t;
    float len = (s->veh->path.Pos(s->seg) - s->veh->path.Pos(s->seg - 1)).Ref().Length();
    while (s->dist > len) {
        if (s->seg >= s->veh->path.Count() - 1) {
            s->held = 1;
            s->seg = s->seg0;
            s->dist = s->dist0;
            return;
        }
        s->dist -= len;
        s->seg++;
        len = (s->veh->path.Pos(s->seg) - s->veh->path.Pos(s->seg - 1)).Ref().Length();
    }
}
