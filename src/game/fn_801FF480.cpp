#include "port/types.h"
static inline float Up(float c, float s, float t) { float v = c + s; if (v > t) return t; return v; }
static inline float Dn(float c, float s, float t) { float v = c - s; if (v < t) return t; return v; }
// Moves the value (+0x2c) toward the target (+0x28) at the rate (+0x30) over dt; returns the new value.
extern "C" float fn_801FF480(char* o, float dt)
{
    if (PORT_F(S32, o, 0x8c)) return PORT_F(F32, o, 0x28);
    float rate = PORT_F(F32, o, 0x30);
    if (__builtin_fabsf(rate) < 1e-7f) return PORT_F(F32, o, 0x2c);
    float tgt = PORT_F(F32, o, 0x28);
    float step = rate * dt;
    float cur = PORT_F(F32, o, 0x2c);
    if (tgt > 0.0f) {
        if (cur < tgt) cur = Up(cur, step, tgt);
        else if (cur > tgt) cur = Dn(cur, step, tgt);
    } else {
        if (cur > tgt) cur = Dn(cur, step, tgt);
        else if (cur < tgt) cur = tgt;
    }
    return cur;
}
