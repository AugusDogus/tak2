// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_800939F8(char*, int);
extern "C" int fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_801CA6EC(char*, int, int, char*, int);
extern "C" void fn_800E16F4(char* p) { if (!PORT_F(S32, p, 0x9cc)) { fn_800939F8(p, 0); fn_8023B8C8(p, 0x300, 1, 0, 0); fn_801CA6EC(lbl_803D5340, 0x800f8, 0, p, 0); PORT_F(S32, p, 0x9cc) = 1; } }
