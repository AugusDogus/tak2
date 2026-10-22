#include "port/types.h"
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0x800,0x92200050=0
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=1
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x34=0x40000000,a1+0x3c=0x40400000,0x92300034=0x40000000,0x9230003c=0x40400000
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x34=0x40000000,a1+0x3c=0x40400000,0x92300034=0x40800000,0x9230003c=0x40400000,a1+0x2a4=0x41200000
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x34=0x40000000,a1+0x3c=0x40400000,0x92300034=0x3f800000,0x9230003c=0x40400000,a1+0x2a4=0xc1200000
// ppcdiff-run: --sane PPC_RET=fn_80118788=0x92300000 PPC_POKE=0x80404EDC=0x92100000,0x921054a0=0x92200000,0x9220004c=0,0x92200050=0,a1+0x2a4=0x44fa0000
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern GP(char) lbl_80404EDC;               // HUD / game state
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
char* fn_80118788(Vec3f*);               // in a1=3   nearest player
float fn_8018C24C(float, float);         // atan2
}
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
// Refresh a creature's view of its target: the nearest player (+0x908) and its position (+0x90c; replaced by the
// far point (5000, 0, 0) while the game state +0x54a0 has flag 0x800 or +0x50 set), the squared horizontal
// distance (+0x918), the heading to it (+0x91c), the turn still needed from the facing +0x2a4 (+0x920) and the
// target's current animation (+0x924).
extern "C" void fn_800B557C(char* s)
{
    PORT_TEMP0(Vec3f, me);
    float mx = F(F32, s, 0x34), mz = F(F32, s, 0x3c);
    me.x = mx; me.y = F(F32, s, 0x38); me.z = mz;
    char* t = fn_80118788(&me);
    F(GP(char), s, 0x908) = t;
    U32 x = F(U32, t, 0x34), y = F(U32, t, 0x38), z = F(U32, t, 0x3c);
    F(U32, s, 0x90c) = x; F(U32, s, 0x910) = y; F(U32, s, 0x914) = z;
    char* g = F(GP(char), lbl_80404EDC, 0x54a0);
    if ((F(U32, g, 0x4c) & 0x800) || F(S32, g, 0x50) != 0) {
        F(F32, s, 0x90c) = 5000.0f;
        F(F32, s, 0x914) = 0.0f;
        F(F32, s, 0x910) = 0.0f;
    }
    float dx = F(F32, s, 0x90c) - mx;
    float dz = F(F32, s, 0x914) - mz;
    F(F32, s, 0x918) = dx * dx + dz * dz;
    float h = Atan2(dx, dz);
    F(F32, s, 0x91c) = h;
    F(F32, s, 0x920) = Wrap(F(F32, s, 0x2a4) - h);
    F(S32, s, 0x924) = F(S16, F(GP(char), F(GP(char), F(GP(char), s, 0x908), 0x80), 0xf0), 0xa);
}
