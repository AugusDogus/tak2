// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0,f3=3.0,f4=4.0
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0,f3=3.0,f4=-100.0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_80205134(char*, float, float, float);   // set the collision extents
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    char p1[0x27c - 0x64];
    Vec3f headPos;          // +0x27c
    Vec3f headOffset;       // +0x288
    char p2[0xa9c - 0x294];
    Vec3f extents;          // +0xa9c
    F32 height;             // +0xaa8
    void SetHead(const Vec3f& v) { headPos = v; }
};
// Sets the creature's collision extents and its height; unless the height is the -100 "unset" value, the local
// offset (0, height, 0) and its world position are stored as well.
extern "C" void fn_800D7AF4(Creature* o, float x, float y, float z, float h)
{
    Vec3f up(0.0f, h, 0.0f);
    o->extents.Set(x, y, z);
    o->height = h;
    fn_80205134((char*)o, x, y, z);
    if (h != -100.0f) {
        o->headOffset = up;
        o->SetHead(o->headOffset * o->rot + o->pos);
    }
}
