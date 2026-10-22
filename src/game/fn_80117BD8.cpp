#include "port/types.h"
extern "C" int fn_80281F08(int, int);
extern "C" void fn_8026F898(char*, char*, int, int, int, int);
extern "C" void fn_80117BD8(char* p, int a, int b) { char* q = PORT_F(GP(char), p, 0x80); fn_8026F898(p, q, fn_80281F08(PORT_F(S32, q, 0x168), a), b | 0x100, 0, 1); }
