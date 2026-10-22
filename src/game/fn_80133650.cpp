#include "port/types.h"
extern "C" F32 lbl_80361748[];
struct V3 { F32 x, y, z; };
extern "C" void fn_80133650(char* p, V3* o) { float k = lbl_80361748[0]; V3* v = (V3*)(PORT_F(GP(char), p, 0) + 0x64); v->x = k; v->y = k; v->z = k; o->x = k; o->y = k; o->z = k; V3* w = (V3*)(p + 0x28b0); w->x = k; w->y = k; w->z = k; }
