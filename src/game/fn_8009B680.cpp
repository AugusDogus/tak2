#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA81C(char*, int, char*, char*, int);
extern "C" void fn_8009B680(char* p) { int h = PORT_F(S32, p, 0x5cc); PORT_F(S32, p, 0x5fc) = 1; if (h) fn_801CA81C(lbl_803D5340, 0xa0006, p, p, h); }
