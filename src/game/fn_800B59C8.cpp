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
#include "port/types.h"
#include "math/vec.h"
struct Creature { char p0[0x824]; S32 stance; };
extern "C" {
int fn_8023B99C(Creature*, const char*);     // bone index
Vec3f fn_8023BE98(Creature*, int);           // bone position
}
// Aim point of an enemy (p) by body type (p+0x824): the position of a type-specific bone (unknown types use bone
// 0xff), lowered by a type-specific amount.
extern "C" void fn_800B59C8(Creature* p, Vec3f* out)
{
    Vec3f ofs(0.0f, 0.0f, 0.0f);
    int bone = 0xff;
    switch (p->stance) {
    case 2:
    case 5:
    case 11:
        bone = fn_8023B99C(p, "head");
        break;
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        bone = fn_8023B99C(p, "main");
        break;
    case 0:
        bone = fn_8023B99C(p, "brow");
        break;
    }
    *out = fn_8023BE98(p, bone);
    switch (p->stance) {
    case 1: ofs.Set(0.0f, -0.75f, 0.0f); break;
    case 2: ofs.Set(0.0f, -0.25f, 0.0f); break;
    case 3: ofs.Set(0.0f, -0.25f, 0.0f); break;
    case 4: ofs.Set(0.0f, -0.5f, 0.0f); break;
    case 5: ofs.Set(0.0f, -0.25f, 0.0f); break;
    case 6: ofs.Set(0.0f, -0.5f, 0.0f); break;
    case 7: ofs.Set(0.0f, -0.5f, 0.0f); break;
    case 8: ofs.Set(0.0f, -0.25f, 0.0f); break;
    case 9: ofs.Set(0.0f, -0.75f, 0.0f); break;
    case 10: ofs.Set(0.0f, -0.5f, 0.0f); break;
    case 0:
    case 11: ofs.Set(0.0f, -0.125f, 0.0f); break;
    }
    *out += ofs;
}
