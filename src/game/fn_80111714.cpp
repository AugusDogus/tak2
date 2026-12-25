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
