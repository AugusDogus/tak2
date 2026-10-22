#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000,0x92000144=0 PPC_RET=fn_801B914C=1 PPC_AFTER=fn_801B914C:a5+0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000,0x92000144=0x92200000,0x92000148=0x92200000 PPC_RET=fn_801B914C=1 PPC_AFTER=fn_801B914C:a5+0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000 PPC_RET=fn_801B914C=1 PPC_AFTER=fn_801B914C:a5+0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0x92100000,0x92100014=7,0x92100018=9,0x92000158=0x92300000 PPC_RET=fn_801B914C=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200014c=0
// ppcdiff-run: PPC_FEWVALS=2
struct Nd { GP(Nd) prev; GP(Nd) next; S32 pad; S32 pad2; S32 pad3; S32 f14; S32 f18; };
struct L { GP(Nd) head; GP(Nd) tail; S32 pad; S32 count; };
struct O { char pad[0x144]; L l; S32 padx; GP(Nd) cur; char pad2[8]; GP(void) h; };
extern "C" {
int fn_801B914C(void*, int, int, int, S32*);
int fn_801B9050(void*, int, int, int);
void fn_801B91B0(void*, int);
int fn_801CCE2C(O*);
}
extern "C" int fn_801CCD48(O* o)
{
    if (o->cur) {
        int v;
        if (!fn_801B914C(o->h, 0, 0, 0, &v)) return 0;
        if (v) {
            return fn_801B9050(o->h, o->cur->f14, o->cur->f18, 0);
        }
        fn_801B91B0(o->h, 0);
        L* l = &o->l;
        Nd* n = o->cur;
        if (!o->l.head) {
            l->tail = n;
            o->l.head = n;
            n->prev = (Nd*)v;
            n->next = (Nd*)v;
        } else {
            n->next = (Nd*)v;
            n->prev = l->tail;
            l->tail->next = n;
            l->tail = n;
        }
        l->count++;
        o->cur = 0;
    }
    return fn_801CCE2C(o);
}
