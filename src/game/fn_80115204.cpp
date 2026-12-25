#include "port/types.h"
extern "C" int ts_PopInt(char*, int);
extern "C" void fn_80115440(char*, int, int);
extern "C" void ShowBoneWeapon(char* p, int i) { int f = 1; if (!ts_PopInt(PORT_F(GP(char), p, 0x80), i)) f = 0; fn_80115440(p, ts_PopInt(PORT_F(GP(char), p, 0x80), i), f); }
