#include "port/types.h"
extern "C" char lbl_80360A4C[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_80124098(char* p) { int zero = 0; PORT_F(S32, p, 0x1a4) = zero; char* b = p + 8; PORT_F(GP(char), b, 0x30) = p + 0x124; PORT_F(GP(char), b, 0x34) = p + 0x114; CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80360A4C, 0, 0); PORT_F(S32, p, 0x1a8) = zero; }
