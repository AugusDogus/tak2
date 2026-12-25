#include "port/types.h"
extern "C" GP(char) gCollision;
extern "C" int fn_8021D2EC(char*, int, int);
extern "C" void fn_800DAA04(char* p) { if (PORT_F(S32, PORT_F(GP(char), p, 0), 8)) { fn_8021D2EC(gCollision, 0, 0); fn_8021D2EC(gCollision, PORT_F(S32, PORT_F(GP(char), p, 0), 8), 1); } if (PORT_F(S32, p, 0x50)) fn_8021D2EC(gCollision, 3, 1); }
