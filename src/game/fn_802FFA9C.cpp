#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" {
extern const F32 lbl_8038AC88[];
extern const F32 lbl_8038AC8C[];
float fn_8018CF54(float);
float fn_8018D25C(float);
}
struct P { F32 x, y, z; };
struct O {
    char pad[0xf0]; P p[3]; char pad1[0x114 - 0x114 + 0];
};
extern "C" float fn_802FFA9C(char* o, float unused, float x, float y)
{
    float a = *(F32*)(o + 0x114);
    float b = *(F32*)(o + 0x118);
    float c = *(F32*)(o + 0x11c);
    float s1 = a + b;
    float lim = *(F32*)(o + 0x154) - (s1 + c);
    float K = lbl_8038AC8C[0];
    float acc = lbl_8038AC88[0];
    for (int i = 0; i < 3; i++) {
        float px = *(F32*)(o + 0xf0 + i * 12);
        float py = *(F32*)(o + 0xf4 + i * 12);
        float v = *(F32*)(o + 0xf8 + i * 12);
        if (v < lim)
            continue;
        float d = *(F32*)(o + 0x154) - v;
        float w;
        if (!(d >= *(F32*)(o + 0x114)))
            w = d / *(F32*)(o + 0x114);
        else if (!(d >= s1))
            w = lbl_8038AC8C[0];
        else
            w = K - (d - s1) / *(F32*)(o + 0x11c);
        float dist = fn_8018CF54((y - py) * (y - py) + (x - px) * (x - px));
        float t = (dist - *(F32*)(o + 0x120) * d + *(F32*)(o + 0x128)) * (lbl_8038AC8C[0] / *(F32*)(o + 0x124));
        if (t < lbl_8038AC88[0])
            continue;
        if (t > *(F32*)(o + 0x130))
            continue;
        float u = t * (lbl_8038AC8C[0] / *(F32*)(o + 0x130));
        u = u + u - lbl_8038AC8C[0];
        u = lbl_8038AC8C[0] - __builtin_fabsf(u);
        float cs = fn_8018D25C(t + *(F32*)(o + 0x134));
        acc = w * (cs * u * *(F32*)(o + 0x12c)) + acc;
    }
    return acc;
}
