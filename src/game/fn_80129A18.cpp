#include "port/types.h"
extern "C" F32 lbl_80360C1C[];
struct V3 { F32 x, y, z; };
extern "C" void WallSplatFreeze(char* p) { V3* v = (V3*)(PORT_F(GP(char), p, 0) + 0x64); float k = lbl_80360C1C[0]; v->x = k; v->y = k; v->z = k; PORT_F(S32, p, 0x150) = 1; }
