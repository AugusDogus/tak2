#include "port/types.h"
extern "C" void fn_801BA518(void*, unsigned, unsigned);
extern "C" void fn_801BA550(void* h, unsigned a, unsigned b) { fn_801BA518(h, a, b - a); }
