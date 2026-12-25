#include "port/types.h"
extern "C" int ts_PopInt(char*, int);
extern "C" void fn_8023BD50(char*, int, int);
extern "C" void ShowSnowboard(char* p, int x) { int b = PORT_F(U8, p, 0x6327); fn_8023BD50(p, b, ts_PopInt(PORT_F(GP(char), p, 0x80), x) != 0); }
