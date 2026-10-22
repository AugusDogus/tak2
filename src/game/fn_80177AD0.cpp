#include "port/types.h"
extern "C" void fn_80177620(char*, int, int);
extern "C" char* fn_80177A9C(char*);
extern "C" char* fn_80177AD0(char* p, int a, int b) { fn_80177620(p + 8, a, b); return fn_80177A9C(p); }
