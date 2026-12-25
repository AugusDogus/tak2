#include "port/types.h"
struct W { char d[0xc];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int A(int);
};
extern "C" int MemoryCard__GetBlocksForPayload(W* w, int n) { return w->A(((n + 7) & ~7) + 0x40); }
