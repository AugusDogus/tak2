#include "port/types.h"
extern "C" F32 lbl_80379448[];
struct V3 { F32 x, y, z; };
extern "C" void fn_801AFC98(char* p) { float k = lbl_80379448[0]; V3* a = (V3*)(p + 0x30c); a->x = k; a->y = k; a->z = k; V3* b = (V3*)(p + 0x318); b->x = k; b->y = k; b->z = k; V3* c = (V3*)(p + 0x324); c->x = k; c->y = k; c->z = k; V3* d = (V3*)(p + 0x330); d->x = k; d->y = k; d->z = k; PORT_F(S32, p, 0x344) = 0; PORT_F(F32, p, 0x340) = k; }
