#include "port/types.h"
struct W { char d[0x60];
    virtual ~W();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int A();
};
extern "C" int SoundDriver__StoreOutputMode(W* w, int v)
{
    if (!w->A()) return 0;
    *(S32*)((char*)w + 8) = v;
    return 1;
}
