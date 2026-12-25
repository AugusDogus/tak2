// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x4010,a5=0,a7=1 PPC_POKE=0x9200012c=0x92100000,0x9200000c=0x92200000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x4010,a5=1,a7=1 PPC_POKE=0x9200012c=0x92300000,0x9200000c=0x92200000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x4090,a5=0,a7=0 PPC_POKE=0x92000114=0x92100000,0x9200000c=0x92200000
// ppcdiff-run: PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    U16 f0;
    S16 f2;
    S16 f4;
    U16 pad6;
    U32 arg3;
    GP(void) a12;
    GP(void) a16;
} Chan;

typedef struct {
    char pad0[12];
    GP(void) skeleton;
    char pad16[248];
    Chan chans[4];
    S32 weights[4];
    char pad360[12];
    GP(void) mixer;
} Instance;

void fn_8026F8BC(void *, int);
void fn_802B0364(S16 *);
unsigned int fn_802AFDA8(unsigned int, U32 *);
void fn_802AFDE8(void *, void *, int, void *, int);
int fn_802B102C(void *, void (*)(void *, void *, int, void *, int), int, int, unsigned int, void *, void *);

void fn_8026F798(int arg0, Instance *inst, void *anim, int arg3, int arg4, int arg5, int chanIdx) {
    unsigned int mask = 0xFFFFFFFFu;
    Chan *chan;

    fn_8026F8BC(inst, chanIdx);
    if (arg4 == 0) {
        mask = PORT_F(U32, anim, 0x18);
    }
    inst->chans[chanIdx].a16 = anim;
    if (arg3 & 0x4000) {
        if (inst->chans[chanIdx].a12 == anim) {
            arg3 |= 0x20;
        } else {
            arg3 &= 0xFFFFFFDFu;
        }
    }
    if (!(arg3 & 0x80)) {
        inst->chans[chanIdx].a12 = anim;
    }
    chan = &inst->chans[chanIdx];
    inst->chans[chanIdx].arg3 = arg3;
    fn_802B0364((S16 *)chan);
    if (arg3 & 0x10) {
        mask = fn_802AFDA8(mask, PORT_F(GP(U32), inst->skeleton, 0xC));
    }
    fn_802B102C(inst->mixer, fn_802AFDE8, arg0, arg5, mask, chan, &inst->weights[chanIdx]);
}
}
