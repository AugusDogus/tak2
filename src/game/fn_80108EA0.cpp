#include "port/types.h"
extern "C" void fn_80108ED0(char*, int);
extern "C" void fn_801090CC(char*, int);
extern "C" void fn_80108EA0(char* p, int a, int c) { if (c) fn_80108ED0(p, a); else fn_801090CC(p, a); }
