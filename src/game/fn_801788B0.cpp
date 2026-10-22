#include "port/types.h"
struct E { S32 id; S32 v; };
struct P { char pad[0x60]; S32 n; E e[32]; };
extern "C" S32 lbl_803A36BC[];
extern "C" int fn_80119BE8(char*, int);
extern "C" void fn_801788B0(P* p, char* a) { for (int i = 0; i < 32; i++) { p->e[i].id = 0x14; p->e[i].v = 0; } p->n = 0; if (!a) return; for (S32* t = lbl_803A36BC; *t != 0x14; t++) { S32 id = *t; if (fn_80119BE8(a, id)) { p->e[p->n].id = id; p->e[p->n].v = 1; if (++p->n > 31) p->n = 0; } } }
