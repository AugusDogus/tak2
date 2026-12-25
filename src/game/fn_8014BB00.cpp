#include "port/types.h"
extern "C" char lbl_80360A4C[];
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8014BB00(char* p) { CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80360A4C, 3, 0); PORT_F(S32, p, 0x104) = 1; }
