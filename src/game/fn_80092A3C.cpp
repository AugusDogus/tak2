#include "port/types.h"
extern "C" int fn_800929F8(char*);
extern "C" void fn_801F9900(char*, int, int);
extern "C" void fn_80092A00(char*);
extern "C" void fn_80092A3C(char* p, int a, int b) { fn_801F9900(p, a + fn_800929F8(p), b); fn_80092A00(p); }
