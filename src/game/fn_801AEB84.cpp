#include "port/types.h"
struct O { 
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
    virtual void A();
};
extern "C" void fn_801AEB84(O* o) { o->A(); }
