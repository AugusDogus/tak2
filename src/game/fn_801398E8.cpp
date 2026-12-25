#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_8011507C(char*, int, int);
extern "C" Vec3f fn_8023BA5C(char*, int);
extern "C" Vec3f fn_8023BAB8(char*, int);
extern "C" void GetProneOrientation(char* p, int a) { if (PORT_F(S32, p, 0x2960)) { S32 q = PORT_F(S32, p, 0x2964); PORT_F(S32, p, 0x2960) = 0; if (q) goto one; fn_8011507C(PORT_F(GP(char), p, 0), 0, a); return; } { Vec3f u = fn_8023BA5C(PORT_F(GP(char), p, 0), PORT_F(U8, PORT_F(GP(char), p, 0), 0x632b)); float y = u.z; Vec3f w = fn_8023BAB8(PORT_F(GP(char), p, 0), PORT_F(U8, PORT_F(GP(char), p, 0), 0x632b)); if (y <= w.z) goto zero; } one: fn_8011507C(PORT_F(GP(char), p, 0), 1, a); return; zero: fn_8011507C(PORT_F(GP(char), p, 0), 0, a); }
