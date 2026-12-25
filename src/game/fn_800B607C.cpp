// ppcdiff-run: --sane PPC_POKE=a1+0x874=0
// ppcdiff-run: --sane PPC_POKE=a1+0x874=1,a1+0xa80=0
// ppcdiff-run: --sane PPC_POKE=a1+0x874=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x874=1
#include "port/types.h"
#include "math/vec.h"
struct Slot { char p0[8]; F32 time; };
struct Creature {
    char p0[0x34]; Vec3f pos; Mtx33 rot;
    char p64[0x874 - 0x64]; S32 carried;
    char p878[0xa78 - 0x878]; GP(Slot) slot;
    char pa7c[4]; GP(void) tether;
};
extern "C" {
void fn_800D2EEC(Creature*, const char*, Vec3f*, Vec3f*);   // launch a projectile
int fn_8023B99C(Creature*, const char*);     // bone index
Vec3f fn_8023BE98(Creature*, int);           // bone position
int fn_80287308(void* p);
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // spawn effect
}
static inline void SetYZ(Vec3f& v, float y, float z) { v.x = 0.0f; v.y = y; v.z = z; }
// Drops what the creature (s) carries (+0x874): the carried thing is launched from the hand bone with the local
// velocity (1, 5, -0.5) turned by the creature's matrix (+0x40), its slot's timer (+0xa78 -> +8) is set to "never",
// a puff is spawned at the creature and the tether (+0xa80) released.
extern "C" void fn_800B607C(Creature* s)
{
    if (s->carried == 0) return;
    Vec3f v, hand;
    hand = fn_8023BE98(s, fn_8023B99C(s, "shield"));
    SetYZ(v, 5.0f, -0.5f);
    v.x = 1.0f;
    v = v * s->rot;
    fn_800D2EEC(s, "TikimenGrunt_Shield", &hand, &v);
    s->slot->time = 3.38999991291338e+38f;
    fn_8028D774("rhino_hit", &s->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (s->tether != 0) fn_80287308(s->tether);
    s->carried = 0;
}
