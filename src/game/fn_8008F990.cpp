// ppcdiff-run: --sane PPC_ARGS=a2=0
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0x92000000,0x92000000=0x92100000,0x92100008=3,0x9210000c=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a2=3 PPC_POKE=a1+0xa0=0 PPC_RETF=fn_801CDFCC=0.7
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0 PPC_RETF=fn_801CDFCC=0.2
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0
#include "port/types.h"
#include "math/vec.h"
struct PathNode { char pad0[0x28]; Vec3f pos; };
struct Path { char pad0[8]; S32 count; GP(PathNode) nodes; PathNode& At(int i) const { return nodes[i]; } PathNode& Last() const { return At(count - 1); } };
struct PathRef { GP(Path) path; };
struct Actor {
    char pad0[0x34]; Vec3f pos; char pad40[0x60]; GP(PathRef) path; char pada4[0x364]; S32 id;
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
void fn_8009BF00(Vec3f*, const Vec3f&, int, int, float);   // drop a pickup
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
}
static inline Vec3f& Self(Vec3f& v) { return v; }
// Moves a coordinate 0.5..1.5 to the side given by sign.
static inline float Scatter(const F32& c, float sign) { float v = c; return v + fn_801CDFCC(&lbl_80405F88, 0.5f, 1.5f) * sign; }
static inline float ScatterV(float v, float sign) { return v + fn_801CDFCC(&lbl_80405F88, 0.5f, 1.5f) * sign; }

// Drops n pickups (random kind, launch velocity vel, owner word +0x408, timer 10) from the actor (s): at the last
// point of its path (+0xa0) when it has one, else scattered 0.5..1.5 off its position on x and z (each with a
// 50% chance of going negative; as written the positive side adds nothing) and one unit below it.
extern "C" void fn_8008F990(Actor* s, int n, const Vec3f& vel)
{
    for (int i = 0; i < n; i++) {
        Vec3f p;
        if (s->path != 0) {
            p = s->path->path->Last().pos;
        } else {
            float sign = 0.0f;
            if (!(fn_801CDFCC(&lbl_80405F88, 0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            float x = Scatter(s->pos.x, sign);
            Self(p).x = x;
            if (!(fn_801CDFCC(&lbl_80405F88, 0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            Self(p).z = ScatterV(s->Pos().z, sign);
            Self(p).y = s->Pos().y - 1.0f;
        }
        fn_8009BF00(&p, vel, s->id, -1, 10.0f);
    }
}
