#include "port/types.h"
extern "C" GP(char) gCollision;
extern "C" int fn_8021D2EC(char*, int, int);
extern "C" void fn_800DAA7C(char* p) { if (PORT_F(S32, p, 0x50)) fn_8021D2EC(gCollision, 3, 0); if (PORT_F(S32, PORT_F(GP(char), p, 0), 8)) { fn_8021D2EC(gCollision, 0, 1); fn_8021D2EC(gCollision, PORT_F(S32, PORT_F(GP(char), p, 0), 8), 0); } }
