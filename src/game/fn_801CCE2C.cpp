#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801BA0CC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
struct Nd { GP(Nd) prev; GP(Nd) next; GP(struct Q) q; char pad[8]; GP(void) p14; S32 f18; };
struct Q { char pad[0x8c]; S32 f8c; };
struct L { GP(Nd) head; GP(Nd) tail; S32 pad; S32 count; };
struct O { char pad[0x134]; L l; char pad2[0x14]; GP(Nd) cur; S32 padx; GP(GP(Nd)) l2; S32 h; };
extern "C" {
extern char lbl_8037B164[];
extern char lbl_8037B188[];
void fn_801CC34C(O*, void*, int);
int fn_801B8D10(void*, int, int);
void fn_801B77D8(const char*, ...);
int fn_801B8FD4(int);
void* fn_801BA0CC(int, int);
void fn_801B91B0(int, int);
void fn_801CA940(Nd*, int);
int fn_801B9050(int, void*, int, int);
int fn_801CCE2C(O*);
}
extern "C" int fn_801CCE2C(O* o)
{
    Nd* n = o->l.head;
    if (!n) return (int)o;
    L* l = &o->l;
    o->l.head = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
    n->next = 0;
    n->prev = 0;
    l->count--;
    o->cur = n;
    char buf[0x40];
    fn_801CC34C(o, buf, n->q->f8c);
    int h = fn_801B8D10(buf, 0, 2);
    o->h = h;
    if (!h) {
        fn_801B77D8(lbl_8037B164, buf);
    } else {
        n->f18 = fn_801B8FD4(h);
        void* p = fn_801BA0CC(n->f18, 8);
        n->p14 = p;
        if (p) {
            return fn_801B9050(o->h, p, n->f18, 0);
        }
        fn_801B77D8(lbl_8037B188, buf, n->f18);
        fn_801B91B0(o->h, 0);
        h = 0;
    }
    GP(Nd)* l2 = o->l2;
    if (n) {
        fn_801CA940(n, 2);
        n->prev = *l2;
        *l2 = n;
    }
    o->cur = (Nd*)h;
    return fn_801CCE2C(o);
}
