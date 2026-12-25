#include "port/types.h"
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void fn_800E06FC(char* p) { if (!PORT_F(S32, p, 0x9cc)) CActor_StartAnimation(p, 0x100, 1, 0, 0); }
