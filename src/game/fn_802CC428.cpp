#include "port/types.h"
struct V { char d[0x10];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void B(void*);
    virtual void A();
};
struct N { GP(N) parent; GP(N) first; GP(N) next; GP(N) prev; };
extern "C" void EzNode__AddChild(char* self, char* ch)
{
    if (!ch || ch == self) return;
    ((V*)ch)->A();
    N* s = (N*)self;
    N* c = (N*)ch;
    if (!s->first) {
        s->first = c;
    } else {
        N* n = s->first;
        while (n->next) n = n->next;
        ((V*)n)->B(c);
    }
    c->parent = s;
}
