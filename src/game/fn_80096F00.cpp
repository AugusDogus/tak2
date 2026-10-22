#include "port/types.h"
extern "C" float fn_802AB6B8(char*, int);
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_801C0DB0(char*, float);
extern "C" void fn_80096F00(char* p, int i) { float f = fn_802AB6B8(p, i); char* h = fn_802AB650(p, i); if (h) fn_801C0DB0(h, f); }
