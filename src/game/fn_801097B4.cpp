#include "port/types.h"
extern "C" {
extern const F32 lbl_8035F4D0[];
extern const F32 lbl_8035F4D4[];
int fn_8010A0A8(char*, F32*, F32*); // out a2=1 a3=1
void fn_80131DD0(char*);
}
extern "C" void fn_801097B4(char* p) { F32 a, b; int r = fn_8010A0A8(p, &a, &b); if (r) { char* q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, q, 0x27ec) = PORT_F(F32, p, 0x16c); PORT_F(F32, q, 0x27e8) = lbl_8035F4D4[0]; PORT_F(F32, q, 0x27f0) = lbl_8035F4D0[0]; PORT_F(S32, q, 0x27e4) = 1; q = PORT_F(GP(char), p, 0xf0); PORT_F(S32, q, 0x27f4) = 1; PORT_F(F32, q, 0x27fc) = a; PORT_F(F32, q, 0x27f8) = b; } else { char* q = PORT_F(GP(char), p, 0xf0); PORT_F(S32, q, 0x27e4) = 3; PORT_F(F32, q, 0x27f0) = lbl_8035F4D0[0]; q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, q, 0x27f8) = lbl_8035F4D0[0]; PORT_F(S32, q, 0x27f4) = r; } fn_80131DD0(PORT_F(GP(char), p, 0xf0)); }
// ppcdiff-run: PPC_RET=fn_8010A0A8=1
// ppcdiff-run: PPC_RET=fn_8010A0A8=0
