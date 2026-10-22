#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" int fn_80183D98(char* p, char* o) { PORT_F(S32, o, 0) = 2; PORT_F(V3, o, 0x2c) = PORT_F(V3, p, 0x60); PORT_F(V3, o, 0x38) = PORT_F(V3, p, 0x6c); return 1; }
