#include "port/types.h"
struct Anim { char a[0x18]; U32 mask; };
struct Rec { U16 frame; char a[6]; U32 flags; GP(Anim) cur; GP(Anim) next; };
struct Skel { char a[0xc]; S32 vc; };
struct O { char a[0xc]; GP(Skel) skel; char b[0xf8]; Rec rec[4]; GP(void) node[4]; GP(void) bank; char c[8]; GP(void) mgr; };
extern "C" {
Anim* AnimationTable__GetById(void*, int);
unsigned Animation__GetLength(Anim*);
unsigned fn_802AFEBC(Anim*);
void AnimMixer__RemoveAnimation(void*, void*, int);
unsigned Instance__RemapBoneMask(unsigned, int);
void fn_802AFDE8(void);
int fn_802B102C(void*, void (*)(void), int, int, unsigned, void*, void*);
}
extern "C" void fn_802A6700(O* o, int a, int b, unsigned fl, unsigned mask)
{
    if (a == 0xffff) return;
    int idx;
    int m;
    switch (fl & 0x30100) {
    case 0:
    default: idx = 0; m = 2; break;
    case 0x100: idx = 1; m = 1; break;
    case 0x10000: idx = 2; m = 1; break;
    case 0x20000: idx = 3; m = 1; break;
    }
    Rec* rec = &o->rec[idx];
    GP(void)* node = &o->node[idx];
    if (fl & 0x200) m = 3;
    if (fl & 0x400) m = 0;
    if (fl & 0x40000) {
        if (rec->cur == AnimationTable__GetById(o->bank, a)) return;
    }
    rec->next = AnimationTable__GetById(o->bank, a);
    if (b == -1) {
        float q = (float)(unsigned)rec->frame / (float)Animation__GetLength(rec->cur);
        b = (int)((float)fn_802AFEBC(rec->next) * q);
    }
    rec->frame = (int)((float)b * 10.000001f);
    if (b == -2) rec->frame = Animation__GetLength(rec->next) - 1;
    if (fl & 0x4000) {
        if (rec->cur == rec->next) fl |= 0x20;
        else fl &= ~0x20u;
    }
    AnimMixer__RemoveAnimation(o->mgr, node, 0x14);
    rec->flags = (U16)fl;
    rec->cur = rec->next;
    if (rec->flags & 0x10) mask &= Instance__RemapBoneMask(rec->cur->mask, o->skel->vc);
    else mask &= rec->cur->mask;
    fn_802B102C(o->mgr, fn_802AFDE8, 0, m, mask, rec, node);
}
