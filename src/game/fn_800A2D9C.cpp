#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Curve { F32 p[12]; };             // four control points
struct P3 { F32 v[3]; };
struct P3x16 { P3 a[16]; };
extern "C" {
extern S32 lbl_80405B8C;                 // guard of the anchor table
extern F32 lbl_803BF6DC[];               // rail anchors: [size class][rail][near, far] points
extern F32 lbl_80405094[2];              // sag per size class
extern F32 lbl_803A0E08[];               // side offset per [size class][rail]
extern F32 lbl_803C6E88[];               // curve parameters of the posts
void fn_800A4158(char*, void*, int, int);            // prepare a curve; in a2=12
void fn_801C9980(void*, P3*, int, float);            // curve point; out a2=3
}
static const F32 kAnchors[24] = {
    -2.16f, 1.185f, 1.27f,    -1.93f, 1.185f, 13.32f,   2.26f, 1.185f, 1.12f,   2.01f, 1.15f, 13.96f,
    -1.9f,  2.88f,  1.075f,   -1.89f, 2.95f,  20.025f,  2.0f,  2.88f,  1.075f,  1.93f, 2.95f, 20.43f,
};
// Suspension bridge rails: sample the deck curve (o+0x448) at the post parameters, build each rail's own curve
// (anchor points from the per-size table, inner control points shifted like the deck's and sagging), and store for
// every post the offset from the deck point to the rail point in the shared table (o+0x57c -> +0x488).
// ppcdiff-plain: off random counts make the original read deck points it never sampled (post count above board count + 1) and overrun its 16-point buffer
extern "C" void fn_800A2D9C(char* o)
{
    PORT_TEMP0(Curve, C);
    PORT_TEMP0(P3, T);
    PORT_TEMP0(P3x16, ptsw);   // elements are passed by address to fn_801C9980: guest memory
    P3* pts = ptsw.a;
    fn_800A4158(o, o + 0x448, 0, F(S32, o, 0x440));
    for (int i = 0; i < F(S32, o, 0x440) + 1; i++)
        fn_801C9980(o + 0x448, &pts[i], 0, lbl_803C6E88[i]);
    if (lbl_80405B8C == 0) {
        for (int i = 0; i < 24; i++)
            lbl_803BF6DC[i] = kAnchors[i];
        lbl_80405B8C = 1;
    }
    for (int r = 0; r <= 1; r++) {
        S32 k = F(S32, o, 0x578);
        float sag = lbl_80405094[k];
        float side = lbl_803A0E08[k * 2 + r];
        const F32* A = &lbl_803BF6DC[k * 12 + r * 6];
        float d1x = F(F32, o, 0x454) - F(F32, o, 0x448);
        C.p[0] = A[0];
        C.p[1] = A[1];
        C.p[2] = A[2];
        float d1y = F(F32, o, 0x458) - F(F32, o, 0x44c), d1z = F(F32, o, 0x45c) - F(F32, o, 0x450);
        C.p[3] = C.p[0] + d1x;
        C.p[4] = C.p[1] + d1y;
        C.p[5] = C.p[2] + d1z;
        C.p[3] = C.p[3] + side;
        C.p[4] = C.p[4] - sag;
        C.p[9] = A[3];
        C.p[10] = A[4];
        C.p[11] = A[5];
        float d2x = F(F32, o, 0x460) - F(F32, o, 0x46c), d2y = F(F32, o, 0x464) - F(F32, o, 0x470), d2z = F(F32, o, 0x468) - F(F32, o, 0x474);
        C.p[6] = C.p[9] + d2x;
        C.p[7] = C.p[10] + d2y;
        C.p[8] = C.p[11] + d2z;
        C.p[6] = C.p[6] + side;
        C.p[7] = C.p[7] - sag;
        fn_800A4158(o, &C, 0, F(S32, o, 0x590) - 1);
        for (int j = 0; j < F(S32, o, 0x590); j++) {
            fn_801C9980(&C, &T, 0, lbl_803C6E88[j]);
            float x = T.v[0] - pts[j].v[0], y = T.v[1] - pts[j].v[1], z = T.v[2] - pts[j].v[2];
            char* dst = F(GP(char), o, 0x57c) + r * 0xc0 + j * 0xc;
            F(F32, dst, 0x488) = x;
            F(F32, dst, 0x490) = z;
            F(F32, dst, 0x48c) = y;
        }
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=9,a1+0x590=2,a1+0x578=0,a1+0x57c=0x92600000,0x80405B8C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=3,a1+0x590=2,a1+0x578=1,a1+0x57c=0x92600000,0x80405B8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=9,a1+0x590=0,a1+0x578=0,a1+0x57c=0x92600000,0x80405B8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=9,a1+0x590=10,a1+0x578=1,a1+0x57c=0x92600000,0x80405B8C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=9,a1+0x590=0,a1+0x578=0,a1+0x57c=0x92600000,0x80405B8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=9,a1+0x590=10,a1+0x578=1,a1+0x57c=0x92600000,0x80405B8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=3,a1+0x590=4,a1+0x578=0,a1+0x57c=0x92600000,0x80405B8C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=3,a1+0x590=2,a1+0x578=1,a1+0x57c=0x92600000,0x80405B8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=9,a1+0x590=2,a1+0x578=0,a1+0x57c=0x92600000,0x80405B8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=3,a1+0x590=4,a1+0x578=1,a1+0x57c=0x92600000,0x80405B8C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=14,a1+0x590=0,a1+0x578=0,a1+0x57c=0x92600000,0x80405B8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x440=14,a1+0x590=15,a1+0x578=1,a1+0x57c=0x92600000,0x80405B8C=0
