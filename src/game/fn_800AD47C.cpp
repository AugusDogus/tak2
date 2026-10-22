#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, int, int, char*);
extern "C" void fn_800AD47C(char* p, int a) { if (!PORT_F(S32, p, 0x418)) fn_801CA6EC(lbl_803D5340, 0x2001e, 0, a, p + 0x194); }
