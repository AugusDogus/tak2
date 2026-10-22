#include "port/types.h"
extern "C" char lbl_8037F4F8[];
extern "C" char lbl_80345390[];
extern "C" S32 lbl_80405730;
extern "C" void fn_802D6D6C(char*, int);
extern "C" void fn_80182290(char* p, int f) { PORT_F(GP(char), p, 0xc) = lbl_8037F4F8; lbl_80405730 = 0; fn_802D6D6C(p + 0x21c, 2); fn_802D6D6C(p + 0x30, 2); PORT_F(GP(char), p, 0xc) = lbl_80345390; if (f & 1) delete p; }
