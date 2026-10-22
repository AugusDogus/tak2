#include "port/types.h"
struct E { S32 x; S32 id; char pad[0x58]; };
extern "C" E lbl_80358C2C[];
extern "C" int fn_8009A79C(int);
extern "C" void fn_8009A810(char* p, int x) { if (PORT_F(S32, p, 0x5d8) == -1) PORT_F(S32, p, 0x5d8) = fn_8009A79C(x); int i = PORT_F(S32, p, 0x5d8); if (i >= 0) PORT_F(S32, p, 0x5d4) = lbl_80358C2C[i].id; }
