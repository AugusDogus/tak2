// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x803C6098=0x92600000,0x803C609C=4,0x92600000=0x92500000,0x92600004=0x92510000,0x92600008=0x92520000,0x9260000c=0x92530000,0x92500034=0,0x92500038=0,0x9250003c=0,0x925109a4=0,0x92510034=0x3f800000,0x92510038=0,0x9251003c=0,0x925209a4=1,0x92520034=0x40a00000,0x92520038=0,0x9252003c=0,0x925309a4=1,0x92530034=0x40000000,0x92530038=0,0x9253003c=0,0x80405FA8=0x447a0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x803C6098=0x92600000,0x803C609C=4,0x92600000=0x92500000,0x92600004=0x92510000,0x92600008=0x92520000,0x9260000c=0x92530000,0x92500034=0,0x92500038=0,0x9250003c=0,0x925109a4=0,0x92510034=0x3f800000,0x92510038=0,0x9251003c=0,0x925209a4=1,0x92520034=0x40a00000,0x92520038=0,0x9252003c=0,0x925309a4=1,0x92530034=0x40000000,0x92530038=0,0x9253003c=0,0x80405FA8=0x447a0000,0x80405FA8=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x803C6098=0x92600000,0x803C609C=4,0x92600000=0x92500000,0x92600004=0x92510000,0x92600008=0x92520000,0x9260000c=0x92530000,0x92500034=0,0x92500038=0,0x9250003c=0,0x925109a4=0,0x92510034=0x3f800000,0x92510038=0,0x9251003c=0,0x925209a4=1,0x92520034=0x40a00000,0x92520038=0,0x9252003c=0,0x925309a4=1,0x92530034=0x40000000,0x92530038=0,0x9253003c=0,0x80405FA8=0x447a0000,0x925309a4=0,0x925209a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x803C6098=0x92600000,0x803C609C=4,0x92600000=0x92500000,0x92600004=0x92510000,0x92600008=0x92520000,0x9260000c=0x92530000,0x92500034=0,0x92500038=0,0x9250003c=0,0x925109a4=0,0x92510034=0x3f800000,0x92510038=0,0x9251003c=0,0x925209a4=1,0x92520034=0x40a00000,0x92520038=0,0x9252003c=0,0x925309a4=1,0x92530034=0x40000000,0x92530038=0,0x9253003c=0,0x80405FA8=0x447a0000,0x803C609C=0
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
extern "C" F32 lbl_80405FA8;
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Nearest other active swarm; its squared distance and offset are returned through best and out.
extern "C" Swarm* fn_800E0E20(Swarm* p, F32* best, Vec3f* out)
{
    *best = lbl_80405FA8;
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
