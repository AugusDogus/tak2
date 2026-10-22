#include "port/types.h"
struct V3 { F32 x, y, z; };
struct S { char pad[0x18]; V3 v[4]; };
extern "C" float fn_80182684(S* p, int i) { return p->v[i].x; }
