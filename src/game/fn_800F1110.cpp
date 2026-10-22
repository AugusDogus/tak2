// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x10
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,0x80404EDC=0x92300000,0x923000f0=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;               // HUD / game state
extern char lbl_80399440[];              // level table (0x34 bytes per level, flags at +0x20)
void fn_800F0B7C(char* h, char* e, F32* verts, F32* uvs);    // out a3=12 a4=8
void fn_800F0C84(char* h, char* e, F32* verts, F32* uvs);    // out a3=12 a4=8
void fn_800F0D40(char* h, char* e, F32* verts, F32* uvs);    // out a3=12 a4=8
S32 fn_800F0F1C(int);                    // texture of marker i
void fn_8029F1D4(S32);
void* fn_8029F2E4(S32, int, int, int, F32*, F32*, S32*, int);   // in a5=12 a6=8   create a screen quad
void fn_8029F8BC(void*, int);            // quad alpha
}
// Build the screen quads of the player markers (h): three markers, or two when the level is split-screen (level
// flag 0x10, or 0x40 while the game's +0xf0 is set). Each marker (0x21c bytes, first at +4) gets a backing quad,
// a frame quad and an icon quad (icon texture by marker index and mode), with alphas 0, 0x7f, 0x7f.
extern "C" void fn_800F1110(char* h)
{
    U32 flags = F(U32, lbl_80399440 + 0x20, F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    bool two = false;
    if ((flags & 0x10) || (F(S32, lbl_80404EDC, 0xf0) != 0 && (flags & 0x40))) two = true;
    S32 n = two ? 2 : 3;
    fn_8029F1D4(F(S32, h, 0));
    for (S32 i = 0; i < n; i++) {
        S32 tex = 0;
        switch (i) {
        case 0: tex = fn_800F0F1C(0); break;
        case 1:
            if (n == 2) tex = fn_800F0F1C(1);
            else tex = 3;
            break;
        case 2: tex = 2; break;
        }
        PORT_TEMP0(F32, verts[12]);
        PORT_TEMP0(F32, uvs[8]);
        char* e = h + i * 0x21c + 4;
        fn_800F0B7C(h, e, verts, uvs);
        F(GP(void), h, 0x28 + i * 0x21c) = fn_8029F2E4(1, 0x8000, 0x2000, 0x408, verts, uvs, 0, -1);
        fn_800F0C84(h, e, verts, uvs);
        F(GP(void), h, 0x2c + i * 0x21c) = fn_8029F2E4(0, 0x8000, 0x2001, 0x408, verts, uvs, 0, -1);
        fn_800F0D40(h, e, verts, uvs);
        F(GP(void), h, 0x30 + i * 0x21c) = fn_8029F2E4(tex, 0x8000, 0x2002, 0x408, verts, uvs, 0, -1);
        fn_8029F8BC(F(GP(void), h, 0x28 + i * 0x21c), 0);
        fn_8029F8BC(F(GP(void), h, 0x2c + i * 0x21c), 0x7f);
        fn_8029F8BC(F(GP(void), h, 0x30 + i * 0x21c), 0x7f);
    }
}
