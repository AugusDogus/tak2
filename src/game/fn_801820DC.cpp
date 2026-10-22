#include "port/types.h"
extern "C" void fn_802CE3F8(char*, int);
extern "C" void fn_80043D10(char*, int);
extern "C" void fn_801820DC(char* p, int x) { fn_802CE3F8(p + 0x51174, 2); fn_802CE3F8(p + 0x46668, 2); fn_80043D10(p, x); }
