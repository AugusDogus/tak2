#include "port/types.h"
struct V3 { F32 x, y, z; V3() {} V3(float a, float b, float c) { x = a; y = b; z = c; } };
extern "C" V3 fn_80171170(GP(char)* pp) { F32* m = (F32*)(*pp + 0x40); V3 t(m[0], m[1], m[2]); V3 r = t; return r; }
