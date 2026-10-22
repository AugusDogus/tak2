#include "port/types.h"
struct Cmd { S32 a; S32 p4; S32 p8; S32 pc; S32 p10; S32 p14; };
struct P { U16 h; char pad[6]; U32 fl; S32 pc; };
struct E { char pad[8]; S32 f8; char pad2[8]; GP(P) p; S32 f18; };
struct O { U32 n; S32 f4; char pad[4]; GP(E) e; };
struct Sub { char pad[4]; S32 f4; };
extern "C" {
extern S32 lbl_80405844;
void fn_801BCD70(int);
void fn_801BCE44(int);
void fn_802AFBB4(void*);
void fn_802AFA00(void*);
void* fn_802AF964(int);
void fn_802AF9C8(void*);
void fn_802AFBEC(void*, int, int, int, int, int, int, int);
Cmd* fn_802B0F80(O*, int, int);
void fn_802B0010(P*, int);
int fn_802B0228(P*);
int fn_802AFE64(int);
void fn_802B117C(O*, int, int);
}
extern "C" int fn_802B0D6C(O* o, int dt, int b)
{
    fn_801BCD70(0xd);
    int r = 0;
    fn_802AFBB4((void*)o->f4);
    lbl_80405844 = lbl_80405844 + 1;
    Cmd* c;
    while ((c = fn_802B0F80(o, lbl_80405844, 0)) != 0) {
        r = 1;
        fn_802AFBEC((void*)o->f4, c->p10, c->p8, c->pc, c->p14, c->a, dt, b);
    }
    void* v = 0;
    fn_802AFA00((void*)o->f4);
    lbl_80405844 = lbl_80405844 + 1;
    fn_802AFBB4((void*)o->f4);
    while ((c = fn_802B0F80(o, lbl_80405844, 1)) != 0) {
        if (!v)
            v = fn_802AF964(((Sub*)o->f4)->f4);
        r = 1;
        fn_802AFBEC(v, c->p10, c->p8, c->pc, c->p14, c->a, dt, b);
    }
    if (v) {
        fn_802AFA00(v);
        fn_802AF9C8(v);
    }
    unsigned i = 0;
    int off = 0;
    if (i < o->n) {
        do {
            E* e = (E*)((char*)o->e + off);
            if (e->f8 && e->p && ((e->p->fl ^ 1) & 1)) {
                fn_802B0010(e->p, dt);
                if (fn_802B0228(e->p)) {
                    unsigned fl = e->p->fl;
                    if (fl & 0x40) {
                        if (dt < 0)
                            e->p->h = fn_802AFE64(e->p->pc);
                        else
                            e->p->h = e->p->h - fn_802AFE64(e->p->pc);
                    } else if (fl & 4)
                        fn_802B117C(o, e->f18, 0x14);
                }
            }
            i++;
            off += 0x1c;
        } while (i < o->n);
    }
    fn_801BCE44(0xd);
    return r;
}
