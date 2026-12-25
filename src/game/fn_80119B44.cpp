#include "port/types.h"
#include "game/vtab.h"
struct V { virtual void F(); };
struct E { S32 a, b; };
struct Slot { GP(V) v; S32 x, y; };
struct List { S32 n; Slot s[19]; };
struct P { GP(List) l; GP(char) o; };
extern "C" E lbl_8035FF84[];
extern "C" int fn_80054618(char*, int, int);
extern "C" void fn_80119B44(P* p) { if (!p->l) return; for (int i = 0; i < 19; i++) { if (p->l->s[i].v && fn_80054618(p->o, lbl_8035FF84[i].a, lbl_8035FF84[i].b)) p->l->s[i].v->F(); } }
