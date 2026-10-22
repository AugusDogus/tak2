// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_801AC6B8(char* s, F32* out, int neg, int pos);   // read an analogue axis from two button codes
void fn_801AC6C8(char* s, int i, int code);   // latch button i from a code
}
// Reads the host-side input of the application object (s) from its key table (+0xf0): the four stick axes
// (+0xa0, +0x9c, +0xa8, +0xa4) from pairs of codes, then the sixteen buttons.
extern "C" void fn_801AC53C(char* s)
{
    char* k = s + 0xf0;
    fn_801AC6B8(s, (F32*)(s + 0xa0), F(S32, k, 0x10), F(S32, k, 0x14));
    fn_801AC6B8(s, (F32*)(s + 0x9c), F(S32, k, 0x1c), F(S32, k, 0x18));
    fn_801AC6B8(s, (F32*)(s + 0xa8), F(S32, k, 0x24), F(S32, k, 0x28));
    fn_801AC6B8(s, (F32*)(s + 0xa4), F(S32, k, 0x30), F(S32, k, 0x2c));
    fn_801AC6C8(s, 2, F(S32, k, 4));
    fn_801AC6C8(s, 4, F(S32, k, 0));
    fn_801AC6C8(s, 1, F(S32, k, 8));
    fn_801AC6C8(s, 3, F(S32, k, 0xc));
    fn_801AC6C8(s, 5, F(S32, k, 0x44));
    fn_801AC6C8(s, 6, F(S32, k, 0x38));
    fn_801AC6C8(s, 7, F(S32, k, 0x3c));
    fn_801AC6C8(s, 8, F(S32, k, 0x40));
    fn_801AC6C8(s, 9, F(S32, k, 0x48));
    fn_801AC6C8(s, 10, F(S32, k, 0x4c));
    fn_801AC6C8(s, 11, F(S32, k, 0x50));
    fn_801AC6C8(s, 12, F(S32, k, 0x54));
    fn_801AC6C8(s, 15, F(S32, k, 0x20));
    fn_801AC6C8(s, 16, F(S32, k, 0x34));
    fn_801AC6C8(s, 13, F(S32, k, 0x58));
    fn_801AC6C8(s, 14, F(S32, k, 0x5c));
}
