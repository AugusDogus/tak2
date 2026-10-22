#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
extern "C" int fn_801516A4(V*);
extern "C" int fn_801516AC(V* p, U32* w, int save) { if (save) *w = (*w & 0x7fffffff) | (PORT_F(U32, p, 0x134) & 0x80000000); else { PORT_F(U32, p, 0x134) = (PORT_F(U32, p, 0x134) & 0x7fffffff) | (*w & 0x80000000); p->F(); } return fn_801516A4(p); }
