// ppcdiff-run: --sane PPC_POKE=a3+0x30=0
// ppcdiff-run: --sane PPC_POKE=a3+0x30=1
// ppcdiff-run: --sane PPC_POKE=a3+0x30=2
// ppcdiff-run: --sane PPC_POKE=a3+0x30=3
// ppcdiff-run: --sane PPC_POKE=a3+0x30=4
// ppcdiff-run: --sane PPC_POKE=a3+0x30=5
// ppcdiff-run: --sane PPC_POKE=a3+0x30=6
// ppcdiff-run: --sane PPC_POKE=a3+0x30=7 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a3+0x30=2
// ppcdiff-plain: off with a random mode the original returns uninitialised stack (its default case sets nothing; ours returns zero)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
// Emission direction of a water effect source (src: orientation matrix pointer +8, mode +0x30): none (0), one of
// the matrix rows (1..3) or its negated first / second row (4 and 6 / 5). Written to out and returned. (For other
// modes the original leaves the result uninitialised; this returns zero.)
extern "C" Vec3f* fn_803089D0(Vec3f* out, void* unused, char* src)
{
    Vec3f v;
    v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
    F32* m = F(GP(F32), src, 8);
    switch (F(S32, src, 0x30)) {
    case 0: break;
    case 1: v.x = m[0]; v.y = m[1]; v.z = m[2]; break;
    case 2: v.x = m[3]; v.y = m[4]; v.z = m[5]; break;
    case 3: v.x = m[6]; v.y = m[7]; v.z = m[8]; break;
    case 5: v.x = -m[3]; v.y = -m[4]; v.z = -m[5]; break;
    case 4:
    case 6: v.x = -m[0]; v.y = -m[1]; v.z = -m[2]; break;
    default: break;
    }
    out->y = v.y;
    out->x = v.x;
    out->z = v.z;
    return out;
}
