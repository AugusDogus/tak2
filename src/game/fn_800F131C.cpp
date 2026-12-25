#include "port/types.h"
struct A3 { F32 x, y, z; A3() {} }; struct A2 { F32 x, y; A2() {} };
struct A3x4 { A3 a[4]; }; struct A2x4 { A2 a[4]; };
struct E { char d[0x21c]; };
struct IA { S32 v[2]; };
struct O { GP(char) a; E ent[2]; char pad[0x658 - 4 - 2 * 0x21c]; GP(char) h[2][4]; char pad2[0xa50 - 0x658 - 32]; IA n; IA m; };
extern "C" int EffectHandle__Release(char*); extern "C" int EffectHandle__SelectTextureSet(char*); extern "C" void fn_800F0E3C(O*, E*, A3*, A2*, int); extern "C" char* fn_8029F2E4(int, int, int, int, A3*, A2*, int, int);
extern "C" void fn_800F131C(O* p, int n, int m, int k) { if (n == p->n.v[k] && m == p->m.v[k]) return; p->n.v[k] = n; p->m.v[k] = m; int i; for (i = 0; i < 4; i++) { if (p->h[k][i]) EffectHandle__Release(p->h[k][i]); } EffectHandle__SelectTextureSet(p->a); for (i = 0; i < n; i++) { PORT_TEMP0(A3x4, aw); PORT_TEMP0(A2x4, bw); fn_800F0E3C(p, &p->ent[k], aw.a, bw.a, i); p->h[k][i] = fn_8029F2E4(m + 0xc, 0x8000, 0x2000, 0x408, aw.a, bw.a, 0, -1); } }
