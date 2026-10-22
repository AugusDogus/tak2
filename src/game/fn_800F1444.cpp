// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x40000000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0x3f800001
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0xbf800000
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
void fn_8029F1D4(int);                                                       // select the quad texture set
void fn_800F0B7C(char* h, char* e, Vec3f* verts, Vec2f* uvs);                // out a3=12 a4=8   (frame quad)
void fn_8029F578(int, int, int, int, Vec3f*, Vec2f*, int);                  // in a5=12 a6=8   set a sprite quad
void fn_8029F8BC(void*, int);                                                // quad alpha
}
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// Equivalent (88.9% native, register allocation of the difference / step); literal pool 0x8035E328-0x8035E334 is private.
// HUD meter animation: the shown value (+0x20) moves towards the target (+0x24) by at most 0.1 per step; the frame
// quad (+0x28) is rebuilt and the three quads are opaque for a positive target, otherwise frame hidden and the
// others half transparent.
extern "C" void fn_800F1444(char* h)
{
    fn_8029F1D4(F(S32, h, 0));
    float d = F(F32, h, 0x24) - F(F32, h, 0x20);
    if (!OLt(Fabs(d), 1e-7f)) {
        float step = Fabs(d);
        if (!OGe(0.1f, step)) step = 0.1f;
        if (!OLt(d, 0.0f)) F(F32, h, 0x20) = F(F32, h, 0x20) + step;
        else F(F32, h, 0x20) = F(F32, h, 0x20) - step;
        Vec3f verts[4];
        Vec2f uvs[4];
        fn_800F0B7C(h, h + 4, verts, uvs);
        fn_8029F578(F(S32, h, 0x28), 0x8000, 0x2000, 0x408, verts, uvs, 0);
        if (!OLe(F(F32, h, 0x24), 0.0f)) {
            fn_8029F8BC(F(GP(void), h, 0x28), 0xff);
            fn_8029F8BC(F(GP(void), h, 0x2c), 0xff);
            fn_8029F8BC(F(GP(void), h, 0x30), 0xff);
        } else {
            fn_8029F8BC(F(GP(void), h, 0x28), 0);
            fn_8029F8BC(F(GP(void), h, 0x2c), 0x7f);
            fn_8029F8BC(F(GP(void), h, 0x30), 0x7f);
        }
    }
}
