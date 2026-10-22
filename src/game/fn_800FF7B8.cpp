#include "port/types.h"
extern "C" const F32 lbl_8035EF08[];
extern "C" const F32 lbl_8035EF0C[];
extern "C" const F32 lbl_8035EF10[];
extern "C" char lbl_8036E908[];
extern "C" char* fn_800FF7B8(char* p) { PORT_F(GP(char), p, 0xc) = lbl_8036E908; PORT_F(F32, p, 0x10) = lbl_8035EF08[0]; PORT_F(F32, p, 0x14) = lbl_8035EF0C[0]; PORT_F(F32, p, 0x18) = lbl_8035EF10[0]; PORT_F(S32, p, 0x24) = 0; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0x40) = 0; PORT_F(S32, p, 0x20) = 0; return p; }
