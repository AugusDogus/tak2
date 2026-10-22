#include "port/types.h"
struct N { S32 id; S32 pad; GP(N) next; };
extern "C" int fn_800A0774(char* p, int v) { for (N* n = PORT_F(GP(N), p, 8); n; n = n->next) if (n->id == v) return 1; return 0; }
