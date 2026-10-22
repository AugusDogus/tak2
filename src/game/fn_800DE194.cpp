#include "port/types.h"
extern "C" F32 lbl_8035D424[];
struct V3 { F32 x, y, z; };
extern "C" void fn_800DE194(char* p, int v) { float k = lbl_8035D424[0]; PORT_F(S32, p, 0x82c) = v; PORT_F(F32, p, 0x884) = k; V3* w = (V3*)(p + 0x830); w->x = k; w->y = k; w->z = k; PORT_F(S32, p, 0x868) = 0; PORT_F(S32, p, 0x890) = 1; PORT_F(S32, p, 0x894) = 0; }
