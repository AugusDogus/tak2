#include "port/types.h"
extern "C" char lbl_8036A2D0[];
extern "C" char lbl_8036A328[];
extern "C" S32 lbl_804050E4;
extern "C" void fn_800F2E70(char*);
extern "C" void fn_800EE568(char* p, int f) { PORT_F(GP(char), p, 0xc) = lbl_8036A2D0; lbl_804050E4 = 0; fn_800F2E70(p); PORT_F(GP(char), p, 0xc) = lbl_8036A328; if (f & 1) delete p; }
