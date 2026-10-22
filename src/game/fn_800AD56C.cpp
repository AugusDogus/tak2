#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, char*, int, int);
extern "C" void fn_800AD56C(char* p, int a) { if (!PORT_F(S32, p, 0x418)) fn_801CA6EC(lbl_803D5340, 0x8001e, p + 0x47c, a, 0); }
