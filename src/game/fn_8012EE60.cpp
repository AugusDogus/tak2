#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" int fn_802ABEEC(char*, int);
extern "C" void fn_8012F48C(char*);
extern "C" void fn_8012F490(char*);
extern "C" void fn_8012F744(char*);
extern "C" void fn_8012F870(char*);
extern "C" void fn_8012EE60(char* p) { if ((U16)(fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0) - 0x3e05) <= 1) return; switch (PORT_F(S32, lbl_80404EDC, 0x54b8)) { case 0: break; case 1: fn_8012F48C(p); break; case 2: fn_8012F490(p); break; case 4: fn_8012F744(p); break; case 8: fn_8012F870(p); break; default: break; } }
