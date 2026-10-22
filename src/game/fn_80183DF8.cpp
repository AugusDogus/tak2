#include "port/types.h"
extern "C" char lbl_80368448[];
extern "C" char lbl_803684F0[];
extern "C" char lbl_80368510[];
extern "C" void fn_800AEBDC(char*, int);
extern "C" void fn_80201F68(char*, int);
extern "C" void fn_80183DF8(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_80368448; PORT_F(GP(char), p, 0x1ac) = lbl_803684F0; PORT_F(GP(char), p, 0x30) = lbl_80368510; fn_800AEBDC(p + 0x410, 2); fn_80201F68(p, f); }
