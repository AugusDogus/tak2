#include "port/types.h"
struct T { S32 v[3]; };
struct P { T t[19]; S32 n; };
extern "C" P* fn_80119EA8(P* p) { for (int i = 0; i <= 0x12; i++) for (int k = 2; k >= 0; k--) p->t[i].v[k] = 0; p->n = 0; return p; }
