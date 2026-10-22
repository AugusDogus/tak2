#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x926000a8=0x92700000 PPC_RETF=fn_800F647C=10.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=0x1a,0x926000a8=0 PPC_RETF=fn_800F647C=-100.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=7 PPC_RETF=fn_800F647C=10.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x9200036c=0x40400000 PPC_RETF=fn_800F647C=0.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x9200036c=0x44fa0000 PPC_RETF=fn_800F647C=400.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x9200036c=0xc1200000 PPC_RETF=fn_800F647C=-400.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0,0x92400000=0x92600000
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern const F32 lbl_80406F88;           // degrees to radians
extern const F32 lbl_80406F8C;           // radians to degrees
void fn_800F647C(void*, F32*, float, float);   // in a1=3 out a2=1   (heading in degrees from a point to (x, z))
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // in a2=3
}
struct Player {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS5(f)
    virtual int Hit(int a, int kind, Vec3f* pos, int c, float f, int d, float g, int e, int h);   // 45
};
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
// An angle outside +-1000 (or NaN) counts as 0; the rest is wrapped into [-pi, pi].
static inline float Wrap(float a)
{
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    if (!OGe(a, -lbl_80406F68)) {
        do a += lbl_80406F6C; while (OLt(a, -lbl_80406F68));
    }
    if (!OLe(a, lbl_80406F68)) {
        do a -= lbl_80406F6C; while (OGt(a, lbl_80406F68));
    }
    return a;
}
// Hit filter of a player with the block flag (0x10000 of its model's +0x104): a hit of kind 6 or 0x1a coming from
// within 160 degrees of the facing is blocked: the hit is marked (+0xc = 1), the attacker's block effect (+0xa8)
// spawned at the hit position, and 0 returned. Everything else goes to the hit virtual (slot 45).
extern "C" int fn_80114A08(char* pl, int a, char* hit, Vec3f* pos, int c, float f, int d, float g, int e, int h)
{
    if (F(U32, F(GP(char), pl, 0x80), 0x104) & 0x10000) {
        PORT_TEMP0(F32, ang);
        fn_800F647C(pl + 0x34, &ang, pos->x, pos->z);
        float face = Wrap(F(F32, pl, 0x36c));
        float deg = Wrap(ang * lbl_80406F88 - face) * lbl_80406F8C;
        if (!OGt(Fabs(deg), 160.0f)) {
            char* obj = F(GP(char), hit, 0);
            S32 kind = F(S32, obj, 0);
            if (kind == 6 || kind == 0x1a) {
                F(S32, hit, 0xc) = 1;
                char* fx = F(GP(char), obj, 0xa8);
                if (fx != 0) fn_8028D774(fx, pos, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
                return 0;
            }
        }
    }
    return ((Player*)pl)->Hit(a, F(S32, F(GP(char), hit, 0), 0), pos, c, f, d, g, e, h);
}
