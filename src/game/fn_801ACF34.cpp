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
extern S32 gVirtualPool[];
int OSDisableInterrupts(void);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
void OSRestoreInterrupts(int);
int MemPool_SetCurrent(int);
void* MemAlloc(int, int);
void* memset(void*, int, unsigned);
}
extern "C" void* MemoryCard__Alloc(W* w, int n)
{
    int s = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(s);
    int save = MemPool_SetCurrent(gVirtualPool[0]);
    int sz = w->A(((n + 7) & ~7) + 0x40) << 13;
    char* p = (char*)MemAlloc(sz, 8);
    MemPool_SetCurrent(save);
    if (!p) p = (char*)MemAlloc(sz, 8);
    s = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(s);
    memset(p, 0, sz);
    return p + 0x20;
}
