#include "port/types.h"
extern "C" void fn_8012E6A0();
extern "C" GP(GP(char)) fn_801BBF5C(void*, int, int, int, int, int, int);
extern "C" void fn_8012E60C(char* p) { if (PORT_F(S32, p, 0x314)) return; char* m = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80); GP(GP(char)) t = fn_801BBF5C((void*)fn_8012E6A0, 0, 0x1b000002, 1, 0x2000, 0x80, 0); if (t) { PORT_F(S32, p, 0x314) = 1; PORT_F(GP(char), *t, 0) = m; PORT_F(S32, *t, 4) = PORT_F(S32, p, 0); PORT_F(GP(char), *t, 8) = p + 0x314; } }
