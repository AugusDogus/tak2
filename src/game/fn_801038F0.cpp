#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" V3 fn_801038F0(char* p) { return *(V3*)(p + 0x2c); }
