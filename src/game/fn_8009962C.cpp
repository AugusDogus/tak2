#include "port/types.h"
extern "C" void fn_801D5E08(char*, int, int, int, int);
extern "C" void fn_8009962C(char* p, int a, int b, int c) { fn_801D5E08(p + 0x1c, 1, a, b, c); }
