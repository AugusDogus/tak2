#include "port/types.h"
extern "C" char lbl_80360A4C[];
extern "C" void fn_80115880(char*, float);
extern "C" void fn_80118E08(char*);
extern "C" void CActor_SetAnimScriptVarInt(char*, char*, int, int);
extern "C" void fn_8014F834(char* p, float a, float b) { char* q = PORT_F(GP(char), p, 0); if (PORT_F(S32, q, 0x210) <= 2 && PORT_F(S16, PORT_F(GP(char), PORT_F(GP(char), q, 0x80), 0xf0), 0xa) != 0x3700) { fn_80115880(q, -b); fn_80118E08(PORT_F(GP(char), p, 0)); CActor_SetAnimScriptVarInt(PORT_F(GP(char), p, 0), lbl_80360A4C, 3, 0); } }
