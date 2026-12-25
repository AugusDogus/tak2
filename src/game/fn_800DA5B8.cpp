// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=3,0x92100000=0x92200000,0x92100004=3,0x92100018=0x92300000,0x9210001c=3,0x92100030=0x92000000,0x92100034=3,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x41200000,0x92200038=0,0x9220003c=0,0x92300034=0x40400000,0x92300038=0,0x9230003c=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=2,0x92100000=0x92200000,0x92100004=4,0x92100018=0x92300000,0x9210001c=3,0x92000034=0,0x92000038=0,0x9200003c=0,0x92300034=0x42c80000,0x92300038=0,0x9230003c=0
// ppcdiff-run: --sane PPC_POKE=a1+8=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=2,0x92100000=0x92200000,0x92100004=3,0x92100018=0x92300000,0x9210001c=3
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=2,0x92100000=0x92200000,0x92100004=3,0x92100018=0x92300000,0x9210001c=3
#include "port/types.h"
#include "math/vec.h"
struct Actor { char p0[0x34]; Vec3f pos; const Vec3f& Pos() const { return pos; } };
struct Entry { GP(Actor) obj; S32 kind; S32 w[4]; };   // 0x18
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    int Count() const { return count; }
    T& operator[](int i) { return data[i]; }
};
struct Group { S32 id; Array<Entry> members; };
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Nearest other member of `kind` within sqrt(4000) units of self; 0 when none.
extern "C" Actor* fn_800DA5B8(Group* g, Actor* self, int kind)
{
    Actor* best = 0;
    float bestD = 4000.0f;
    for (int i = 0; i < g->members.Count(); i++) {
        if (g->members[i].kind == kind && g->members[i].obj != self) {
            if (!(LenSq(g->members[i].obj->pos - self->Pos()) >= bestD)) {
                bestD = LenSq(g->members[i].obj->pos - self->Pos());
                best = g->members[i].obj;
            }
        }
    }
    return best;
}
