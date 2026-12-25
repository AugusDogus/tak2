#include "port/types.h"
struct E {
    char fi[0x3c];
    GP(void) buf;
    char pad[0x70 - 0x40];
    S32 open, cancel;
    char pad2[0x88 - 0x78];
    volatile S32 wait;
    char pad3[4];
};
struct P { char pad[0x384]; S32 f384; };
struct O {
    char pad0[0x28];
    GP(char) vt;
    GP(P) p;
    E e[2];
    char pad2[0x1c0 - 0x30 - 0x120];
    GP(void) p1c0;
};
extern "C" {
int DVDCancel(void*);
int DVDClose(void*);
int MemFree(void*);
void __builtin_delete(void*);
void AXFreeVoice(void*);
extern char lbl_80381FF0[];
extern char lbl_803826B8[];
}
extern "C" void fn_802632D0(O* o, int a) {
    o->vt = lbl_80381FF0;
    o->p->f384 = 0;
    for (int i = 0; i < 2; i++) {
        if (o->e[i].cancel) DVDCancel(&o->e[i]);
        if (o->e[i].open) DVDClose(&o->e[i]);
        while (o->e[i].wait) {}
        if (o->e[i].buf) MemFree(o->e[i].buf);
    }
    if (o->p1c0) AXFreeVoice(o->p1c0);
    o->vt = lbl_803826B8;
    if (a & 1) delete o;
}
