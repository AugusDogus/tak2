#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_803D5298;
extern GP(char) lbl_80404F64;            // game globals
int fn_80066B3C(void*);
void fn_800EC160(char*);
float fn_8018D04C(float);                // atan
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
float fn_8018D500(float);                // tan
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// Field-of-view squeeze with speed: the half angle w = fov * (base / clamp(speed^2 * 0.03, 1, 10)) is turned into a
// yaw a = atan(m00 * tan(w)) and the two view bases (o+0x2880 -> o+0x624, o+0x28a4 -> o+0xed0) are rotated by Ry(a),
// each followed by an update of its camera block.
extern "C" void fn_800E62BC(char* o)
{
    if (lbl_803D5298 == 0)
        return;
    float w = 0.0f;
    if (F(S32, o, 0x430) != 0 && fn_80066B3C(lbl_80404F64) != 0) {
        float vx = F(F32, o, 0x64), vz = F(F32, o, 0x6c), vy = F(F32, o, 0x68);
        float v2 = Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz);
        F(F32, o, 0x578) = v2;
        float t = Mulf(v2, 0.03f);
        float c;
        if (!OGe(t, 1.0f))
            c = 1.0f;
        else if (OLe(t, 10.0f))
            c = t;
        else
            c = 10.0f;
        w = Mulf(F(F32, o, 0x57c), F(F32, o, 0x490) / c);
    }
    float a = fn_8018D04C(Mulf(F(F32, o, 0x2880), fn_8018D500(w)));
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    float ns = -s;
    F32 rs[9];
    rs[0] = c; rs[2] = ns; rs[6] = s; rs[8] = c; rs[7] = 0.0f; rs[4] = 1.0f; rs[1] = 0.0f; rs[3] = 0.0f; rs[5] = 0.0f;
    char* B = o + 0x2880;
    float T[9];
    float b0 = F(F32, B, 0);
    T[0] = c * b0 + Mulf(ns, F(F32, B, 0x18));
    T[1] = c * F(F32, B, 0x04) + Mulf(ns, F(F32, B, 0x1c));
    T[2] = c * F(F32, B, 0x08) + Mulf(ns, F(F32, B, 0x20));
    T[3] = F(F32, B, 0x0c);
    T[4] = F(F32, B, 0x10);
    T[5] = F(F32, B, 0x14);
    T[6] = s * b0 + Mulf(c, F(F32, B, 0x18));
    T[7] = s * F(F32, B, 0x04) + Mulf(c, F(F32, B, 0x1c));
    T[8] = s * F(F32, B, 0x08) + Mulf(c, F(F32, B, 0x20));
    for (int n = 0; n < 9; n++)
        F(F32, o, 0x624 + n * 4) = T[n];
    fn_800EC160(o + 0x5cc);
    // the second product reads the rotation back from the stack (zeros not folded)
    const volatile F32* R = rs;
    char* D = o + 0x28a4;
    float r[9];
    for (int n = 0; n < 9; n++)
        r[n] = R[n];
    float U[9];
    for (int n = 0; n < 9; n++) {
        int i = n / 3, j = n % 3;
        U[n] = r[i * 3 + 2] * F(F32, D, (6 + j) * 4) + (r[i * 3] * F(F32, D, j * 4) + Mulf(r[i * 3 + 1], F(F32, D, (3 + j) * 4)));
    }
    for (int n = 0; n < 9; n++)
        F(F32, o, 0xed0 + n * 4) = U[n];
    fn_800EC160(o + 0xe78);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=0x803D5298=1,a1+0x430=1,a1+0x64=0x41200000,a1+0x68=0x00000000,a1+0x6c=0x00000000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=1,a1+0x64=0x41200000,a1+0x68=0x00000000,a1+0x6c=0x00000000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f4ccccd
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=1,a1+0x64=0x41200000,a1+0x68=0x00000000,a1+0x6c=0x00000000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=1,a1+0x64=0x41f00000,a1+0x68=0x00000000,a1+0x6c=0x00000000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=1,a1+0x64=0x00000000,a1+0x68=0x00000000,a1+0x6c=0x40800000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=0,a1+0x64=0x00000000,a1+0x68=0x00000000,a1+0x6c=0x40800000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f4ccccd
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=1,a1+0x64=0x00000000,a1+0x68=0x00000000,a1+0x6c=0x40800000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=1,a1+0x64=0x00000000,a1+0x68=0x00000000,a1+0x6c=0x40800000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=0x803D5298=1,a1+0x430=0,a1+0x64=0x40400000,a1+0x68=0x00000000,a1+0x6c=0x00000000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f4ccccd
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=0x803D5298=0,a1+0x430=1,a1+0x64=0x00000000,a1+0x68=0x00000000,a1+0x6c=0x00000000,a1+0x57c=0x3f000000,a1+0x490=0x3f800000,a1+0x2880=0x3f4ccccd
