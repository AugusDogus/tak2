// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a3=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x254=0x7f000000
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x250=0x7f000000,a1+0x220=0,a1+0x224=0,a1+0x228=0,a1+0x238=0x3f800000,a1+0x23c=0,a1+0x240=0,a2+0=0xbf800000,a2+4=0x3f000000,a2+8=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x250=0,a1+0x220=0,a1+0x224=0,a1+0x228=0,a1+0x238=0x3f800000,a1+0x23c=0,a1+0x240=0,a2+0=0xbf800000,a2+4=0x3f000000,a2+8=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x238=0x3f800000,a1+0x23c=0x40000000,a1+0x240=0x40400000,a2+0=0x3f800000,a2+4=0x40000000,a2+8=0x40400000
#include "port/types.h"
#include "math/vec.h"

struct Query {
    U8 pad0[0xb8];
    S32 owner;                      // +0xb8
    U8 padbc[0x220 - 0xbc];
    Vec3f pos;                      // +0x220
    Vec3f delta;                    // +0x22c  pos - nearest
    Vec3f nearest;                  // +0x238
    Vec3f second;                   // +0x244  offset of the second point from the nearest
    F32 secondDist;                 // +0x250
    F32 nearestDist;                // +0x254
    S32 state;                      // +0x258
};

static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& a) { return (a * a).Ref().Sum(); }
static inline bool Equal(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

// Candidate point for a follower's obstacle bookkeeping. First pass (second == 0): keeps the point nearest to the
// origin. Second pass: among points lying behind the origin as seen from that nearest point (dot <= 0) keeps the one
// closest to the mirrored position and marks the state 9.
extern "C" void fn_800FA334(Query* s, const Vec3f* p, int second)
{
    if (second != 0) {
        if (Equal(*p, s->nearest)) return;
        Vec3f u, w;
        u = s->nearest - s->pos;
        w = *p - s->pos;
        if (Dot(u, w) > 0.0f) return;
        float d = LenSq(u - w);
        s->state = 9;
        if (!(d >= s->secondDist)) {
            s->secondDist = d;
            s->second = *p - s->nearest;
        }
    } else {
        Vec3f d = s->pos - *p;
        float dd = LenSq(d);
        if (!(dd >= s->nearestDist)) {
            s->delta = d;
            s->nearestDist = dd;
            s->nearest = *p;
        }
    }
}
