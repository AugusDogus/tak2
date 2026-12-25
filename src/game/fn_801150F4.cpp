#include "port/types.h"
extern "C" void ts_SetVarInt(char*, int, int, int);
extern "C" void CActor_SetAnimScriptVarInt(char* p, int a, int b, int c) { ts_SetVarInt(PORT_F(GP(char), p, 0x80), c, a, b); }
