#include "port/types.h"
extern "C" S32 lbl_804050E8;
extern "C" void fn_8029F8BC(char*, int);
extern "C" void fn_800F32C4(char* p) { if (lbl_804050E8) fn_8029F8BC(PORT_F(GP(char), p, 0x10), 0); else fn_8029F8BC(PORT_F(GP(char), p, 0x10), 0xff); }
