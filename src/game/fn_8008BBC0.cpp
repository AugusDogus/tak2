#include "port/types.h"
extern "C" char lbl_803558BC[];
extern "C" char gDataPath[];
extern "C" int sprintf(char*, const char*, ...);
extern "C" char* fn_801CBA50(char*, const char*, const char*, int);
extern "C" void fn_8008BBC0(int base) { int done = 0; int i = 0; char buf[56]; do { sprintf(buf, lbl_803558BC, base, i); i++; char* e = fn_801CBA50(gDataPath, buf, 0, 0); if (!e) { sprintf(buf, lbl_803558BC, base, i); i++; e = fn_801CBA50(gDataPath, buf, 0, 0); if (!e) { done = 1; } } if (e) PORT_F(U16, e, 2) |= 1; } while (!done); }
