#include "port/types.h"
extern "C" void fn_80182574();
extern "C" void fn_802ABC80(void*, int, int);
extern "C" void fn_80115048(int a, int b, int c) { fn_802ABC80((void*)fn_80182574, c, b); }
