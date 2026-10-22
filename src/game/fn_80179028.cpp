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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void* memset(void*, int, unsigned);
void fn_80178BB0(char* s, S32* out, char* arg, char* zones, S32 mode, float f);
int fn_801797C4(char* self, int a2, int a3, S32* a4);
}
struct Label { char pad[0x198]; virtual void Destroy(S32 how); };
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Per-frame step of the combo tracker (s) over dt, filling the 0x14-byte result `out`: while enabled (+0x48) the
// current combo (+0x5c) is tallied (always in mode 2, otherwise unless it is in stage 5), and the zone matcher
// runs (mode 7) when no lock is set (+0x164) and the three stick angles (+0x14..+0x1c) are within 90, or while
// the combo sits in stage 5. The two score labels (+0x2c, +0x30) are destroyed 5 seconds after their timer
// (+0x34) started.
extern "C" void fn_80179028(char* s, S32* out, char* arg, float dt)
{
    S32 held = 0;
    memset(out, 0, 0x14);
    if (F(S32, s, 0x48) != 0) {
        char* c = F(GP(char), s, 0x5c);
        if (c != 0) {
            if (F(S32, s, 0) == 2 || F(S32, c, 0x14) != 5) fn_801797C4(s, 1, 0, out);
            c = F(GP(char), s, 0x5c);
            if (c != 0 && F(S32, c, 0x14) == 5) held = 1;
        }
        bool run;
        if (F(S32, s, 0x164) == 0 && !OGt(Fabs(F(F32, s, 0x14)), 90.0f) && !OGt(Fabs(F(F32, s, 0x18)), 90.0f) &&
            OLe(Fabs(F(F32, s, 0x1c)), 90.0f))
            run = true;
        else
            run = held != 0;
        if (run) fn_80178BB0(s, out, arg, F(GP(char), s, 0x24), 7, dt);
    }
    float t = F(F32, s, 0x34) + dt;
    F(F32, s, 0x34) = t;
    if (!OLe(t, 5.0f)) {
        if (F(GP(Label), s, 0x2c) != 0) F(GP(Label), s, 0x2c)->Destroy(3);
        if (F(GP(Label), s, 0x30) != 0) F(GP(Label), s, 0x30)->Destroy(3);
        F(GP(Label), s, 0x30) = 0;
        F(F32, s, 0x34) = 0.0f;
        F(GP(Label), s, 0x2c) = 0;
    }
}
