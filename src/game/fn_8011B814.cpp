#include "port/types.h"
struct R { F32 v; U32 f; S32 x; };
struct P; 
extern "C" int fn_8011B8B0(P*, int);
extern "C" void fn_8011B904(P*, int, U32);
struct P { char pad[0x18]; R r[33]; bool Has(int i, U32 m) { bool ok = false; if (r[i].v > 0.0f && (!m || (r[i].f & m))) ok = true; return ok; } };
extern "C" int fn_8011B814(P* p, int i, U32 m) { if (!p->Has(i, m)) return 0; fn_8011B8B0(p, 0); fn_8011B904(p, i, m); return 1; }
