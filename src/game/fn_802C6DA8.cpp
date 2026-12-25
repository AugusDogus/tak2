#include "port/types.h"
struct O;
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
    virtual O* A();
};
struct O { char pad[0xc]; F32 fc; };
extern "C" void fn_802C6DA8(W* w, float a, float b)
{
O* r = w->A(); if (r) { r->fc = b; ((O*)w)->fc = a; } else ((O*)w)->fc = a; }
