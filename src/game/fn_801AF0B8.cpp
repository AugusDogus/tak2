#include "port/types.h"
struct V3 { S32 x, y, z; };
struct M { F32 m[9]; M& operator=(const M& o) { m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8]; return *this; } };
struct X { V3 p; M r; V3 a, b; };
extern "C" void fn_801AF0B8(char* p) { *(X*)(p + 0x264) = *(X*)(p + 0x21c); }
