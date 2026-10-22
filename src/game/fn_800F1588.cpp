// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x10
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,0x80404EDC=0x92300000,0x923000f0=1,a1+0x20=0x3f000000,a1+0x24=0x3f800000,a1+0x23c=0x3f000000,a1+0x240=0x3f000000,a1+0x458=0x3f800000,a1+0x45c=0x3f7d70a4
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,0x80404EDC=0x92300000,0x923000f0=1,a1+0x20=0x3f000000,a1+0x24=0xbf800000,a1+0x23c=0x3f000000,a1+0x240=0,a1+0x458=0x3f800000,a1+0x45c=0x3f8147ae
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;               // HUD / game state
extern char lbl_80399440[];              // level table (0x34 bytes per level, flags at +0x20)
void fn_800F0B7C(char* h, char* e, F32* verts, F32* uvs);    // out a3=12 a4=8
void fn_8029F1D4(S32);
void fn_8029F578(S32, int, unsigned short, int, F32*, F32*, unsigned char*);   // in a5=12 a6=8   set sprite quad
void fn_8029F8BC(S32, int);              // quad alpha
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Per-frame update of the player markers (h; three, or two in split-screen levels, 0x21c bytes each): the shown
// value (+0x20) moves towards its target (+0x24) by at most 0.1; while it moves the backing quad is rebuilt, and
// the three quads are opaque for a positive target or 0 / 0x7f / 0x7f otherwise.
extern "C" void fn_800F1588(char* h)
{
    U32 flags = F(U32, lbl_80399440 + 0x20, F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    bool two = false;
    if ((flags & 0x10) || (F(S32, lbl_80404EDC, 0xf0) != 0 && (flags & 0x40))) two = true;
    S32 n = two ? 2 : 3;
    fn_8029F1D4(F(S32, h, 0));
    for (S32 i = 0; i < n; i++) {
        S32 off = i * 0x21c;
        float cur = F(F32, h, 0x20 + off);
        float d = F(F32, h, 0x24 + off) - cur;
        float ad = Fabs(d);
        if (OLt(ad, 1e-7f)) continue;
        float step = ad;
        if (!OGe(0.1f, ad)) step = 0.1f;
        if (OLt(d, 0.0f)) cur = cur - step;
        else cur = cur + step;
        F(F32, h, 0x20 + off) = cur;
        PORT_TEMP0(F32, verts[12]);
        PORT_TEMP0(F32, uvs[8]);
        fn_800F0B7C(h, h + off + 4, verts, uvs);
        fn_8029F578(F(S32, h, 0x28 + off), 0x8000, 0x2000, 0x408, verts, uvs, 0);
        if (!OLe(F(F32, h, 0x24 + off), 0.0f)) {
            fn_8029F8BC(F(S32, h, 0x28 + off), 0xff);
            fn_8029F8BC(F(S32, h, 0x2c + off), 0xff);
            fn_8029F8BC(F(S32, h, 0x30 + off), 0xff);
        } else {
            fn_8029F8BC(F(S32, h, 0x28 + off), 0);
            fn_8029F8BC(F(S32, h, 0x2c + off), 0x7f);
            fn_8029F8BC(F(S32, h, 0x30 + off), 0x7f);
        }
    }
}
