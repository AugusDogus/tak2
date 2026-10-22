// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x10
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x24,0x80399bb0=0,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x18,0x80399940=0,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x18,0x80399940=0,0x80404EDC=0x92300000,0x923000f0=0,a1+0x658=0,a1+0x664=0,a1+0x66c=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;               // HUD / game state
extern char lbl_80399440[];              // level table (0x34 bytes per level, flags at +0x20)
void fn_801BB9E0(void*);                 // delete
void fn_8029F9D8(void*);                 // free a screen quad
void fn_802D6D6C(void*, int);            // text widget destructor
void fn_802D7078(void*);                 // text widget clear
}
// Destructor of the player-marker HUD (h): frees the three quads (+0x28, +0x2c, +0x30) and clears the label
// (+0x34) of each marker in use (three; two in split-screen levels; one in level 0x24; 0x21c bytes each), in
// level 0x18 also the 2 x 4 extra quads at +0x658, clears and destroys the two texts at +0x678 / +0x864 and
// destroys the three marker labels. Bit 0 of flags frees the object.
extern "C" void fn_800F09C4(char* h, int flags)
{
    U32 lf = F(U32, lbl_80399440 + 0x20, F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
    bool two = false;
    if ((lf & 0x10) || (F(S32, lbl_80404EDC, 0xf0) != 0 && (lf & 0x40))) two = true;
    S32 n = two ? 2 : 3;
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x24) n = 1;
    for (S32 i = 0; i < n; i++) {
        char* m = h + i * 0x21c;
        fn_8029F9D8(F(GP(void), m, 0x28));
        fn_8029F9D8(F(GP(void), m, 0x2c));
        fn_8029F9D8(F(GP(void), m, 0x30));
        F(GP(void), m, 0x28) = 0;
        F(GP(void), m, 0x2c) = 0;
        F(GP(void), m, 0x30) = 0;
        fn_802D7078(m + 0x34);
    }
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x18) {
        for (S32 a = 0; a <= 1; a++) {
            for (S32 b = 0; b < 4; b++) {
                S32 off = 0x658 + a * 16 + b * 4;
                if (F(GP(void), h, off) != 0) {
                    fn_8029F9D8(F(GP(void), h, off));
                    F(GP(void), h, off) = 0;
                }
            }
        }
    }
    fn_802D7078(h + 0x678);
    fn_802D7078(h + 0x864);
    fn_802D6D6C(h + 0x864, 2);
    fn_802D6D6C(h + 0x678, 2);
    for (S32 i = 2; i >= 0; i--) fn_802D6D6C(h + 4 + i * 0x21c + 0x30, 2);
    if (flags & 1) fn_801BB9E0(h);
}
