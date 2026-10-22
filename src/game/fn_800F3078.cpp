// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x2000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char* lbl_80404F64;
extern char lbl_80399440[];              // level table (0x34 bytes per level, flags at +0x20)
extern char lbl_8036A170[];              // vtable
extern S32 lbl_80406444;                 // divider texture
void fn_8029F1D4(S32);
void* fn_8029F2E4(S32, int, int, int, F32*, F32*, int*, int);   // in a5=12 a6=8   create a screen quad
void fn_8029F8BC(void*, int);            // quad alpha
}
static inline void V3(F32* v, int i, float x, float y) { v[i * 3] = x; v[i * 3 + 1] = y; v[i * 3 + 2] = 0.0f; }
// Constructor of the split-screen divider (o): a bar 0.12 wide across the middle of the screen, vertical when the
// level has flag 0x2000 and horizontal otherwise (centre/size kept in +0..+0xc), drawn as one textured quad
// (+0x10) with alpha 0. Returns o.
extern "C" char* fn_800F3078(char* o)
{
    PORT_TEMP0(F32, verts[12]);
    PORT_TEMP0(F32, uvs[8]);
    F(GP(char), o, 0x14) = lbl_8036A170;
    U32 flags = F(U32, lbl_80399440 + 0x20, F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    float half = 0.12f * 0.5f;
    if ((flags >> 13) & 1) {
        F(GP(void), o, 0x10) = 0;
        float a = 0.5f + half, b = 0.5f - half;
        V3(verts, 0, a, 0.0f);
        V3(verts, 1, a, 1.0f);
        V3(verts, 2, b, 1.0f);
        V3(verts, 3, b, 0.0f);
        F(F32, o, 0) = 0.5f;
        F(F32, o, 4) = 0.0f;
        F(F32, o, 8) = 0.12f;
        F(F32, o, 0xc) = 1.0f;
    } else {
        float lo = 0.5f - half, hi = 0.5f + half;
        V3(verts, 0, 0.0f, lo);
        V3(verts, 1, 1.0f, lo);
        V3(verts, 2, 1.0f, hi);
        V3(verts, 3, 0.0f, hi);
        F(GP(void), o, 0x10) = 0;
        F(F32, o, 0) = 0.0f;
        F(F32, o, 4) = 0.5f;
        F(F32, o, 8) = 1.0f;
        F(F32, o, 0xc) = 0.12f;
    }
    fn_8029F1D4(lbl_80406444);
    uvs[0] = 0.0f; uvs[1] = 0.0f;
    uvs[2] = 1.0f; uvs[3] = 0.0f;
    uvs[4] = 1.0f; uvs[5] = 1.0f;
    uvs[6] = 0.0f; uvs[7] = 1.0f;
    void* q = fn_8029F2E4(0x15, 0x8000, 0x2001, 0x408, verts, uvs, 0, -1);
    F(GP(void), o, 0x10) = q;
    fn_8029F8BC(q, 0);
    return o;
}
