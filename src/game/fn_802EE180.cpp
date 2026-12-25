// ppcdiff-run: PPC_ARGS=a3=4
// ppcdiff-run: PPC_ARGS=a3=0
#include "port/types.h"
struct Col { U8 r, g, b, a; };
struct V3 { F32 x, y, z; V3() {} void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct P2 { F32 a, b; P2() {} };
extern "C" {
extern P2 lbl_803E0330[];
int fn_8029F2E4(int tex, int a, int layer, int flags, void* pos, void* uv, void* col, int k);   // in a5=12 a6=8 a7=1
int fn_8029F92C(int h);
}
struct Quad { V3 v[4]; P2 t[4]; };
extern "C" void fn_802EE180(S32* out, int h, unsigned flags) {
    PORT_TEMP0(Col, col);
    col.r = 0xff; col.g = 0xff; col.b = 0xff; col.a = 0xff;
    PORT_TEMP0(Quad, q);   // passed by address
    for (int i = 0; i < 4; i++) { q.v[i].Zero(); q.t[i] = lbl_803E0330[i]; }
    int sz = flags & 4 ? 0x820 : 0x120;
    *out = fn_8029F2E4(h, 0x45, 0x8000, sz, q.v, q.t, &col, -1);
    fn_8029F92C(*out);
}
