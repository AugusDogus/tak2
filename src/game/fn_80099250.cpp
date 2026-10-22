#include "port/types.h"
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80099250(char* p, int i) { int a = fn_802AB650(p, i); int b = fn_802AB650(p, i); if ((b & a) == a) fn_802AB564(p, i, 1); else fn_802AB564(p, i, 0); }
