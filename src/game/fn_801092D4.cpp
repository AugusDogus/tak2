#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" F32 lbl_8035F48C[];
extern "C" V3* fn_801092D4(V3* out, V3* a, char* q, float t) { if (__builtin_fabsf(t) < lbl_8035F48C[0]) { *out = PORT_F(V3, q, 0x8c); } else { V3 b = PORT_F(V3, q, 0x8c); V3* v = (V3*)((char*)a + 8); out->z = b.z + v->z; out->x = b.x + v->x; out->y = b.y + v->y; } return out; }
// ppcdiff-run: PPC_ARGS=f1=0.0
