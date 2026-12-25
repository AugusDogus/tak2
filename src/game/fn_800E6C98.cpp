// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=0,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x25 PPC_ARGS=a4=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=1,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x25,0x92300000=0xc0000000 PPC_ARGS=a4=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=1,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x25,0x92300000=0x40000000 PPC_ARGS=a4=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=1,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x24
// ppcdiff-run: PPC_POKE=a1+0x2adc=2
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Pl {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS3(e)
    virtual int Hit(int a, int b, Vec3f* pos, int c, float f, float g, Vec3f* dir, int d, int e);
};
struct Level { S32 pad; S32 id; };
struct Globals {
    char pad[0x3a0]; GP(Level) level; char p3a4[0x3dc - 0x3a4]; GP(Pl) players[2]; U32 count;
    Pl* Get(unsigned i) { return i < count ? players[i] : 0; }
};
struct Cata {
    char p0[0x2adc]; U32 player; char p2ae0[0x2b1c - 0x2ae0];
    Vec3f launch;       // 0x2b1c
    Vec3f kick;         // 0x2b28
    Vec3f hitPos;       // 0x2b34
};
extern "C" GP(Globals) lbl_80404F64;
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; float l = Self(r).Length(); Self(r) *= 1.0f / l; return r; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// A hit on an object owned by player +0x2adc is forwarded to that player's virtual slot 35 (returns 1 without an
// owner). In level 0x25 the object first records a launch: velocity = unit(dir) * 1000 * 5 at +0x2b1c, a vertical
// kick of -+250000 by the sign of pos->x at +0x2b28 and the hit position at +0x2b34.
extern "C" int fn_800E6C98(Cata* s, int a, int b, Vec3f* pos, int c, float f, Vec3f* dir, float g, int d, int e)
{
    if (s->player <= 1) {
        if (lbl_80404F64->level->id == 0x25) {
            s->launch = Unit(*dir) * 1000.0f * 5.0f;
            if (pos->x < 0.0f) s->kick.Set(0.0f, 250000.0f, 0.0f); else s->kick.Set(0.0f, -250000.0f, 0.0f);
            s->hitPos = *pos;
        }
        return lbl_80404F64->Get(s->player)->Hit(a, b, pos, c, f, g, dir, d, e);
    }
    return 1;
}
