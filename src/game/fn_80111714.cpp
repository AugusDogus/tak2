// ppcdiff: vfill=1 vstk=0
// ppcdiff-plain: off the original leaves stale stack pointers in r8 / r10, so the checkpoint stub would pre-fill the probe's output slot on one side only; the runs use PPC_ARGFILL=1
// ppcdiff-run: PPC_ARGFILL=1
// ppcdiff-run: PPC_ARGFILL=1 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_POKE=a1+0x62d0=0,a1+0x62d4=0,a1+0x62d8=0,a1+0x62dc=0,a1+0x62e0=0,a1+0x62e4=0,a1+0x62e8=0,a1+0x62ec=0,a1+0x62f0=0,a1+0x62f4=0,a1+0x62f8=0,a1+0x62fc=0,a1+0x6300=0,a1+0x6304=0,a1+0x6308=0,a1+0x630c=0,a1+0x6310=0,a1+0x6314=0,a1+0x6318=0,a1+0x631c=0
// ppcdiff-run: --sane PPC_ARGFILL=1
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_VZERO=1 PPC_POKE=a1+0x6194=0x41200000,a1+0x61a0=0x41200000,a1+0x61ac=0x41200000,a1+0x61b8=0x41200000,a1+0x61c4=0x41200000,a1+0x61d0=0x41200000,a1+0x61dc=0x41200000,a1+0x61e8=0x41200000,a1+0x61f4=0x41200000,a1+0x6200=0x41200000,a1+0x620c=0x41200000,a1+0x6218=0x41200000,a1+0x6224=0x41200000,a1+0x6230=0x41200000,a1+0x623c=0x41200000,a1+0x6248=0x41200000,a1+0x6254=0x41200000,a1+0x6260=0x41200000,a1+0x626c=0x41200000,a1+0x6278=0x41200000
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_VZERO=1 PPC_POKE=a1+0x6194=0x42c80000,a1+0x61a0=0x42c80000,a1+0x61ac=0x42c80000,a1+0x61b8=0x42c80000,a1+0x61c4=0x42c80000,a1+0x61d0=0x42c80000,a1+0x61dc=0x42c80000,a1+0x61e8=0x42c80000,a1+0x61f4=0x42c80000,a1+0x6200=0x42c80000,a1+0x620c=0x42c80000,a1+0x6218=0x42c80000,a1+0x6224=0x42c80000,a1+0x6230=0x42c80000,a1+0x623c=0x42c80000,a1+0x6248=0x42c80000,a1+0x6254=0x42c80000,a1+0x6260=0x42c80000,a1+0x626c=0x42c80000,a1+0x6278=0x42c80000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
void fn_80111894(char*, Vec3f*, float);  // in a2=3   move the player to a checkpoint
}
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
// Returns the player (pl) to the nearest of its 20 remembered safe spots (positions +0x6190, headings +0x6280,
// used flags +0x62d0): 0 when none is set. A spot floating less than 50 above the ground (probe +0x3c4) is
// lowered onto it and the move repeated. Returns 1.
extern "C" int fn_80111714(char* pl)
{
    S32 best = -1;
    float bestD = 3.38999991291338e+38f;
    for (S32 i = 0; i < 20; i++) {
        if (F(S32, pl, 0x62d0 + i * 4) == 0) continue;
        F32* p = (F32*)(pl + 0x6190 + i * 0xc);
        float dx = p[0] - F(F32, pl, 0x34), dy = p[1] - F(F32, pl, 0x38), dz = p[2] - F(F32, pl, 0x3c);
        PORT_TEMP0(Vec3f, sq);   // the original squares into a stack vector, then adds (no fused multiply-add)
        sq.x = dx * dx; sq.y = dy * dy; sq.z = dz * dz;
        float d2 = (sq.x + sq.y) + sq.z;
        if (!OGe(d2, bestD)) {
            bestD = d2;
            best = i;
        }
    }
    if (best < 0) return 0;
    Vec3f* spot = (Vec3f*)(pl + 0x6190 + best * 0xc);
    fn_80111894(pl, spot, F(F32, pl, 0x6280 + best * 4));
    PORT_TEMP0(F32, ground);
    F(GP(Probe), pl, 0x3c4)->Get(&ground);
    float y = spot->y;
    if (!OLe(y, ground) && !OGe(y - ground, 50.0f)) {
        spot->y = ground;
        fn_80111894(pl, spot, F(F32, pl, 0x6280 + best * 4));
    }
    return 1;
}
