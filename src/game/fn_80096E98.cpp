#include "port/types.h"
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_801C0E70(S32*);
extern "C" void fn_80096E98(char* p, int i) { S32 h = fn_802AB650(p, i); if (h) fn_801C0E70(&h); }
