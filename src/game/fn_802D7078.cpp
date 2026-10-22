#include "port/types.h"
struct W { char d[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void A();
};
struct Obj { virtual ~Obj(); };
struct T { W w; S32 pad; GP(Obj) sub; };
extern "C" {
void fn_802D259C(void*);
void fn_802D677C(void*);
}
extern "C" void fn_802D7078(char* o)
{
    fn_802D259C(o);
    fn_802D677C(o + 0x1a0);
    ((W*)o)->A();
    Obj* s = *(GP(Obj)*)(o + 0x1e8);
    if (s) delete s;
    *(GP(Obj)*)(o + 0x1e8) = 0;
}
