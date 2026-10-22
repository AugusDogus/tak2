// ppcdiff-run: --sane PPC_ARGS=f1=1.0 PPC_POKE=a1+0xce0=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0 PPC_POKE=a1+0xce0=0x3f000000 PPC_RETF=fn_801CDFCC=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=1.0 PPC_POKE=a1+0xce0=0x41200000
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_80405F88[4];             // RNG
extern char lbl_80365A60[];              // sound name
float fn_8018CF54(float);                // sqrt
int fn_801C0AA8(const char*, Vec3f*, Vec3f*, int, float, float);   // in a2=3 a3=3   positioned sound with a direction
float fn_801CDFCC(S32* seed, float lo, float hi);
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// Ambient fly-by sound of the ride (s; *s = player): a timer (+0xce0) counts down by dt; when it runs out it is
// re-armed to 60..120, a point within +-30 around (0..30 above) the player is picked (+0xce4) together with a random
// unit direction (+0xcf0), and the sound is started there.
extern "C" void fn_8016F6CC(char* s, float dt)
{
    float t = F(F32, s, 0xce0) - dt;
    F(F32, s, 0xce0) = t;
    if (OGt(t, 0.0f)) return;
    F(F32, s, 0xce0) = fn_801CDFCC((S32*)lbl_80405F88, 60.0f, 120.0f);
    float x = F(F32, F(GP(char), s, 0), 0x34);
    x = x + fn_801CDFCC((S32*)lbl_80405F88, -30.0f, 30.0f);
    float y = F(F32, F(GP(char), s, 0), 0x38);
    y = y + fn_801CDFCC((S32*)lbl_80405F88, 0.0f, 30.0f);
    float z = F(F32, F(GP(char), s, 0), 0x3c);
    z = z + fn_801CDFCC((S32*)lbl_80405F88, -30.0f, 30.0f);
    F(F32, s, 0xce4) = x;
    F(F32, s, 0xce8) = y;
    F(F32, s, 0xcec) = z;
    float a = fn_801CDFCC((S32*)lbl_80405F88, -1.0f, 1.0f);
    float b = fn_801CDFCC((S32*)lbl_80405F88, -1.0f, 1.0f);
    float c = fn_801CDFCC((S32*)lbl_80405F88, -1.0f, 1.0f);
    F(F32, s, 0xcf0) = a;
    F(F32, s, 0xcf4) = b;
    F(F32, s, 0xcf8) = c;
    float len = fn_8018CF54(a * a + b * b + c * c);
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        F(F32, s, 0xcf8) = c * inv;
        F(F32, s, 0xcf4) = b * inv;
        F(F32, s, 0xcf0) = a * inv;
    }
    fn_801C0AA8(lbl_80365A60, (Vec3f*)(s + 0xce4), (Vec3f*)(s + 0xcf0), 0, 1.0f, 0.0f);
}
