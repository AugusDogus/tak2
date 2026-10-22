#include "port/types.h"
extern "C" F32 lbl_8036591C[];
extern "C" void fn_800512BC(char*);
extern "C" void fn_801C0D58(char*, float);
extern "C" void fn_801C0E70(char*);
extern "C" void fn_8016D364(char* p) { PORT_F(S32, p, 0xcfc) = 1; fn_800512BC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x60fc)); fn_801C0D58(PORT_F(GP(char), p, 0x978), lbl_8036591C[0]); fn_801C0D58(PORT_F(GP(char), p, 0x97c), lbl_8036591C[0]); fn_801C0E70(p + 0x994); }
