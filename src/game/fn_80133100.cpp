#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" void fn_80133100(char* p, V3* v) { float k = PORT_F(F32, p, 0x27f8); V3 t; t.x = v->x * k; t.y = v->y * k; t.z = v->z * k; PORT_F(V3, p, 0x28b0) = t; }
