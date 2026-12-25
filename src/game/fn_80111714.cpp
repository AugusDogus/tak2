// ppcdiff: vfill=1 vstk=0
// ppcdiff-plain: off the original leaves stale stack pointers in r8 / r10, so the checkpoint stub would pre-fill the probe's output slot on one side only; the runs use PPC_ARGFILL=1
// ppcdiff-run: PPC_ARGFILL=1
// ppcdiff-run: PPC_ARGFILL=1 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_POKE=a1+0x62d0=0,a1+0x62d4=0,a1+0x62d8=0,a1+0x62dc=0,a1+0x62e0=0,a1+0x62e4=0,a1+0x62e8=0,a1+0x62ec=0,a1+0x62f0=0,a1+0x62f4=0,a1+0x62f8=0,a1+0x62fc=0,a1+0x6300=0,a1+0x6304=0,a1+0x6308=0,a1+0x630c=0,a1+0x6310=0,a1+0x6314=0,a1+0x6318=0,a1+0x631c=0
// ppcdiff-run: --sane PPC_ARGFILL=1
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_VZERO=1 PPC_POKE=a1+0x6194=0x41200000,a1+0x61a0=0x41200000,a1+0x61ac=0x41200000,a1+0x61b8=0x41200000,a1+0x61c4=0x41200000,a1+0x61d0=0x41200000,a1+0x61dc=0x41200000,a1+0x61e8=0x41200000,a1+0x61f4=0x41200000,a1+0x6200=0x41200000,a1+0x620c=0x41200000,a1+0x6218=0x41200000,a1+0x6224=0x41200000,a1+0x6230=0x41200000,a1+0x623c=0x41200000,a1+0x6248=0x41200000,a1+0x6254=0x41200000,a1+0x6260=0x41200000,a1+0x626c=0x41200000,a1+0x6278=0x41200000
// ppcdiff-run: --sane PPC_ARGFILL=1 PPC_VZERO=1 PPC_POKE=a1+0x6194=0x42c80000,a1+0x61a0=0x42c80000,a1+0x61ac=0x42c80000,a1+0x61b8=0x42c80000,a1+0x61c4=0x42c80000,a1+0x61d0=0x42c80000,a1+0x61dc=0x42c80000,a1+0x61e8=0x42c80000,a1+0x61f4=0x42c80000,a1+0x6200=0x42c80000,a1+0x620c=0x42c80000,a1+0x6218=0x42c80000,a1+0x6224=0x42c80000,a1+0x6230=0x42c80000,a1+0x623c=0x42c80000,a1+0x6248=0x42c80000,a1+0x6254=0x42c80000,a1+0x6260=0x42c80000,a1+0x626c=0x42c80000,a1+0x6278=0x42c80000
#include "port/types.h"
#include "math/vec.h"
struct Probe {
    char pad[4];
    virtual void V0();
    virtual void Get(F32* out);          // slot 1: ground height
};
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
struct Player {
    const Vec3f& Pos() const { return pos; }

    char p0[0x34]; Vec3f pos; char p40[0x3c4 - 0x40];
    GP(Probe) probe; char p3c8[0x6190 - 0x3c8];
    Vec3f spots[20]; F32 headings[20]; S32 used[20];
};
extern "C" {
void fn_80111894(Player*, Vec3f*, float);  // move the player to a checkpoint
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Returns the player to the nearest of its 20 remembered safe spots: 0 when none is set. A spot floating less
// than 50 above the ground is lowered onto it and the move repeated. Returns 1.
extern "C" int fn_80111714(Player* pl)
{
    int best = -1;
    float bestD = 3.39e+38f;
    for (int i = 0; i < 20; i++) {
        if (pl->used[i]) {
            float d = LenSq(pl->spots[i] - pl->Pos());
            if (!(d >= bestD)) {
                bestD = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        fn_80111894(pl, &pl->spots[best], pl->headings[best]);
        PORT_TEMP0(F32, ground);
        pl->probe->Get(&ground);
        if (!(Y(pl->spots[best]) <= ground) && !(Y(pl->spots[best]) - ground >= 50.0f)) {
            SetY(pl->spots[best], ground);
            fn_80111894(pl, &pl->spots[best], pl->headings[best]);
        }
        return 1;
    }
    return 0;
}
