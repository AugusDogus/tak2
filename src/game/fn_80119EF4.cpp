#include "port/types.h"
struct T { S32 v[3]; };
struct P { S32 a, z; T t[17]; S32 n; S32 b[17]; };
extern "C" P* fn_80119EF4(P* p, int a) { p->a = a; p->z = 0;  for (int i = 0; i < 17; i++) { p->t[i].v[0] = 0; p->t[i].v[1] = 0; p->t[i].v[2] = 0; p->b[i] = 17; } p->n = 0; return p; }
