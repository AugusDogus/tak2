#include "port/types.h"
extern "C" int ts_PopInt(char*, int);
extern "C" void fn_8011E590(char*, int, int);
extern "C" void NewWeapon(char* p, int i) { int a = ts_PopInt(PORT_F(GP(char), PORT_F(GP(char), p, 0x3e0), 0x80), i); int b = ts_PopInt(PORT_F(GP(char), PORT_F(GP(char), p, 0x3e0), 0x80), i); fn_8011E590(p, b, a); }
