#include "port/types.h"
struct E { S32 id; char pad[0x18]; };
struct S { char pad[0x160]; E e[32]; };
extern "C" void fn_8015C6EC(S* p, int v) { for (int i = 0; i < 32; i++) if (p->e[i].id == v) p->e[i].id = 0; }
