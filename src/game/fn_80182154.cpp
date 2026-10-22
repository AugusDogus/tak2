#include "port/types.h"
extern "C" void fn_802D6D6C(char*, int);
extern "C" void fn_802D2124(char*, int);
extern "C" void fn_80043D10(char*, int);
extern "C" void fn_80182154(char* p, int x) { char* b = p + 0x40000; fn_802D6D6C(b + 0x6804, 2); fn_802D2124(b + 0x6668, 2); fn_80043D10(p, x); }
