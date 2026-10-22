#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, int, char*, char*);
extern "C" void fn_801593E8(char* p) { if (PORT_F(S32, p, 0x1a8)) { char* o = PORT_F(GP(char), p, 0x1ac); PORT_F(S32, p, 0x1a8) = 0; fn_801CA6EC(lbl_803D5340, 0x2000d, 0, p, o ? o + 0x194 : 0); } }
