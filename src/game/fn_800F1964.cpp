#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8036A198[];              // vtable
extern GP(void) lbl_80406440;
void fn_8029F1D4(void*);
void* fn_8029F2E4(S32 tex, int, int, int, F32* verts, F32* uvs, S32*, int);   // in a5=12 a6=8
void fn_8029F8BC(void*, int);
S32 fn_800F0F1C(int);                    // texture of marker i
}
// Screen-space quad (x, y, w, h) with the given uvs.
static inline void* Quad(S32 tex, int mode, float x0, float y0, float x1, float y1, F32* uv)
{
    PORT_TEMP0(F32, v[12]);
    v[0] = x0; v[1] = y0; v[2] = 0.0f;
    v[3] = x1; v[4] = y0; v[5] = 0.0f;
    v[6] = x1; v[7] = y1; v[8] = 0.0f;
    v[9] = x0; v[10] = y1; v[11] = 0.0f;
    void* h = fn_8029F2E4(tex, 0x8000, mode, 0x408, v, uv, 0, -1);
    return h;
}
// HUD gauge constructor: two markers (0x14-byte records {x, y, w, h, quad} at +0 and +0x14), the bar (+0x28: x, y
// centre, length, thickness; quad +0x38) and two end caps (+0x3c and +0x50, quads +0x4c / +0x60), all hidden.
extern "C" char* fn_800F1964(char* s)
{
    F(F32, s, 0) = 0.0f;
    F(F32, s, 4) = 0.4642857313156128f;
    F(F32, s, 8) = 0.03125f;
    F(F32, s, 0xc) = 0.03125f;
    F(GP(void), s, 0x10) = 0;
    F(GP(char), s, 0x6c) = lbl_8036A198;
    F(F32, s, 0x14) = F(F32, s, 0);
    F(F32, s, 0x18) = F(F32, s, 4);
    F(F32, s, 0x1c) = F(F32, s, 8);
    F(F32, s, 0x20) = F(F32, s, 0xc);
    F(GP(void), s, 0x24) = F(GP(void), s, 0x10);
    F(F32, s, 0x30) = 1.0f;
    F(F32, s, 0x18) = 0.5f;
    F(F32, s, 0x2c) = 0.4950000047683716f;
    F(F32, s, 0x34) = 0.11999999731779099f;
    F(F32, s, 0x3c) = 0.0f;
    F(F32, s, 0x28) = 0.0f;
    F(GP(void), s, 0x38) = 0;
    F(F32, s, 0x40) = 0.4821428656578064f;
    F(F32, s, 0x44) = 0.03125f;
    F(F32, s, 0x48) = 0.03125f;
    F(F32, s, 0x54) = 0.4821428656578064f;
    F(F32, s, 0x50) = 0.96875f;
    F(F32, s, 0x5c) = 0.03125f;
    F(GP(void), s, 0x60) = 0;
    F(GP(void), s, 0x4c) = 0;
    F(F32, s, 0x58) = 0.03125f;
    fn_8029F1D4(lbl_80406440);
    PORT_TEMP0(F32, uv[8]);
    uv[0] = 0.0f; uv[1] = 0.0f;
    uv[2] = 1.0f; uv[3] = 0.0f;
    uv[4] = 1.0f; uv[5] = 1.0f;
    uv[6] = 0.0f; uv[7] = 1.0f;
    {
        float x = F(F32, s, 0x3c), y = F(F32, s, 0x40);
        void* h = Quad(0x12, 0x2002, x, y, x + F(F32, s, 0x44), y + F(F32, s, 0x48), uv);
        F(GP(void), s, 0x4c) = h;
        fn_8029F8BC(h, 0);
    }
    {
        float x = F(F32, s, 0x50), y = F(F32, s, 0x54);
        void* h = Quad(0x13, 0x2002, x, y, x + F(F32, s, 0x58), y + F(F32, s, 0x5c), uv);
        F(GP(void), s, 0x60) = h;
        fn_8029F8BC(h, 0);
    }
    for (int i = 0; i <= 1; i++) {
        char* e = s + i * 0x14;
        S32 tex = fn_800F0F1C(i);
        float x = F(F32, e, 0), y = F(F32, e, 4);
        void* h = Quad(tex, 0x2002, x, y, x + F(F32, e, 8), y + F(F32, e, 0xc), uv);
        F(GP(void), e, 0x10) = h;
        fn_8029F8BC(h, 0);
    }
    {
        float half = F(F32, s, 0x34) * 0.5f;
        float x = F(F32, s, 0x28), yc = F(F32, s, 0x2c);
        void* h = Quad(0x15, 0x2001, x, yc - half, x + F(F32, s, 0x30), yc + half, uv);
        F(GP(void), s, 0x38) = h;
        fn_8029F8BC(h, 0);
    }
    F(F32, s, 0x68) = 0.0f;
    F(F32, s, 0x64) = 0.0f;
    return s;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000
