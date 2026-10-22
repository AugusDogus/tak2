#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a4=0
// ppcdiff-run: --sane PPC_ARGS=a4=1,a5=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a4=1,a5=0 PPC_AFTER=fn_80140F9C:a3+0=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a4=1,a5=1 PPC_AFTER=fn_80140F9C:a3+0=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a4=1,a5=1,f1=1.0 PPC_AFTER=fn_80140F9C:a3+0=0x41200000 PPC_POKE=a1+0=0x92000000,0x920003a4=0x3e000000,0x920003a8=0x3e000000,0x920003ac=0x3e000000
// ppcdiff-run: --sane PPC_ARGS=a4=1,a5=1,f1=0.05 PPC_AFTER=fn_80140F9C:a3+0=0x41200000 PPC_POKE=a1+0=0x92000000,0x920003a4=0x3e000000,0x920003a8=0x3e000000,0x920003ac=0x3e000000
// ppcdiff-run: --sane PPC_ARGS=a4=1,a5=1,f1=-3.0 PPC_AFTER=fn_80140F9C:a3+0=0x41200000 PPC_POKE=a1+0=0x92000000,0x920003a4=0x41000000,0x920003a8=0x3e000000,0x920003ac=0x3e000000
// ppcdiff-run: --sane PPC_ARGS=a4=1,a5=1,f1=0.5 PPC_AFTER=fn_80140F9C:a3+0=0x41200000 PPC_POKE=a1+0=0x92000000,0x920003a4=0x40000000,0x920003a8=0x3e000000,0x920003ac=0x3e000000
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
void fn_80140F9C(char*, int, F32*, F32*);   // out a3=1 a4=1
float fn_8018CF54(float);                // sqrt
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Adjusts the two movement gains (*a, *b) of the player state (s; owner at +0) on a slippery surface (only when
// enabled and the surface value of +0x2860 is at least 5). A sharp turn (by `turn` radians): *a becomes
// *a * 0.55 * (1 + min(speed * 0.2222, 1)), *b = 1.1, the pending value +0x28d0 is cleared and the speed target
// +0x27f8 is +0x28ac times 0.45 (slower than 1 and turning over 10 degrees) or 1 - 0.7 * min(|turn| / 125 deg, 1)^2.
// Otherwise both gains are scaled by 0.9.
extern "C" void fn_8013C708(char* s, F32* a, F32* b, int enabled, int sharp, float turn)
{
    if (enabled == 0) return;
    PORT_TEMP0(F32, grip);
    PORT_TEMP0(F32, other);
    fn_80140F9C(s + 0x128, F(S32, s, 0x2860), &grip, &other);
    if (OLt(grip, 5.0f)) return;
    F32* v = (F32*)(F(GP(char), s, 0) + 0x3a4);
    float speed = fn_8018CF54(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (sharp != 0) {
        *a = *a * 0.55f;
        float k = speed * 0.2222222238779068f;
        *b = 1.1f;
        if (!OLe(k, 1.0f)) k = 1.0f;
        *a = *a * (k + 1.0f);
        float at = Fabs(turn);
        float f;
        if (!OGe(speed, 1.0f) && !OLe(at, lbl_80406F88 * 10.0f)) {
            f = 0.45f;
        } else {
            float q = at / (lbl_80406F88 * 125.0f);
            if (!OLe(q, 1.0f)) q = 1.0f;
            f = 1.0f - q * q * 0.7f;
        }
        F(S32, s, 0x28d0) = 0;
        F(F32, s, 0x27f8) = F(F32, s, 0x28ac) * f;
    } else {
        *a = *a * 0.9f;
        *b = *b * 0.9f;
    }
}
