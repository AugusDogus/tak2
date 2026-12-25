#include "port/types.h"
struct S4 { F32 v[4]; };
extern "C" S4 fn_8023BA5C(char*, int);
extern "C" S4 fn_8023BAB8(char*, int);
extern "C" void fn_8011507C(char*, int, int);
extern "C" void GetBoardProneOrientation(char* p, int a) { S4 x = fn_8023BA5C(PORT_F(GP(char), p, 0), PORT_F(U8, PORT_F(GP(char), p, 0), 0x632b)); float f = x.v[2]; S4 y = fn_8023BAB8(PORT_F(GP(char), p, 0), PORT_F(U8, PORT_F(GP(char), p, 0), 0x632b)); if (f > y.v[2]) fn_8011507C(PORT_F(GP(char), p, 0), 1, a); else fn_8011507C(PORT_F(GP(char), p, 0), 0, a); }
