#include "port/types.h"
extern "C" F32 lbl_80355B7C[];
struct V3 { F32 x, y, z; };
extern "C" void fn_80093A50(char* p, V3* v, int b, float f) { if (v) { PORT_F(V3, p, 0x794) = *v; PORT_F(S32, p, 0x7a0) = 1; } else { float k = lbl_80355B7C[0]; V3* w = (V3*)(p + 0x794); w->x = k; w->y = k; w->z = k; PORT_F(S32, p, 0x7a0) = (int)v; } PORT_F(F32, p, 0x788) = f; PORT_F(S32, p, 0x790) = 1; PORT_F(S32, p, 0x78c) = b; }
// ppcdiff-run: PPC_ARGS=a2=0
