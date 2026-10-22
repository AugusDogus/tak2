#include "port/types.h"
struct E { GP(char) o; char pad[0x14]; };
extern "C" int fn_800DA568(char* p, int a, int b) { int n = 0; for (int i = 0; i < PORT_F(S32, p, 8); i++) { char* o = PORT_F(GP(E), p, 4)[i].o; if (PORT_F(S32, o, 0x928) == a && (b == -1 || PORT_F(S32, o, 0x824) == b)) n++; } return n; }
