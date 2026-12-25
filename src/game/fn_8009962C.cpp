#include "port/types.h"
extern "C" void AnimScript__CallActorLabel(char*, int, int, int, int);
extern "C" void fn_8009962C(char* p, int a, int b, int c) { AnimScript__CallActorLabel(p + 0x1c, 1, a, b, c); }
