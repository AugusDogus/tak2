#include "port/types.h"
extern "C" char lbl_803681D0[];
extern "C" char lbl_803681B0[];
extern "C" char lbl_80368278[];
extern "C" void fn_80201F68(char*, int);
extern "C" void fn_80183E6C(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_803681D0; PORT_F(GP(char), p, 0x1ac) = lbl_803681B0; PORT_F(GP(char), p, 0x30) = lbl_80368278; fn_80201F68(p, f); }
