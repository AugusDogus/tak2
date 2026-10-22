#include "port/types.h"
struct E { S32 x, k; };
extern "C" int fn_80119BE8(char*, int);
extern "C" int fn_80178AC0(char* p, char* q) { int r = 1; for (int i = 0; i <= 7; i++) { E* e = (E*)(PORT_F(GP(char), p, 0x5c) + 0x1c) + i; int k = e->k; if (!k) break; if (k == 3 && !fn_80119BE8(q, e->x)) { r = 0; break; } } return r; }
