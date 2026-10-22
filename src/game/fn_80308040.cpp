// ppcdiff-run: --sane PPC_ARGS=a2=1,a3=2 PPC_POKE=a1+0x94=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0,a3=0 PPC_POKE=a1+0x94=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a2=1,a3=1 PPC_POKE=a1+0x94=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const float lbl_8038B654[];   // 0.75
extern const float lbl_8038B658[];   // 0
extern const float lbl_8038B65C[];   // 1
}
// Specular highlight of a water cell (ix, iz) of the grid at +0x90 (+0x94 cells per row, 0xe0 bytes each): the
// view direction (+0x54 of v) is reflected about the cell normal (+8), weighted by the cell's highlight vector
// (+0xc4) and summed; 2 * (s^2 - 0.75) clamped to [0, 1] is written to both floats of out. (The 4th argument is unused.)
extern "C" void fn_80308040(char* w, S32 ix, S32 iz, S32 unused, char* v, F32* out)
{
    char* cell = F(GP(char), w, 0x90) + (ix + iz * F(S32, w, 0x94)) * 0xe0;
    Vec3f* n = F(GP(Vec3f), cell, 8);
    Vec3f d = F(Vec3f, v, 0x54);
    Vec3f t = *n * d;
    float dot = t.Sum();
    dot = dot + dot;
    Vec3f r = *n * dot;
    r = r - d;
    r = r * F(Vec3f, cell, 0xc4);
    float s = r.Sum();
    float k = s * s - lbl_8038B654[0];
    k = k + k;
    float res;
    if (!OGe(k, lbl_8038B658[0])) res = lbl_8038B658[0];
    else if (OLe(k, lbl_8038B65C[0])) res = k;
    else res = lbl_8038B65C[0];
    out[1] = res;
    out[0] = res;
}
