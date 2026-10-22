#include "port/types.h"
struct W { char d[0xc];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int A(int);
};
extern "C" {
extern S32 lbl_803A693C[];
int OSDisableInterrupts(void);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
void OSRestoreInterrupts(int);
int fn_801BA014(int);
void* fn_801BA0CC(int, int);
void* memset(void*, int, unsigned);
}
extern "C" void* fn_801ACF34(W* w, int n)
{
    int s = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(s);
    int save = fn_801BA014(lbl_803A693C[0]);
    int sz = w->A(((n + 7) & ~7) + 0x40) << 13;
    char* p = (char*)fn_801BA0CC(sz, 8);
    fn_801BA014(save);
    if (!p) p = (char*)fn_801BA0CC(sz, 8);
    s = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(s);
    memset(p, 0, sz);
    return p + 0x20;
}
