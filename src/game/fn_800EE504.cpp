#include "port/types.h"
extern "C" char lbl_8036A2D0[];
extern "C" S32 lbl_804050E4;
extern "C" void fn_800F1FC8(int);
extern "C" void fn_800EDED0(char*);
extern "C" char* fn_800EE504(char* p, int a, int b) { PORT_F(S32, p, 0) = 0; PORT_F(GP(char), p, 0xc) = lbl_8036A2D0; PORT_F(S32, p, 8) = 0; lbl_804050E4 = 1; PORT_F(S32, p, 0) = b; PORT_F(S32, p, 0x10) = a; fn_800F1FC8(a); fn_800EDED0(p); return p; }
