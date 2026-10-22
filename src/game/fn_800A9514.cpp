#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x414=0,a1+0x418=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x414=1,a1+0x418=0,a1+0x80=0x92100000
extern "C" F32 lbl_8035ACEC[];
extern "C" F32 lbl_8035ACF0[];
struct M44 { F32 m[16]; void SetRot(const F32* s) { float z = lbl_8035ACEC[0]; m[0] = s[0]; m[1] = s[1]; m[2] = s[2]; m[3] = z; m[4] = s[3]; m[5] = s[4]; m[6] = s[5]; m[7] = z; m[8] = s[6]; m[9] = s[7]; m[10] = s[8]; m[11] = z; m[12] = z; m[13] = z; m[14] = z; m[15] = lbl_8035ACF0[0]; } void SetPos(const F32* t) { m[12] = t[0]; m[13] = t[1]; m[14] = t[2]; } };
extern "C" void fn_800A9514(char* p) { if (!PORT_F(S32, p, 0x414)) return; ((M44*)(PORT_F(GP(char), p, 0x80) + 0x10))->SetRot((F32*)(p + 0x478)); ((M44*)(PORT_F(GP(char), p, 0x80) + 0x10))->SetPos((F32*)(p + 0x46c)); }
