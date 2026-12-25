// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x24c=0,a1+0x514=0x3f800000,a1+0x518=0xbf800000,a1+0x4f0=0xbf800000,a1+0x538=0,a1+0x52c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x24c=0,a1+0x514=0xbf800000,a1+0x518=0x3f800000,a1+0x4f0=0xbf800000,a1+0x538=4,a1+0x52c=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x24c=0,a1+0x514=0xbf800000,a1+0x518=0xbf800000,a1+0x4f0=0xbf800000,a1+0x538=0x10000,a1+0x52c=0
#include "port/types.h"
struct Trigger;
extern "C" void fn_8020B34C(Trigger*);
extern "C" void fn_80207B68(Trigger*);
// A trigger that can be switched on once: +0x24c on, +0x250 switch-on pending.
struct Trigger {
    char p0[0x24c];
    S32 on, pending;
    char p254[0x4f0 - 0x254];
    F32 delay;
    char p4f4[0x514 - 0x4f4];
    F32 timer;
    char p518[0x52c - 0x518];
    S32 f52c;
    char p530[0x538 - 0x530];
    U32 flags;
    void SetPending(int v) { if (!on) { pending = v; fn_8020B34C(this); } }
};
extern "C" void fn_800AB8D4(Trigger* p)
{
    if (p->timer > 0.0f || p->delay > 0.0f)
        p->SetPending(1);
    else if ((p->flags & 0x40) && p->f52c)
        p->SetPending(1);
    else if (p->flags & 0x10000)
        p->SetPending(1);
    else
        fn_80207B68(p);
}
