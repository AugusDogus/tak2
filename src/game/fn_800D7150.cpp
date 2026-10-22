#include "port/types.h"
struct L { char pad[0x894]; S32 n; S32 x; GP(char) a[1]; };
extern "C" void fn_800D7150(L* p) { for (int i = 0; i < p->n; i++) { if (PORT_F(S32, p->a[i], 0x928) == 5 && PORT_F(S32, p->a[i], 0x934) == 5) { for (int j = i; j < p->n; j++) { if (j == p->n - 1) p->a[j] = 0; else p->a[j] = p->a[j + 1]; } p->n--; i--; } } }
