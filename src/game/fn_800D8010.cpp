#include "port/types.h"
struct E { GP(char) o; char pad[0x14]; };
extern "C" int fn_800D8010(char* p, int v) { int n = 0; for (int i = 0; i < PORT_F(S32, p, 8); i++) if (PORT_F(S32, PORT_F(GP(E), p, 4)[i].o, 0x824) == v) n++; return n; }
