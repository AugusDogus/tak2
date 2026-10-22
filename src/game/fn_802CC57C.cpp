#include "port/types.h"
struct V { char d[0x10];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void A();
};
struct O : V { };
struct N { GP(N) parent; GP(N) first; GP(N) next; GP(N) prev; };
extern "C" void fn_802CC57C(char* self, char* ch)
{
    if (!ch || ch == self) return;
    ((V*)ch)->A();
    N* s = (N*)self;
    N* c = (N*)ch;
    c->parent = s->parent;
    c->prev = s;
    c->next = s->next;
    if (s->next) s->next->prev = c;
    s->next = c;
}
