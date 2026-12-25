// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x15
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16,0x92000000=0x40400000,0x92000008=0x41000000
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16,0x92000000=0xc0400000,0x92000008=0x40800000
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16,0x92000000=0x3dcccccd,0x92000008=0x40c00000
// ppcdiff-run: --sane PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_VRET=0x92000000 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x16
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Level { char pad[4]; S32 id; };
struct Game { char pad[0x3a0]; GP(Level) level; };
extern "C" GP(Game) lbl_80404F64;
extern "C" void fn_8021428C(Vec3f* eye, Vec3f* at, Vec3f* up, void* out);   // in a1=3 a2=3 a3=3   look at a point with an up vector
struct Actor { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Centre(); };
struct Cam { char pad[0x10]; Vec3f eye; GP(Actor) target; };
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
// Camera mode aim at its target's centre. In level 0x16 the point is kept inside the arena: z between
// 5.8 and 7.4 and |x| at most 0.273 * (9.5 - z). Then the camera looks at it with the world up vector.
extern "C" void fn_80101FF0(Cam* c, void* out)
{
    PORT_TEMP(Vec3f, p)(*c->target->Centre());
    PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
    if (lbl_80404F64->level->id == 0x16) {
        if (!(Z(p) <= 7.4f)) SetZ(p, 7.4f);
        if (!(Z(p) >= 5.8f)) SetZ(p, 5.8f);
        if (!(p.x <= 0.0f)) {
            float lim = (9.5f - Z(p)) * 0.273f;
            if (!(p.x <= lim)) p.x = lim;
        }
        if (!(p.x >= 0.0f)) {
            float lim = (9.5f - Z(p)) * -0.273f;
            if (!(p.x >= lim)) p.x = lim;
        }
    }
    fn_8021428C(&c->eye, &p, &up, out);
}
