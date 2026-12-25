// ppcdiff-run: --sane PPC_POKE=a3+0x30=0
// ppcdiff-run: --sane PPC_POKE=a3+0x30=1
// ppcdiff-run: --sane PPC_POKE=a3+0x30=2
// ppcdiff-run: --sane PPC_POKE=a3+0x30=3
// ppcdiff-run: --sane PPC_POKE=a3+0x30=4
// ppcdiff-run: --sane PPC_POKE=a3+0x30=5
// ppcdiff-run: --sane PPC_POKE=a3+0x30=6
// ppcdiff-run: --sane PPC_POKE=a3+0x30=7 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a3+0x30=2
// ppcdiff-plain: off with a random mode the original returns uninitialised stack (its default case sets nothing)
#include "port/types.h"
#include "math/vec.h"
struct Source { char p0[8]; GP(Mtx33) rot; char pc[0x24]; S32 mode; };
static inline void SetRow(Vec3f& v, const Mtx33& M, int i) { v.Set(M.m[i * 3], M.m[i * 3 + 1], M.m[i * 3 + 2]); }
static inline void Negate(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
// Emission direction of a water effect source: none, one of the rows of its matrix, or a negated first or second row.
extern "C" Vec3f fn_803089D0(void* self, Source* src)
{
    Vec3f v;
    switch (src->mode) {
    case 0: v.Set(0.0f, 0.0f, 0.0f); break;
    case 1: SetRow(v, *src->rot, 0); break;
    case 2: SetRow(v, *src->rot, 1); break;
    case 3: SetRow(v, *src->rot, 2); break;
    case 5: SetRow(v, *src->rot, 1); Negate(v); break;
    case 4:
    case 6: SetRow(v, *src->rot, 0); Negate(v); break;
    }
    return v;
}
