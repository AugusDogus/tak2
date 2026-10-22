#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" const F32 lbl_80406F90;
extern "C" int fn_80181CFC(char* p, char* o) { PORT_F(S32, o, 0) = 2; V3* c = (V3*)(p + 0x60); float h = PORT_F(F32, p, 0x6c) * lbl_80406F90; V3 a; a.x = c->x - h; a.y = c->y - h; a.z = c->z - h; PORT_F(V3, o, 0x2c) = a; V3 b; b.x = c->x + h; b.z = c->z + h; b.y = c->y + h; PORT_F(V3, o, 0x38) = b; return 1; }
