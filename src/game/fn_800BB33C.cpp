#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C[];       // game time
extern S32 lbl_80405F88;           // random seed
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in [lo, hi]
float fn_8018CF54(float);          // sqrt
void fn_8023B8C8(char*, int, int, int, int);
void fn_800B6808(char*, int);
void fn_800B65C8(char*, int);
void fn_800B5820(char*, Vec3f*);
int fn_800D3714(char*);
void fn_80205B5C(char*, float, float, float);
}

// Wander/idle state machine for a creature (p+0x934 state: 0 enter, 1 wander, 5 leave). State 1 steers toward a
// point 2.75 up / 3 back from the leader p+0x908 (jittered by a random 0.2 offset), then sets the move vector
// p+0x64 toward the goal p+0x978 (length 5 when farther than 1, else 0.5).
extern "C" void fn_800BB33C(char* p) {
    if (F(int, p, 0x960) != 0) return;
    int st = F(int, p, 0x934);
    if (st == 1) {
        float dx = F(float, p, 0x34) - F(float, p, 0xa84);
        float dy = F(float, p, 0x38) - F(float, p, 0xa88);
        float dz = F(float, p, 0x3c) - F(float, p, 0xa8c);
        float d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > F(float, p, 0x838) + 50.0f) {
            fn_800B65C8(p, 1);
            return;
        }
        if (lbl_803D527C[0] > F(float, p, 0x968)) {
            F(float, p, 0x968) = lbl_803D527C[0] + 5.0f;
            if (fn_800D3714(p) != 0) {
                fn_800B6808(p, 5);
                return;
            }
        }
        char* q = F(char*, p, 0x908);
        float ox = 0.0f, oy = 2.75f, oz = -3.0f;
        float vx = F(float, q, 0x58) * oz + (ox * F(float, q, 0x40) + F(float, q, 0x4c) * oy);
        float vy = F(float, q, 0x5c) * oz + (ox * F(float, q, 0x44) + F(float, q, 0x50) * oy);
        float vz = F(float, q, 0x60) * oz + (ox * F(float, q, 0x48) + F(float, q, 0x54) * oy);
        float tx = vx + F(float, q, 0x34);
        float ty = vy + F(float, q, 0x38);
        float tz = vz + F(float, q, 0x3c);
        float ex = tx - F(float, p, 0x34);
        float ey = ty - F(float, p, 0x38);
        float ez = tz - F(float, p, 0x3c);
        if (ex * ex + ey * ey + ez * ez > 0.1) {
            float rx = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            float ry = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            float rz = fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f);
            float rl = fn_8018CF54(rx * rx + ry * ry + rz * rz);
            if (!IsZero(rl, 1.0f)) {
                float k = 1.0f / rl;
                rx = rx * k;
                ry = ry * k;
                rz = rz * k;
            }
            Vec3f t(tx + rx * 0.2f, ty + ry * 0.2f, tz + rz * 0.2f);
            fn_800B5820(p, &t);
        }
        float gx = F(float, p, 0x978) - F(float, p, 0x34);
        float gy = F(float, p, 0x97c) - F(float, p, 0x38);
        float gz = F(float, p, 0x980) - F(float, p, 0x3c);
        float gl = fn_8018CF54(gx * gx + gy * gy + gz * gz);
        if (!IsZero(gl, 1.0f)) {
            float k = 1.0f / gl;
            gx = gx * k;
            gy = gy * k;
            gz = gz * k;
        }
        float hx = F(float, p, 0x978) - F(float, p, 0x34);
        float hy = F(float, p, 0x97c) - F(float, p, 0x38);
        float hz = F(float, p, 0x980) - F(float, p, 0x3c);
        float s = (hx * hx + hy * hy + hz * hz > 1.0f) ? 5.0f : 0.5f;
        F(float, p, 0x64) = gx * s;
        F(float, p, 0x68) = gy * s;
        F(float, p, 0x6c) = gz * s;
        fn_80205B5C(p, F(float, p, 0x984), 1.0f, 0.0f);
    } else if (st > 1) {
        if (st == 5) fn_800B65C8(p, 7);
    } else if (st == 0) {
        fn_8023B8C8(p, 0x100, 0, 0, 0);
        fn_800B6808(p, 1);
        Vec3f v(F(float, p, 0x34), F(float, p, 0x38), F(float, p, 0x3c));
        fn_800B5820(p, &v);
        F(float, p, 0x968) = lbl_803D527C[0] + 5.0f;
    }
}
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0 PPC_RET=fn_800D3714=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0 PPC_RET=fn_800D3714=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000,a1+0xa84=0x42c80000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000,a1+0x978=0x3f000000,0x92600034=0,0x92600038=0,0x9260003c=0,0x92600040=0,0x92600044=0,0x92600048=0,0x9260004c=0,0x92600050=0,0x92600054=0,0x92600058=0,0x9260005c=0,0x92600060=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=1,a1+0x968=0x42c80000,a1+0x978=0,a1+0x34=0,0x92600034=0,0x92600038=0,0x9260003c=0,0x92600040=0,0x92600044=0,0x92600048=0,0x9260004c=0,0x92600050=0,0x92600054=0,0x92600058=0,0x9260005c=0,0x92600060=0 PPC_RETF=fn_801CDFCC=0.0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=5
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x34=0,a1+0x38=0,a1+0x3c=0,a1+0xa84=0x3f800000,a1+0xa88=0,a1+0xa8c=0,a1+0x838=0x41200000,0x803D527C=0x41200000,a1+0x908=0x92600000,a1+0x978=0x40a00000,a1+0x97c=0,a1+0x980=0,a1+0x984=0x3f800000,a1+0x934=3
// ppcdiff-run: PPC_POKE=a1+0x960=1
