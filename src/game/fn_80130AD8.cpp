#include "port/types.h"
extern "C" int fn_8010A4FC(char*, F32*, float, float, float);
extern "C" void fn_8010AA88(char*, F32*, float);
extern "C" void fn_80130AD8(char* p, F32* a, float x, float y, float z) { char* q = p + 0x1204; if (fn_8010A4FC(q, a, x, y, z)) { fn_8010AA88(q, a, y); PORT_F(GP(char), p, 0x63c) = q; } }
