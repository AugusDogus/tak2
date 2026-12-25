#include "port/types.h"
extern "C" int fn_80152B88(char*);
extern "C" void fn_80115880(char*, float);
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_80152C38(char* p, float a, float b) { if (fn_80152B88(p) == 3) { fn_80115880(PORT_F(GP(char), p, 0), -b); CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x6d00, 0, 0, 0, 1); } }
