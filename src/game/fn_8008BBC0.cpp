#include "port/types.h"
extern "C" char lbl_803558BC[];
extern "C" char lbl_803D53E4[];
extern "C" int fn_8018E650(char*, const char*, ...);
extern "C" char* fn_801CBA50(char*, const char*, const char*, int);
extern "C" void fn_8008BBC0(int base) { int done = 0; int i = 0; char buf[56]; do { fn_8018E650(buf, lbl_803558BC, base, i); i++; char* e = fn_801CBA50(lbl_803D53E4, buf, 0, 0); if (!e) { fn_8018E650(buf, lbl_803558BC, base, i); i++; e = fn_801CBA50(lbl_803D53E4, buf, 0, 0); if (!e) { done = 1; } } if (e) PORT_F(U16, e, 2) |= 1; } while (!done); }
