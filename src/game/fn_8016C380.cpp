#include "port/types.h"
extern "C" F32 lbl_803658DC[];
struct V3 { F32 x, y, z; };
extern "C" void BoardWallSplatFreeze(char* p) { float k = lbl_803658DC[0]; V3* v = (V3*)(PORT_F(GP(char), p, 0) + 0x64); v->x = k; v->y = k; v->z = k; V3* w = (V3*)(p + 0xbec); w->x = k; w->y = k; w->z = k; PORT_F(S32, p, 0x944) = 1; }
