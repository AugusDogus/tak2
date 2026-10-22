#include "port/types.h"
struct E { S32 on; F32 v; };
struct P { char pad[0x40c]; GP(F32) base; char pad2[0x44]; S32 flag; F32 sum; char pad3[0x64]; E e[3]; };
extern "C" void fn_800A83B0(P* p) { p->flag = 1; p->sum = *p->base; for (int i = 0; i < 3; i++) if (p->e[i].on) { float v = p->e[i].v; p->flag = 0; p->sum = p->sum + v; } }
