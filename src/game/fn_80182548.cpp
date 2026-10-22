#include "port/types.h"
extern "C" F32 lbl_803737B0[];
struct V3 { F32 x, y, z; };
extern "C" void fn_80182548(char* p) { V3* v = (V3*)(p + 0x14); float k = lbl_803737B0[0]; v->x = k; v->y = k; v->z = k; }
