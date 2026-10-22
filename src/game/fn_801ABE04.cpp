#include "port/types.h"
struct P { 
    virtual void s0();
    virtual int A();
};
struct O { GP(P) p; };
extern "C" {
void fn_801ABE60(void*);
}
extern "C" int fn_801ABE04(O* o, P* p)
{
    fn_801ABE60(o);
    o->p = p;
    if (p) return p->A();
    return 1;
}
