#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801ABE04=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
struct X { 
    virtual void s0();
    virtual void s1();
    virtual int A();
};
struct Gt {
    U32 cnt, now, last, delta, step; U32 prev18, acc; F32 f1c, f20, f24, f28, f2c, f30, f34, f38;
    S32 mode; S32 shift; S32 flag; U32 max;
};
struct S { char pad[0x68]; S32 i68, i6c, i70, i74; };
struct O { GP(X) x; S32 i4; char pad[4]; S32 ic; S32 i10; char pad1[0x90 - 0x14]; char pad2[0xa4 - 0x90]; GP(S) a; };
extern "C" {
extern Gt lbl_803D525C;
extern unsigned char lbl_803D6C40;
extern F32 lbl_80378688[];
extern F32 lbl_803786A0[];
unsigned fn_801BC6C4(void);
void fn_801AB624(O*);
void fn_801ABE60(O*);
int fn_801ABE04(O*, int);
}
static inline void Tick()
{
    Gt* g = &lbl_803D525C;
    float u, p, q, f13, f12, f11, n24;
    unsigned r11;
    unsigned now = fn_801BC6C4();
    g->now = now;
    if (now < g->last) g->last = now;
    unsigned d = g->now - g->last;
    g->last = g->now;
    g->delta = d;
    if (d > g->max) g->delta = g->max;
    switch (g->mode) {
    case 0:
        g->step = 0;
        if (g->flag) {
            g->step = (unsigned)((float)lbl_803D6C40 * lbl_80378688[0]);
            g->flag = 0;
        }
        goto upd;
    case 1:
        g->step = g->delta >> g->shift;
        break;
    case 2:
        g->step = g->delta << g->shift;
        break;
    default:
        g->step = g->delta;
        break;
    }
upd:
    u = (float)g->step * lbl_803786A0[0];
    p = g->f24;
    q = g->f30;
    f13 = g->f38 * g->f28;
    f12 = g->f34 * u + f13;
    r11 = g->acc;
    f11 = q + f12;
    g->acc = r11 + g->step;
    n24 = p + u;
    g->cnt = g->cnt + 1;
    g->f24 = n24;
    g->f30 = f11;
    g->prev18 = r11;
    g->f1c = u;
    g->f20 = p;
    g->f28 = f12;
    g->f2c = q;
}
extern "C" int fn_801AB854(O* o)
{
    if (o->x) {
        if (o->i10 == 2) {
            S* a = o->a;
            int z = 0;
            if (a->i68 == 0) z = a->i6c == 1;
            if (!z) {
                z = 0;
                if (a->i70 == 0) z = a->i74 == 1;
            }
            if (z) o->i10 = 4;
            else fn_801AB624(o);
            Tick();
        } else {
            Tick();
        }
        if (!o->x->A() || o->ic) fn_801ABE60(o);
    } else {
        Tick();
    }
    if (o->x == 0) {
        int v = o->i4;
        if (v) {
            int c = o->ic;
            if (c == 0) {
                if (!fn_801ABE04(o, v)) return 0;
                o->i4 = c;
            }
        }
    }
    int r = 1;
    if (o->x == 0) r = 0;
    return r;
}
