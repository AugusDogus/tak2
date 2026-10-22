#include "port/types.h"
extern "C" char* fn_80293088(int, char*, int, int, int, int, int, int, int);
extern "C" void fn_80293654(char*);
extern "C" void fn_8016AA94(char* p, int a, char* q) { if (!PORT_F(S32, p, 4)) { char* h = fn_80293088(a, q + 0x34, 0, 0, 0, 0, 0, 0, -1); PORT_F(GP(char), p, 4) = h; if (h) fn_80293654(h); } }
