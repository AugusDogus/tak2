// ppcdiff-run: --sane PPC_POKE=a1+0x6390=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0x3f490fdb
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0x3f800000,0x9220003c=0x3f000000,0x92210034=0,0x92210038=0,0x9221003c=0x3f000000,0x9200036c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x40000000,0x92200038=0,0x9220003c=0x3f000000,0x92210034=0x3f000000,0x92210038=0,0x9221003c=0,0x9200036c=0x40490fdb
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0,0x92200038=0,0x9220003c=0,0x92210034=0xbf000000,0x92210038=0,0x9221003c=0,0x9200036c=0xbfc90fdb
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0x44fa0000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0x41200000,0x92210034=0x3f000000,0x92210038=0,0x9221003c=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0,0x92000034=0,0x92000038=0,0x9200003c=0,0x92200034=0x3f000000,0x92200038=0,0x9220003c=0x3f000000,0x9200036c=0xc1200000,0x922101fc=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803C5E7C=0,0x803C5E80=0,0x92006390=4,0x9200637c=2,0x92006378=0x92100000,0x92100000=0x92200000,0x92100004=0x92210000,0x922001fc=0xba,0x922101fc=0xba,0x92200000=0,0x92210000=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92006390=4,0x9200637c=0
// ppcdiff-plain: off the nearby-object count is random; the runs build a two-object list
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_803C5E7C[];               // class id / mask
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern const F32 lbl_80406F88;           // degrees to radians
float fn_8018C24C(float, float);         // atan2
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (OLe(x, 0.0f)) return -lbl_80406F68 * 0.5f;
        return lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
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
// With flag 4 of +0x6390 set, find among the player's nearby objects (+0x6378, count +0x637c) one of class
// lbl_803C5E7C and type 0xba that is within 0.25 in height, within 1 horizontally and within 45 degrees of the
// player's facing (+0x36c). Returns it or 0.
extern "C" char* fn_8015C2BC(char* pl)
{
    if (!(F(U32, pl, 0x6390) & 4)) return 0;
    S32 n = F(S32, pl, 0x637c);
    for (S32 i = 0; i < n; i++) {
        char* o = F(GP(char), F(GP(char), pl, 0x6378), i * 4);
        if ((F(S32, o, 0) & lbl_803C5E7C[1]) != lbl_803C5E7C[0]) continue;
        if (F(S32, o, 0x1fc) != 0xba) continue;
        float dx = F(F32, o, 0x34) - F(F32, pl, 0x34);
        float dy = F(F32, o, 0x38) - F(F32, pl, 0x38);
        float dz = F(F32, o, 0x3c) - F(F32, pl, 0x3c);
        if (OGt(Fabs(dy), 0.25f)) continue;
        if (OGt(dx * dx + dz * dz, 1.0f)) continue;
        float a = Wrap(F(F32, pl, 0x36c) - Atan2(dx, dz));
        if (OLe(Fabs(a), lbl_80406F88 * 45.0f)) return o;
    }
    return 0;
}
