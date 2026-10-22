#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" S32 lbl_8040512C;
extern "C" void fn_8012EC78(char*, int);
extern "C" int fn_8012ED18(char*, S32*, int);
extern "C" void fn_8012D098(char*);
extern "C" void fn_8012EF84(char*);
extern "C" void fn_8012F080(char*);
extern "C" void fn_8012F2C8(char*);
extern "C" void fn_8012F3AC(char*);
extern "C" void fn_8012ED8C(char* p) { fn_8012EC78(p, 3); if (fn_8012ED18(p, &lbl_8040512C, 2)) { fn_8012EC78(p, 0); fn_8012EC78(p, 1); fn_8012D098(p); return; } switch (PORT_F(S32, lbl_80404EDC, 0x54b8)) { case 0: break; case 1: fn_8012EF84(p); break; case 2: fn_8012F080(p); break; case 4: fn_8012F2C8(p); break; case 8: fn_8012F3AC(p); break; default: break; } }
