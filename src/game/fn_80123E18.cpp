// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
struct Speeds { F32 a, b, c; };
struct Q { char pad[0xc]; GP(Speeds) c; char p10[0x554]; F32 x564; S32 x568; F32 x56c; char p570[0x4c]; S32 x5bc; };
struct P { char p0[0xf0]; GP(Q) q; };
extern "C" void fn_80123E18(P* p, float a, float b)
{
    if (__builtin_fabsf(a) < 0.0001f) a = 0.0f;
    Q* q = p->q;
    q->x564 = -a * q->c->a;
    q->x568 = 0;
    if (p->q->x5bc) p->q->x56c = 0.0f;
    else p->q->x56c = b * p->q->c->c;
}
