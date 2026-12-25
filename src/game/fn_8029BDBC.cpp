#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
struct Draw {
    U8 b0, state;
    U16 flags;
    char pad4[0x50 - 4];
    char x50[0x10];
    char x60[0x4a];
    U16 xaa;
};
struct Node { GP(Draw) d; char pad[0xc]; GP(Node) link; };
struct View { char pad[0x34c]; S32 drawn, culled; };
struct Mgr { char pad[0x48]; GP(GP(Node)) lists[5]; };
extern "C" {
extern GP(View) lbl_803D6A44[];
extern Mgr lbl_803D6A08;
int fn_802720B4(char*, char*, U8*, S32*, int);
int fn_8029D2E0(View*);
void fn_8029BF38(Node*, Draw*, int);
}
extern "C" void fn_8029BDBC(Node* t)
{
    Draw* d = t->d;
    if (d->flags & 1) return;
    U8 clip;
    S32 b;
    if (!fn_802720B4(d->x50, d->x60, &clip, &b, (d->flags >> 9) & 1)) {
        if (lbl_803D6A44[0]) lbl_803D6A44[0]->culled++;
        return;
    }
    if (lbl_803D6A44[0]) lbl_803D6A44[0]->drawn++;
    if (clip) {
        d->state |= 4;
        if (clip == 2) d->state |= 0x40;
    } else {
        d->state &= ~0x44;
    }
    if ((d->xaa & 1) && fn_8029D2E0(lbl_803D6A44[0])) {
        fn_8029BF38(t, d, 2);
        return;
    }
    if (d->flags & 0x7000) {
        int idx = ((d->flags & 0x7000) >> 12) - 1;
        int sel = d->flags & 0x400 ? 4 : 0;
        t->link = lbl_803D6A08.lists[sel][idx];
        lbl_803D6A08.lists[sel][idx] = t;
    } else if (d->flags & 8) {
        fn_8029BF38(t, d, 3);
    } else {
        fn_8029BF38(t, d, 1);
    }
}
