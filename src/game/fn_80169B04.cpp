#include "port/types.h"
extern "C" F32 lbl_80365620[];
extern "C" char lbl_80365610[];
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" void fn_80167D8C(char*, char*, int, float);
extern "C" void fn_80169B04(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(F32, p, 0x188) < PORT_F(F32, PORT_F(GP(char), q, 0x34c), 0x3c)) return; if (PORT_F(S32, p, 0x184) || PORT_F(S32, p, 0x17c)) return; float k = lbl_80365620[0]; if (!(PORT_F(F32, q, 0xc0) > k)) return; ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); PORT_F(F32, p, 0x188) = k; PORT_F(S32, p, 0x184) = 1; fn_80167D8C(PORT_F(GP(char), p, 0xf0), lbl_80365610, 0x4c00, k); }
