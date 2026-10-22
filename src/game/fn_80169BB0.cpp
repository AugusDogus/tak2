#include "port/types.h"
extern "C" F32 lbl_80365634[];
extern "C" char lbl_80365624[];
extern "C" void fn_80167D8C(char*, char*, int, float);
extern "C" void fn_80169BB0(char* p) { if (PORT_F(S32, p, 0x184)) { float k = lbl_80365634[0]; PORT_F(S32, p, 0x184) = 0; PORT_F(F32, p, 0x188) = k; fn_80167D8C(PORT_F(GP(char), p, 0xf0), lbl_80365624, 0x4d00, k); } }
