// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x15
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16,0x92000000=0x40400000,0x92000008=0x41000000
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16,0x92000000=0xc0400000,0x92000008=0x40800000
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16,0x92000000=0x3dcccccd,0x92000008=0x40c00000
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char* lbl_80404F64;
void fn_8021428C(void*, Vec3f*, Vec3f*, void*);   // in a2=3 a3=3   look at a point with an up vector
}
struct Actor { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Centre(); };
// Camera mode aim at its target's (+0x1c) centre. In level 0x16 the point is kept inside the arena: z between
// 5.8 and 7.4 and |x| at most 0.273 * (9.5 - z). Then the camera (+0x10) looks at it with the world up vector.
extern "C" void fn_80101FF0(char* c, void* out)
{
    Vec3f p = *((Actor*)F(GP(char), c, 0x1c))->Centre();
    Vec3f up;
    up.x = 0.0f; up.y = 1.0f; up.z = 0.0f;
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x16) {
        if (!OLe(p.z, 7.4f)) p.z = 7.4f;
        if (!OGe(p.z, 5.8f)) p.z = 5.8f;
        if (!OLe(p.x, 0.0f)) {
            float lim = (9.5f - p.z) * 0.273f;
            if (!OLe(p.x, lim)) p.x = lim;
        }
        if (!OGe(p.x, 0.0f)) {
            float lim = (9.5f - p.z) * -0.273f;
            if (!OGe(p.x, lim)) p.x = lim;
        }
    }
    fn_8021428C(c + 0x10, &p, &up, out);
}
