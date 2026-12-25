// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x368=0
// ppcdiff-run: --sane PPC_POKE=a1+0x368=1
// ppcdiff-run: PPC_POKE=a1+0x368=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Probe { char pad[4]; VS8(a) VS1(b) virtual void Refresh(); };   // slot 9
struct Player {
    char p0[0x34];
    Vec3f pos;            // +0x34
    Mtx33 rot;            // +0x40
    char p64[0x334 - 0x64];
    Vec3f localA;         // +0x334
    Vec3f worldA;         // +0x340
    Vec3f worldB;         // +0x34c
    Vec3f localB;         // +0x358
    char p364[4];
    S32 probing;          // +0x368
    char p36c[0x408 - 0x36c];
    GP(Probe) probe;      // +0x408
};
// While the player's (s) grab probe is enabled (+0x368): refreshes the probe (+0x408, virtual 9) and brings its
// two local points (+0x334, +0x358) to world space (matrix +0x40, position +0x34) in +0x340 / +0x34c.
extern "C" void fn_80112500(Player* s)
{
    if (s->probing) {
        s->probe->Refresh();
        s->worldA = s->localA * s->rot + s->pos;
        s->worldB = s->localB * s->rot + s->pos;
    }
}
