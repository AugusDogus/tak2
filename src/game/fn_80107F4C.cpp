#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" V3 fn_80107F4C(char* p) { return *(V3*)(PORT_F(GP(char), p, 8) + 0x34); }
