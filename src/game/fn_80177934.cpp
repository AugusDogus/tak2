#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_801768AC(char*);
extern "C" void fn_800512BC(char*);
extern "C" void fn_80051B70(char*);
extern "C" void fn_80051C00(void);
extern "C" void fn_8005F40C(char*);
extern "C" void fn_80177934(char* p) { fn_801768AC(p + 8); fn_800512BC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x60fc)); fn_80051B70(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x60fc)); fn_80051C00(); fn_8005F40C(PORT_F(GP(char), lbl_80404F64, 0x388c)); }
