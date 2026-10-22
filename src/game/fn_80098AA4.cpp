#include "port/types.h"
extern "C" const char lbl_8034BB90[];
extern "C" char* fn_802AB650(char*, int);
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_80190C20(char*, const char*);
extern "C" int fn_801D5B38(char*, char*);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80098AA4(char* p, int i) { char* o = fn_802AB650(p, i); int r = 0; S32 own; char* h = fn_802AB73C(p, i, &own); if (h && fn_80190C20(h, lbl_8034BB90)) r = fn_801D5B38(o, h); if (own && h) delete[] h; fn_802AB564(p, i, r); }
