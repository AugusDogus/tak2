#include "port/types.h"
struct V3 { F32 x, y, z; };
struct P { char pad[0x1c]; V3 v[4]; S32 id[4]; };
extern "C" int fn_800DA1A0(P* p, int k, V3* out) { for (int i = 0; i < 4; i++) if (p->id[i] == k) { *out = p->v[i]; return 1; } return 0; }
