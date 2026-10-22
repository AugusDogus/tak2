#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern const F32 lbl_80380478[]; extern const F32 lbl_8038047C[]; extern const F32 lbl_80380480[]; extern const F32 lbl_80380484[]; extern const F32 lbl_80380488[]; }
struct V { F32 x, y, z; };
extern "C" void fn_8023C810(char* o) {
    V* src = (V*)(o + 0xbc);
    V* dst = (V*)(o + 0xf4);
    *dst = *src;
    float d = F(float, o, 0xbc) * lbl_80380478[0] + F(float, o, 0xc0) * lbl_8038047C[0] + F(float, o, 0xc4) * lbl_80380480[0];
    float lim = F(float, o, 0xb4);
    if (!(d >= lim)) {
        // d < lim: normalise the copied vector by lim / d
        float s;
        if (__builtin_fabsf(d) < lbl_80380484[0]) s = lbl_80380488[0];
        else s = lim / d;
        F(float, o, 0xf4) = F(float, o, 0xf4) * s;
        F(float, o, 0xf8) = F(float, o, 0xf8) * s;
        F(float, o, 0xfc) = F(float, o, 0xfc) * s;
        d = F(float, o, 0xb4);
    }
    F(float, o, 0xcc) = d;
    F(int, o, 0x100) = 0;
    F(int, o, 0xd0) = 0;
}
