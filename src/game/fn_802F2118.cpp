#include "port/types.h"
extern "C" int dblLoad(int p, int a, int b);
struct O { char pad[0xc]; S32 v; };
extern "C" int fn_802F2118(O* o, int p) { if (p == 0) return 0; o->v = dblLoad(p, 0, 0); if (o->v == 0) return 0; return 1; }
