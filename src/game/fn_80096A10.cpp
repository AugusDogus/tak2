#include "port/types.h"
extern "C" F32 lbl_8035866C[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" float fn_802AB6B8(char*, int);
extern "C" int fn_801C09A4(char*, float, int, float);
extern "C" void fn_80096A10(char* p, int i) { S32 own; char* h = fn_802AB73C(p, i, &own); fn_801C09A4(h, fn_802AB6B8(p, i), 0, lbl_8035866C[0]); if (own && h) delete[] h; }
