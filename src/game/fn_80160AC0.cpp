#include "port/types.h"
extern "C" void fn_8011E6A8(char*, int);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" int fn_80160AC0(char* p) { fn_8011E6A8(PORT_F(GP(char), p, 0) + 0x5bfc, 0); return CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x100, 0, 0, 0, 1); }
