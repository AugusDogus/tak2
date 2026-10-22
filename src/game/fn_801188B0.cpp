#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern GP(char) lbl_80404F64;            // game globals
extern U32 lbl_803C5E5C[2];              // type id {value, mask}
int fn_8011707C(char* p, void* type, int kind, float range);   // collect pickups of one kind within range
}
// Player pickup sweep: collects every pickup kind within `range` (doubled while p+0x650c is set); kind 0x16 at two
// thirds of the range except in levels 2, 8 and 0x15, and kind 8 within 1 unit while the power mode (p+0x5bf8 ->
// +0x1b0) is 0 or 5. The original also ors the results together and never uses the sum.
extern "C" void fn_801188B0(char* p, float range)
{
    static const S32 kinds[12] = { 1, 4, 5, 3, 0xd, 6, 9, 0xa, 0xb, 0xc, 0x13, 0x14 };
    if (F(S32, p, 0x650c) != 0)
        range = range + range;
    for (int i = 0; i < 12; i++)
        fn_8011707C(p, lbl_803C5E5C, kinds[i], range);
    S32 level = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
    if (level == 2 || level == 8 || level == 0x15)
        fn_8011707C(p, lbl_803C5E5C, 0x16, range);
    else
        fn_8011707C(p, lbl_803C5E5C, 0x16, range * 0.6666666865348816f);
    S32 mode = F(S32, F(GP(char), p, 0x5bf8), 0x1b0);
    if (mode == 0 || mode == 5)
        fn_8011707C(p, lbl_803C5E5C, 8, 1.0f);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0x650c=0,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=2,a1+0x5bf8=0x92620000,0x926201b0=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0x650c=1,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=8,a1+0x5bf8=0x92620000,0x926201b0=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=3.0 PPC_POKE=a1+0x650c=0,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x15,a1+0x5bf8=0x92620000,0x926201b0=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=3.0 PPC_POKE=a1+0x650c=1,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=7,a1+0x5bf8=0x92620000,0x926201b0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,f1=1.5 PPC_POKE=a1+0x650c=0,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=3,a1+0x5bf8=0x92620000,0x926201b0=1
