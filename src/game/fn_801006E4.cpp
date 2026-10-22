#include "port/types.h"
extern "C" char lbl_8036EAF0[];
extern "C" void fn_802165EC(char*);
extern "C" char* fn_801006E4(char* p) { fn_802165EC(p); PORT_F(S32, p, 0x40c) = 0; PORT_F(GP(char), p, 0xc) = lbl_8036EAF0; return p; }
