#include "port/types.h"
extern "C" char lbl_80360F4C[];
extern "C" void fn_801196B0(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8012F910(char* p) { fn_801196B0(PORT_F(GP(char), p, 0)); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80360F4C, 1, 0); }
