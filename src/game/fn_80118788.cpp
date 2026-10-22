#include "port/types.h"
struct V3 { S32 x, y, z; };
struct M { V3 pos; F32 k; S32 r; };
extern "C" F32 lbl_8035FB84[];
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, M*, int, int);
extern "C" int fn_80118788(V3* v) { M m; m.pos = *v; m.k = lbl_8035FB84[0]; m.r = 0; fn_801CA6EC(lbl_803D5340, 0x10000, &m, 0, 0); return m.r; }
