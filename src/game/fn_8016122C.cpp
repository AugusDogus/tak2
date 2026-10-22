#include "port/types.h"
extern "C" F32 lbl_80364D80[];
extern "C" void fn_80131DD0(char*);
extern "C" void fn_801550A0(char*);
extern "C" void fn_8016122C(char* p) { PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0x2800) = lbl_80364D80[0]; fn_80131DD0(PORT_F(GP(char), p, 0xf0)); fn_801550A0(p + 0x110); }
