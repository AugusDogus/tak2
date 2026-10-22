// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=2
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x26
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=8
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x27
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x15
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x16
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char* lbl_80404F64;
extern char lbl_80364FE4[], lbl_80364FEC[], lbl_80364FF4[];   // tuning file names
extern char lbl_80364FF8[];              // prompt name
extern Pmf lbl_80365008, lbl_80365010;   // event methods
void fn_801150F4(char*, const char*, int, int);
void fn_80168258(char* p, char* tbl, char* path);
void fn_8016934C(char* p);
}
struct Handler { char pad[8]; GP(char) self; Pmf method; };
// Level setup of the float-ride component (s; owner at +0): loads its three tuning sets (+0x3fc, +0x350, +0x4a8)
// and selects one by level (2 / 0x26 the first with the prompt off, 8 / 0x27 the second, 0x15 the third, prompt
// on; +0x554 tells whether the level has one). The selection also goes to +8; the two event handlers (+0x2dc,
// +0x334) are bound to the component and hooked into the owner (+0x3f0, +0x3f4), and the state at +0x134 is set up.
extern "C" void fn_80165BC0(char* s)
{
    fn_80168258(s + 0x3fc, F(GP(char), s, 0) + 0x22c, lbl_80364FE4);
    fn_80168258(s + 0x350, F(GP(char), s, 0) + 0x22c, lbl_80364FEC);
    fn_80168258(s + 0x4a8, F(GP(char), s, 0) + 0x22c, lbl_80364FF4);
    switch (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4)) {
    case 2:
    case 0x26:
        F(GP(char), s, 0x34c) = s + 0x3fc;
        fn_801150F4(F(GP(char), s, 0), lbl_80364FF8, 0, 0);
        F(S32, s, 0x554) = 1;
        break;
    case 8:
    case 0x27:
        F(GP(char), s, 0x34c) = s + 0x350;
        fn_801150F4(F(GP(char), s, 0), lbl_80364FF8, 1, 0);
        F(S32, s, 0x554) = 1;
        break;
    case 0x15:
        F(GP(char), s, 0x34c) = s + 0x4a8;
        fn_801150F4(F(GP(char), s, 0), lbl_80364FF8, 1, 0);
        F(S32, s, 0x554) = 1;
        break;
    default:
        F(S32, s, 0x554) = 0;
        break;
    }
    F(GP(char), s, 8) = F(GP(char), s, 0x34c);
    Handler* a = (Handler*)(s + 0x2dc);
    a->method = lbl_80365008;
    a->self = s;
    F(GP(Handler), F(GP(char), s, 0), 0x3f0) = a;
    Handler* b = (Handler*)(s + 0x334);
    b->method = lbl_80365010;
    b->self = s;
    F(GP(Handler), F(GP(char), s, 0), 0x3f4) = b;
    fn_8016934C(s + 0x134);
}
