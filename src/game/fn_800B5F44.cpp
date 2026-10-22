#include "port/types.h"
extern "C" F32 lbl_8035BE6C[];
extern "C" void fn_800B5C74(char*);
extern "C" void fn_80093A50(char*, char*, int, float);
extern "C" void fn_800939F8(char*, int);
extern "C" void fn_800B5F44(char* p) { if (PORT_F(S32, p, 0x860)) { fn_800B5C74(p); fn_80093A50(p, p + 0x978, 0, lbl_8035BE6C[0]); } else { PORT_F(S32, p, 0x970) = 1; fn_800939F8(p, 1); } }
