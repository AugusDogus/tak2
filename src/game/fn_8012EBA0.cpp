// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" F32 lbl_80360F04[];
extern "C" F32 lbl_803D5280[];
extern "C" void fn_80136478(char*);
extern "C" void fn_8012AA6C(char*);
extern "C" void fn_8012EBA0(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0), 0x210) > 2) { fn_80136478(PORT_F(GP(char), p, 0xf0)); return; } char* q = PORT_F(GP(char), p, 0xf0); S32 v = PORT_F(S32, q, 0x28c8); if (v) { PORT_F(S32, p, 0x318) = 0; if (!PORT_F(S32, q, 0x2824)) PORT_F(S32, p, 0x31c) = 1; } else if (PORT_F(S32, p, 0x318)) { float t = PORT_F(F32, p, 0x2e4) + lbl_803D5278[0]; PORT_F(F32, p, 0x2e4) = t; if (t > lbl_80360F04[0]) PORT_F(S32, p, 0x318) = v; } fn_80136478(PORT_F(GP(char), p, 0xf0)); fn_8012AA6C(p); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) PORT_F(F32, p, 0x2e8) = lbl_803D5280[0]; }
