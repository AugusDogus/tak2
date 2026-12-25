#include "port/types.h"
#include "math/vec.h"
struct Swarm {
    char p0[0x34];
    Vec3f pos;            // 0x34
    const Vec3f& Pos() const { return pos; }
    char p40[0x9a4 - 0x40];
    S32 active;           // 0x9a4
};
struct Vec { GP(Swarm) v[1]; GP(Swarm)& operator[](int i) { return v[i]; } };
struct List { GP(Vec) data; S32 count, cap, grow, clearOnFree, f14; Swarm* operator[](int i) { return (*data)[i]; } };
extern "C" List lbl_803C6098;            // live instances
extern "C" F32 kFloatMax;
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Nearest other active swarm; its squared distance and offset are returned through best and out.
extern "C" Swarm* fn_800E0E20(Swarm* p, F32* best, Vec3f* out)
{
    *best = kFloatMax;
    Swarm* r = 0;
    for (int i = 0; i < lbl_803C6098.count; i++) {
        Swarm* o = lbl_803C6098[i];
        if (o == p || !o->active) continue;
        Vec3f d = p->Pos() - o->Pos();
        float l = LenSq(d);
        if (!(l >= *best)) {
            *best = l;
            r = lbl_803C6098[i];
            *out = d;
        }
    }
    return r;
}
