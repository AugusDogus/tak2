#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, void*, int, int);
struct M { Vec3f pos; F32 k; S32 r; };
extern "C" int fn_80118788(Vec3f* v) { M m; m.r = 0; m.k = 100000.0f; m.pos = *v; fn_801CA6EC(lbl_803D5340, 0x10000, &m, 0, 0); return m.r; }
