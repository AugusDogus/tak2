#include "port/types.h"
extern "C" F32 lbl_8035C26C[];
extern "C" void fn_800B65C8(char*, int);
extern "C" void fn_800BC4C0(char* p) { if (!(PORT_F(F32, PORT_F(GP(char), p, 0x908), 0x21c) > lbl_8035C26C[0])) fn_800B65C8(p, 1); else fn_800B65C8(p, 7); }
