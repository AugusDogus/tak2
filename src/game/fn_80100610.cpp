#include "port/types.h"
extern "C" F32 lbl_8035F014[];
extern "C" F32 lbl_8035F018[];
struct V3 { F32 x, y, z; };
struct M { F32 m[9]; };
extern "C" void fn_80100610(char* p) { PORT_F(S32, p, 0x10) = 0; float z = lbl_8035F014[0]; V3* v = (V3*)(p + 0x14); v->x = z; v->y = z; v->z = z; float o = lbl_8035F018[0]; M* m = (M*)(p + 0x20); m->m[0] = o; m->m[1] = z; m->m[2] = z; m->m[3] = z; m->m[4] = o; m->m[5] = z; m->m[6] = z; m->m[7] = z; m->m[8] = o; }
