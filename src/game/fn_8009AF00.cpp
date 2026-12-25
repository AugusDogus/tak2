#include "port/types.h"
struct Prop;
extern "C" void CSimple_UpdateCollisionMask(Prop*);
extern "C" void fn_801E4E8C(Prop*);
// A prop that can be switched on once: +0x24c on, +0x250 switch-on pending.
struct Prop {
    char p0[0x24c];
    S32 on, pending;
    char p254[0x608 - 0x254];
    S32 f608;
    char p60c[0x618 - 0x60c];
    S32 f618;
    void SetPending(int v) { if (!on) { pending = v; CSimple_UpdateCollisionMask(this); } }
};
extern "C" void fn_8009AF00(Prop* p)
{
    if (p->f608 || p->f618)
        p->SetPending(1);
    else
        fn_801E4E8C(p);
}
