#include "port/types.h"
extern "C" char lbl_8036EA28[];
extern "C" char lbl_8036E9E8[];
extern "C" char lbl_80345390[];
extern "C" void fn_801CA458(char*, int);
extern "C" void fn_801823A0(char* p, int f) { PORT_F(GP(char), p, 0x144) = lbl_8036EA28; PORT_F(GP(char), p, 0xc) = lbl_8036E9E8; fn_801CA458(p + 0x12c, 0); PORT_F(GP(char), p, 0xc) = lbl_80345390; if (f & 1) delete p; }
