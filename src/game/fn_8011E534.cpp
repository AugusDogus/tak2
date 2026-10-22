#include "port/types.h"
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_8011E590(char*, int, int);
extern "C" void fn_8011E534(char* p, int i) { int a = fn_802AB650(PORT_F(GP(char), PORT_F(GP(char), p, 0x3e0), 0x80), i); int b = fn_802AB650(PORT_F(GP(char), PORT_F(GP(char), p, 0x3e0), 0x80), i); fn_8011E590(p, b, a); }
