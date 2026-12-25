#include "port/types.h"
#include "math/vec.h"
struct Curve { Vec3f a, b, c, d; };      // four control points
struct Samples { Vec3f v[16]; };
struct Post { char p0[0x488]; Vec3f ofs[2][16]; };
struct Bridge {
    char p0[0x440];
    S32 boards;                          // 0x440
    S32 f444;
    Curve deck;                          // 0x448
    char p478[0x578 - 0x478];
    S32 size;                            // 0x578
    GP(Post) shared;                     // 0x57c
    char p580[0x590 - 0x580];
    S32 posts;                           // 0x590
};
extern "C" {
extern F32 lbl_80405094[2];              // sag per size class
extern F32 lbl_803A0E08[][2];            // side offset per [size class][rail]
extern F32 lbl_803C6E88[];               // curve parameters of the posts
void fn_800A4158(Bridge*, Curve*, int, int);         // prepare a curve; in a2=12
void fn_801C9980(Curve*, Vec3f*, int, float);        // curve point; out a2=3
}
// Suspension bridge rails: sample the deck curve at the post parameters, build each rail's own curve
// (anchor points from the per-size table, inner control points shifted like the deck's and sagging), and store for
// every post the offset from the deck point to the rail point in the shared table.
// ppcdiff-plain: off random counts make the original read deck points it never sampled (post count above board count + 1) and overrun its 16-point buffer
extern "C" void fn_800A2D9C(Bridge* o)
{
    fn_800A4158(o, &o->deck, 0, o->boards);
    PORT_TEMP0(Samples, pts);
    int i;
    for (i = 0; i < o->boards + 1; i++)
        fn_801C9980(&o->deck, &pts.v[i], 0, lbl_803C6E88[i]);
    static Vec3f anchors[2][2][2] = {    // [size class][rail][near, far]
        { { Vec3f(-2.16f, 1.185f, 1.27f), Vec3f(-1.93f, 1.185f, 13.32f) },
          { Vec3f(2.26f, 1.185f, 1.12f), Vec3f(2.01f, 1.15f, 13.96f) } },
        { { Vec3f(-1.9f, 2.88f, 1.075f), Vec3f(-1.89f, 2.95f, 20.025f) },
          { Vec3f(2.0f, 2.88f, 1.075f), Vec3f(1.93f, 2.95f, 20.43f) } },
    };
    for (int r = 0; r <= 1; r++) {
        PORT_TEMP0(Curve, C);
        C.a = anchors[o->size][r][0];
        C.b = C.a + (o->deck.b - o->deck.a);
        C.b.x += lbl_803A0E08[o->size][r];
        C.b.y -= lbl_80405094[o->size];
        C.d = anchors[o->size][r][1];
        C.c = C.d + (o->deck.c - o->deck.d);
        C.c.x += lbl_803A0E08[o->size][r];
        C.c.y -= lbl_80405094[o->size];
        fn_800A4158(o, &C, 0, o->posts - 1);
        for (i = 0; i < o->posts; i++) {
            PORT_TEMP0(Vec3f, p);
            fn_801C9980(&C, &p, 0, lbl_803C6E88[i]);
            o->shared->ofs[r][i] = p - pts.v[i];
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
