#include "port/types.h"
extern "C" char lbl_8036565C[];
extern "C" void AvatarSetScriptVarFloat(char*, char*, float, int);
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" void fn_802B01AC(char*, float);
extern "C" void fn_8016A084(char* p, float f) { AvatarSetScriptVarFloat(PORT_F(GP(char), p, 0), lbl_8036565C, f, 0); short s = ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (s == 0x4e00 || s == 0x4f00) fn_802B01AC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80) + 0x108, f); }
