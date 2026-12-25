#include "port/types.h"
#include "math/vec.h"
struct Owner { char p0[0x34]; Vec3f pos; Mtx33 rot; };
struct Point { char p0[0x28]; Vec3f pos; };
struct Path { char p0[0x414]; S32 n; GP(Point) pts; const Vec3f& Pos(int i) { return pts[i].pos; } };
extern "C" int fn_802005CC(Path*, Vec3f*, Vec3f*, F32*, float);   // nearest path segment
struct Follower {
    GP(Owner) o; char p4[0x18]; Vec3f probe; F32 radius; char p2c[0x38]; S16 seg; S32 cur; char p6c[4]; F32 dist; char p74[4]; GP(Path) path;
    char p7c[0x44]; S32 last;
};
// Attaches the follower (s; owner at +0) to a path at the point nearest to its probe (offset +0x1c turned by the
// owner's matrix, plus the owner's position; search radius +0x28). A hit on the last segment beyond the allowed
// one (+0xc0) is moved back to that segment's end. Stores the segment (+0x64, +0x68), the path (+0x78) and the
// distance along the segment (+0x70); returns 0 when no segment was found.
extern "C" int fn_801444E0(Follower* s, Path* path)
{
    PORT_TEMP(Vec3f, p)(s->probe * s->o->rot + s->o->pos);
    PORT_TEMP0(Vec3f, near);
    PORT_TEMP0(F32, frac);
    int seg = fn_802005CC(path, &p, &near, &frac, s->radius);
    if (seg == path->n - 1 && seg > s->last) {
        seg = s->last;
        frac = 1.0f;
    }
    if (seg == 0) return 0;
    s->seg = seg;
    s->path = path;
    float len = (path->Pos(s->seg) - path->Pos(s->seg - 1)).Length();
    s->dist = frac * len;
    s->cur = s->seg;
    return 1;
}
