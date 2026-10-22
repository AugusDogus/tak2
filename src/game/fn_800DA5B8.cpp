#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=3,0x92100000=0x92200000,0x92100004=3,0x92100018=0x92300000,0x9210001c=3,0x92100030=0x92000000,0x92100034=3,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x41200000,0x92200038=0,0x9220003c=0,0x92300034=0x40400000,0x92300038=0,0x9230003c=0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=2,0x92100000=0x92200000,0x92100004=4,0x92100018=0x92300000,0x9210001c=3,0x92000034=0,0x92000038=0,0x9200003c=0,0x92300034=0x42c80000,0x92300038=0,0x9230003c=0
// ppcdiff-run: --sane PPC_POKE=a1+8=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=2,0x92100000=0x92200000,0x92100004=3,0x92100018=0x92300000,0x9210001c=3
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a2=0x92000000,a3=3 PPC_POKE=a1+4=0x92100000,a1+8=2,0x92100000=0x92200000,0x92100004=3,0x92100018=0x92300000,0x9210001c=3
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_8035D364[];               // 4000
}
struct Entry { GP(char) obj; S32 kind; char pad[0x10]; };   // 0x18 bytes
struct EntryList { GP(Entry) items; S32 count; };
static inline float Dist2(const Vec3f& a, const Vec3f& b)
{
    Vec3f d = a - b;
    return (d * d).Ref().Sum();
}
// Equivalent (38%): the original hoists the stack temporaries' addresses and keeps kind/best in saved registers.
// Nearest other object of `kind` in the manager's list (+4) within sqrt(4000) units of self; 0 when none.
extern "C" char* fn_800DA5B8(char* mgr, char* self, S32 kind)
{
    EntryList* list = (EntryList*)(mgr + 4);
    char* best = 0;
    float bestD = lbl_8035D364[0];
    const Vec3f& sp = F(Vec3f, self, 0x34);
    for (S32 i = 0; i < list->count; i++) {
        Entry* e = &list->items[i];
        if (e->kind != kind) continue;
        if (e->obj == self) continue;
        if (!OGe(Dist2(F(Vec3f, e->obj, 0x34), sp), bestD)) {
            bestD = Dist2(F(Vec3f, e->obj, 0x34), sp);
            best = e->obj;
        }
    }
    return best;
}
