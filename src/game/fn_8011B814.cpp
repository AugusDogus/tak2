#include "port/types.h"
struct R { F32 v; U32 f; S32 x; };
extern "C" F32 lbl_80360110[];
extern "C" int fn_8011B8B0(char*, int);
extern "C" void fn_8011B904(char*, int, U32);
extern "C" int fn_8011B814(char* p, int i, U32 m) { R* r = (R*)(p + 0x18); int ok = 0; if (r[i].v > lbl_80360110[0] && (!m || (r[i].f & m))) ok = 1; if (!ok) return 0; fn_8011B8B0(p, 0); fn_8011B904(p, i, m); return 1; }
