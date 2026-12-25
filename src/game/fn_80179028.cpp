// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x48=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x48=1,a1+0x5c=0,a1+0x164=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x48=1,a1+0x5c=0,a1+0x164=0,a1+0x14=0,a1+0x18=0,a1+0x1c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x48=1,a1+0x5c=0,a1+0x164=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000048=1,0x9200005c=0x92100000,0x92100014=5,0x92000000=2,0x92000164=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000048=1,0x9200005c=0x92100000,0x92100014=5,0x92000000=1,0x92000164=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000048=1,0x9200005c=0x92100000,0x92100014=4,0x92000000=1,0x92000164=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=10.0 PPC_POKE=0x92000048=0,0x92000034=0,0x9200002c=0,0x92000030=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=10.0 PPC_POKE=0x92000048=0,0x92000034=0,0x9200002c=0x92300000,0x92000030=0
#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
struct Label { char pad[0x198]; virtual void Destroy(S32 how); };
struct Combo { char pad[0x14]; S32 stage; };
struct Trail {
    S32 mode, b;
    char p8[0xc];
    F32 x, y, z;
    S32 n20;
    GP(char) zones;
    S32 n28;
    GP(Label) labelA;
    GP(Label) labelB;
    F32 labelTime;
    char d38[0x10];
    S32 enabled;
    char d4c[0x10];
    GP(Combo) cur;
    char d60[0x104];
    S32 lock;
};
extern "C" int fn_80178BB0(Trail* s, S32* out, char* arg, char* zones, float f, int mode);
extern "C" int fn_801797C4(Trail* self, int a2, int a3, S32* a4);
// Per-frame step of the combo tracker over dt, filling the 0x14-byte result `out`: while enabled the current combo is
// tallied (always in mode 2, otherwise unless it is in stage 5), and the zone matcher runs (mode 7) when no lock is set
// and the three stick angles are within 90, or while the combo sits in stage 5. The two score labels are destroyed
// 5 seconds after their timer started.
extern "C" void fn_80179028(Trail* s, S32* out, char* arg, float dt)
{
    int held = 0;
    memset(out, 0, 0x14);
    if (s->enabled) {
        if (s->cur) {
            if (s->mode == 2 || s->cur->stage != 5) fn_801797C4(s, 1, 0, out);
            if (s->cur && s->cur->stage == 5) held = 1;
        }
        if ((!s->lock && !(__builtin_fabsf(s->x) > 90.0f) && !(__builtin_fabsf(s->y) > 90.0f) &&
             __builtin_fabsf(s->z) <= 90.0f) || held)
            fn_80178BB0(s, out, arg, s->zones, dt, 7);
    }
    s->labelTime += dt;
    if (s->labelTime > 5.0f) {
        if (s->labelA) s->labelA->Destroy(3);
        if (s->labelB) s->labelB->Destroy(3);
        s->labelTime = 0.0f;
        s->labelA = 0;
        s->labelB = 0;
    }
}
