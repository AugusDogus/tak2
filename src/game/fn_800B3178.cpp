// ppcdiff-run: --sane PPC_POKE=a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x200,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x100,a2+0x824=5,0x803C5E8C=0x100,0x803C5E90=0xff00
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x100,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00 PPC_RET=fn_802C1648=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a2+0=0x100,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00 PPC_RET=fn_802C1648=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92100000 PPC_POKE=0x92000824=6,a2+0=0x100,a2+0x824=6,0x803C5E8C=0x100,0x803C5E90=0xff00,0x92100018=0x92000000 PPC_RET=fn_802C1648=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern U32 lbl_803C5E8C[2];              // class id / mask
extern S32 lbl_80407084, lbl_80407094;   // contact results (ignore / handled)
int fn_801E8038(char* o, char* other, char* ctx);   // default contact handling
int fn_802C1648(char*, Vec3f*, Vec3f*);   // out a2=3 a3=3   contact point and normal
void fn_802C217C(void*, Vec3f*, Vec3f*, float*, float*);  // in a2=3 a3=3 out a4=1 a5=1
}
// Contact filter of the creature (s) against `other` for the contact ctx: two shelled creatures of the same class
// (stance 6 both) do not collide normally - they are nudged apart by 0.001 along the contact normal (flipped when
// s is the contact's first body, +0x18) and the "handled" result is returned ("ignore" when the contact has no
// point). Everything else goes to the default handler.
extern "C" int fn_800B3178(char* s, char* other, char* ctx)
{
    if (F(S32, s, 0x824) == 6 && (F(U32, other, 0) & lbl_803C5E8C[1]) == lbl_803C5E8C[0] && F(S32, other, 0x824) == 6) {
        PORT_TEMP0(Vec3f, p);
        PORT_TEMP0(Vec3f, n);
        PORT_TEMP0(F32, a);
        PORT_TEMP0(F32, b);
        if (fn_802C1648(ctx, &p, &n) == 0) return lbl_80407084;
        fn_802C217C(ctx, &p, &n, &a, &b);
        if (s == F(GP(char), ctx, 0x18)) {
            n.x = -n.x; n.y = -n.y; n.z = -n.z;
        }
        float dx = n.x * 0.001f, dy = n.y * 0.001f, dz = n.z * 0.001f;
        float x = F(F32, s, 0x34) + dx, y = F(F32, s, 0x38) + dy, z = F(F32, s, 0x3c) + dz;
        F(F32, s, 0x34) = x;
        F(F32, s, 0x3c) = z;
        F(F32, s, 0x38) = y;
        return lbl_80407094;
    }
    return fn_801E8038(s, other, ctx);
}
