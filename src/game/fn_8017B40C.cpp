#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct P8 { S32 a, b; };                      // g++ 2.95 member-function pointer (delta/index, pfn)
extern "C" {
extern GP(char) lbl_80404F64;                 // game globals (+0x3a0 level state, +4 level type)
extern char lbl_8036C370[], lbl_8036C478[], lbl_8036C460[];   // vtables
extern P8 lbl_803660FC, lbl_80366104, lbl_8036610C, lbl_80366114;
extern F32 lbl_8036611C[], lbl_80366120[], lbl_80366124[], lbl_80366128[], lbl_8036612C[];
extern const F32 lbl_80406F74;                // pi/4
void fn_80152D40(char*, int, char*);
}

// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x14
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x80404F64=0x92300000,0x923003a0=0x92310000,0x92310004=0x15
// Constructor: base (id a, owner b), vptr, four state callbacks (vptr, owner, member-function pointer), tuning
// floats, and a flag for level type 0x14.
extern "C" char* fn_8017B40C(char* p, int a, char* b) {
    fn_80152D40(p, a, b);
    F(GP(char), p, 4) = lbl_8036C370;
    F(GP(char), p, 0xf4) = lbl_8036C478; char* s = p + 0xf4; F(P8, s, 8) = lbl_803660FC; F(GP(char), s, 4) = p;
    F(GP(char), p, 0x104) = lbl_8036C460; s = p + 0x104; F(P8, s, 8) = lbl_80366104; F(GP(char), s, 4) = p;
    F(GP(char), p, 0x114) = lbl_8036C460; s = p + 0x114; F(P8, s, 8) = lbl_8036610C; F(GP(char), s, 4) = p;
    F(GP(char), p, 0x124) = lbl_8036C460; s = p + 0x124; F(P8, s, 8) = lbl_80366114; F(GP(char), s, 4) = p;
    float g = lbl_80406F74;
    F(F32, p, 0x178) = lbl_80366120[0];
    F(F32, p, 0x180) = g * lbl_80366124[0];
    F(F32, p, 0x184) = lbl_80366128[0];
    F(F32, p, 0x18c) = lbl_8036611C[0];
    F(F32, p, 0x1b4) = g;
    F(F32, p, 0x1b8) = lbl_8036612C[0];
    F(F32, p, 0x174) = lbl_8036611C[0];
    F(F32, p, 0x17c) = g;
    F(F32, p, 0x188) = g;
    F(S32, p, 0x1bc) = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x14;
    return p;
}
