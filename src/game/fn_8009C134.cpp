#include "port/types.h"
struct E { GP(char) name; S32 x; S32 v; };
extern "C" E lbl_80375F20[];
extern "C" int fn_80190D44(char*, char*);
extern "C" int fn_8009C134(char* p, char* name) { E* e = lbl_80375F20; E* end = &lbl_80375F20[29]; do { if (fn_80190D44(e->name, name) == 0) goto found; e++; } while (e <= end); return -1; found: return e->v; }
