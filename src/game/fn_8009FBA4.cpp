#include "port/types.h"
struct V3i { S32 x, y, z; };
extern "C" V3i* fn_8009FBA4(V3i* v) { v->x = 0; v->y = 0; v->z = 0; return v; }
