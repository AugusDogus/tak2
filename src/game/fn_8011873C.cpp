#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" void fn_8011873C(char* p, V3* v, float f) { PORT_F(V3, p, 0x6514) = *v; PORT_F(F32, p, 0x6520) = f; }
