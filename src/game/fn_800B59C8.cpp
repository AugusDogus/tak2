// ppcdiff-run: PPC_POKE=a1+0x824=0
// ppcdiff-run: PPC_POKE=a1+0x824=1
// ppcdiff-run: PPC_POKE=a1+0x824=2
// ppcdiff-run: PPC_POKE=a1+0x824=3
// ppcdiff-run: PPC_POKE=a1+0x824=4
// ppcdiff-run: PPC_POKE=a1+0x824=5
// ppcdiff-run: PPC_POKE=a1+0x824=6
// ppcdiff-run: PPC_POKE=a1+0x824=7
// ppcdiff-run: PPC_POKE=a1+0x824=8
// ppcdiff-run: PPC_POKE=a1+0x824=9
// ppcdiff-run: PPC_POKE=a1+0x824=10
// ppcdiff-run: PPC_POKE=a1+0x824=11
// ppcdiff-run: PPC_POKE=a1+0x824=12
// ppcdiff-run: PPC_POKE=a1+0x824=0xffffffff
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8034B96C[];              // "head"
extern char lbl_8034BA74[];              // bone name of the upright body types
extern char lbl_8035BB3C[];              // bone name of body type 0
int fn_8023B99C(char*, const char*);     // bone index
void fn_8023BE98(Vec3f* out, void*, int);       // out a1=3   (bone position)
}
// Aim point of an enemy (p) by body type (p+0x824): the position of a type-specific bone (unknown types use bone
// 0xff), lowered by a type-specific amount.
extern "C" void fn_800B59C8(char* p, Vec3f* out)
{
    volatile float ox = 0.0f, oz = 0.0f;
    float oy = 0.0f;
    int bone = 0xff;
    switch (F(S32, p, 0x824)) {
    case 2:
    case 5:
    case 11:
        bone = fn_8023B99C(p, lbl_8034B96C);
        break;
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        bone = fn_8023B99C(p, lbl_8034BA74);
        break;
    case 0:
        bone = fn_8023B99C(p, lbl_8035BB3C);
        break;
    default:
        break;
    }
    PORT_TEMP0(Vec3f, v);
    fn_8023BE98(&v, p, bone);
    F(U32, out, 0) = F(U32, &v, 0);
    F(U32, out, 4) = F(U32, &v, 4);
    F(U32, out, 8) = F(U32, &v, 8);
    switch (F(S32, p, 0x824)) {
    case 1:
    case 9:
        oy = -0.75f;
        break;
    case 2:
    case 3:
    case 5:
    case 8:
        oy = -0.25f;
        break;
    case 4:
    case 6:
    case 7:
    case 10:
        oy = -0.5f;
        break;
    case 0:
    case 11:
        oy = -0.125f;
        break;
    default:
        break;
    }
    float x = out->x + ox, z = out->z + oz, y = out->y + oy;
    out->z = z;
    out->x = x;
    out->y = y;
}
