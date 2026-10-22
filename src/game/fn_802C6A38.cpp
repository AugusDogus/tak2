#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct W { char d[0x2c];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void Stop();
    virtual void s27();
    virtual void s28();
    virtual int Active();
    virtual void s30();
    virtual int Loops();
    virtual void s32();
    virtual void Event();
};
struct Nd { GP(Nd) prev; GP(Nd) next; F32 t; F32 v; };
struct O { char pad[4]; F32 now; F32 f8; char pad1[8]; GP(Nd) cur; GP(Nd) nxt; };
extern "C" void fn_802C6A38(W* w, float dt)
{
    O* o = (O*)w;
    if (w->Active()) {
        float t = o->now + dt;
        o->now = t;
        Nd* e = o->nxt;
        if (e && !e->next && !(e->t > t)) {
            if (!w->Loops()) {
                o->now = e->t;
            } else {
                e = o->nxt;
                float f12 = o->now;
                if (!(f12 < e->t)) {
                    do {
                        float f0 = e->t;
                        o->now = f12 - f0;
                        f12 = o->now;
                    } while (!(f12 < e->t));
                }
                o->now = o->now + o->f8;
            }
        }
        if (w->Active()) {
            Nd* cur = o->cur;
            if (cur) {
                if (cur->prev && cur->t > o->now) {
                    float f13 = o->now;
                    do {
                        cur = cur->prev;
                        o->cur = cur;
                        if (!cur->prev) break;
                    } while (cur->t > f13);
                }
                e = o->cur;
                o->nxt = e;
                if (e->next && !(e->t > o->now)) {
                    float f13 = o->now;
                    do {
                        e = o->nxt->next;
                        o->nxt = e;
                        if (!e->next) break;
                    } while (!(e->t > f13));
                }
                e = o->nxt;
                o->cur = e->prev;
                if (!e->prev) o->cur = e;
                w->Event();
            }
            e = o->nxt;
            if (e->t == o->now) {
                if (!w->Loops()) w->Stop();
            }
        }
    }
}
