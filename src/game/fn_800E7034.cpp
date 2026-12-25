#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" F32 lbl_8035DA14[];
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_800E7034(char* p) { if (PORT_F(S32, p, 0x2b00)) SfxLoop_Stop(p + 0x2b00); float v = PORT_F(F32, p, 0x2ae0) + lbl_803D5278[0]; float m = lbl_8035DA14[0]; PORT_F(F32, p, 0x2ae0) = v; if (v > m) PORT_F(F32, p, 0x2ae0) = m; PORT_F(S32, p, 0x2b48) = 0; }
