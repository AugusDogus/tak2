#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_801CA6EC(char*, int, int, int, int);
extern "C" void fn_80115840(char* p, int b) { fn_801CA6EC(lbl_803D5340, fn_802AB650(PORT_F(GP(char), p, 0x80), b), 0, 0, 0); }
