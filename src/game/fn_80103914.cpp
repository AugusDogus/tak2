#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" V3 fn_80103914(char* p) { return *(V3*)(p + 0x20); }
