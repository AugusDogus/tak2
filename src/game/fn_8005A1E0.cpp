#include "port/types.h"
extern "C" { void fn_8005A134(char* a, int b, char* c, char* d); }
extern "C" void fn_8005A1E0(char* a, int b) { fn_8005A134(a, b, a + 0x8788, a + 0x8784); }
