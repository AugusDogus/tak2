// ppcdiff-run: PPC_ARGS=a3=4
// ppcdiff-run: PPC_ARGS=a3=0
inline void* operator new(unsigned, void* p) { return p; }
#include "port/types.h"
extern "C" { extern const float lbl_8038A258[]; extern S32 lbl_803E0330[]; int fn_8029F2E4(int tex, int a, int layer, int flags, void* pos, void* uv, void* col, int k);   // in a5=12 a6=8 a7=1
void fn_8029F92C(int h); }
struct E { char c[4]; E() {} };
struct P { S32 a, b; };
struct Buf { E e1[4]; E e2[4]; F32 v[12]; P t[4]; };
extern "C" void fn_802EE180(S32* out, int h, unsigned flags) {
    PORT_TEMP0(unsigned char, col[4]);
    col[0] = 0xff; col[3] = 0xff; col[1] = 0xff; col[2] = 0xff;
    PORT_TEMP0(Buf, b);   // passed by address
    float z = lbl_8038A258[0];
    for (int i = 0; i < 4; i++) { b.v[i * 3] = z; b.v[i * 3 + 1] = z; b.v[i * 3 + 2] = z; b.t[i] = ((P*)lbl_803E0330)[i]; }
    int sz = 0x120;
    if (flags & 4) sz = 0x820;
    int r = fn_8029F2E4(h, 0x45, 0x8000, sz, b.v, b.t, col, -1);
    *out = r;
    fn_8029F92C(r);
}
