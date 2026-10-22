#include "port/types.h"
struct E { S32 a; GP(F32) b; F32 x, lim, v; S32 f; S32 g; };
extern "C" const F32 lbl_8035F3CC[]; extern "C" const F32 lbl_8035F3D0[];
// fn_80106E28 takes (p, e, a, b): the original leaves the compare operands in f1/f2, (0.0, *e->b)
extern "C" void fn_80106E28(char*, E*, float, float); extern "C" void fn_801078C8(char*, int);
static inline bool Gt(float a, const F32* k) { return a > *k; }
extern "C" void fn_8010779C(char* p, float dt) { for (int i = PORT_F(S32, p, 0xa0) - 1; i >= 0; i--) { E* e = &PORT_F(GP(E), p, 0x9c)[i]; int ok = 0; float v = e->v; if (__builtin_fabsf(v) >= lbl_8035F3CC[0]) { float x = v * dt + e->x; e->x = x; if ((v > lbl_8035F3D0[0] && x > e->lim) || (v < lbl_8035F3D0[0] && x < e->lim)) { e->x = e->lim; ok = 1; } } else if (Gt(*e->b, lbl_8035F3D0)) { fn_80106E28(p, e, lbl_8035F3D0[0], *e->b); e->f = 1; } else ok = 1; if (ok && e->f) fn_801078C8(p, i); } }
