#include "port/types.h"
extern "C" char lbl_803686E0[];
extern "C" char* fn_8023E714(char*);
extern "C" void fn_800AEC44(char*);
extern "C" char* fn_800AEB94(char* p) { char* r = fn_8023E714(p); PORT_F(S32, p, 0x7c) = 0; PORT_F(GP(char), p, 0x34) = lbl_803686E0; fn_800AEC44(r); return p; }
