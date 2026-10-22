// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x368=0
// ppcdiff-run: --sane PPC_POKE=a1+0x368=1
// ppcdiff-run: PPC_POKE=a1+0x368=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
struct Probe { char pad[4]; VS8(a) VS1(b) virtual void Refresh(); };   // slot 9
static inline void ToWorld(char* s, int from, int to)
{
    F32* m = (F32*)(s + 0x40);
    float vx = F(F32, s, from), vy = F(F32, s, from + 4), vz = F(F32, s, from + 8);
    float rx = vz * m[6] + (vx * m[0] + vy * m[3]) + F(F32, s, 0x34);
    float ry = vz * m[7] + (vx * m[1] + vy * m[4]) + F(F32, s, 0x38);
    float rz = vz * m[8] + (vx * m[2] + vy * m[5]) + F(F32, s, 0x3c);
    F(F32, s, to) = rx;
    F(F32, s, to + 8) = rz;
    F(F32, s, to + 4) = ry;
}
// While the player's (s) grab probe is enabled (+0x368): refreshes the probe (+0x408, virtual 9) and brings its
// two local points (+0x334, +0x358) to world space (matrix +0x40, position +0x34) in +0x340 / +0x34c.
extern "C" void fn_80112500(char* s)
{
    if (F(S32, s, 0x368) == 0) return;
    F(GP(Probe), s, 0x408)->Refresh();
    ToWorld(s, 0x334, 0x340);
    ToWorld(s, 0x358, 0x34c);
}
