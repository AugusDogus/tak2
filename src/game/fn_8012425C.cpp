#include "port/types.h"
extern "C" const F32 lbl_80406F88;
extern "C" F32 lbl_80360A74[];
extern "C" F32 lbl_80360A78[];
extern "C" F32 lbl_80360A7C[];
extern "C" char kClass_Pickup[];
extern "C" int fn_801169A4(char*, char*, int, char*, float, float, int, float);
extern "C" int fn_80146D00(char*, int);
extern "C" void fn_8012425C(char* p) { char* q = PORT_F(GP(char), p, 0); if (PORT_F(S32, PORT_F(GP(char), q, 0x5bf8), 0x1b0)) return; if (!fn_801169A4(q, kClass_Pickup, -1, q + 0x64d4, lbl_80360A78[0], lbl_80406F88 * lbl_80360A74[0], 0, lbl_80360A7C[0])) return; q = PORT_F(GP(char), p, 0); if (PORT_F(U32, PORT_F(GP(char), PORT_F(GP(char), q, 0x64d4), 0x5dc), 8) & 1) fn_80146D00(q + 0x115c, 9); }
