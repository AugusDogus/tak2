#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; GP(struct Q) q; char pad[8]; GP(void) p14; S32 f18; };
struct Q { char pad[0x8c]; S32 f8c; };
struct L { GP(Nd) head; GP(Nd) tail; S32 pad; S32 count; };
struct O { char pad[0x134]; L l; char pad2[0x14]; GP(Nd) cur; S32 padx; GP(GP(Nd)) l2; S32 h; };
extern "C" {
int Partition__BuildFileName(O*, void*, int);
int FileHandle__Open(void*, int, int);
void DebugPrintf(const char*, ...);
int fn_801B8FD4(int);
void* MemAlloc(int, int);
int FileHandle__Close(int, int);
void Partition__Destroy(Nd*, int);
int FileHandle__Read(int, void*, int, int);
void fn_801CCE2C(O*);
}
// Return n to the free list.
static inline void Free(O* o, Nd* n)
{
    GP(Nd)* r = o->l2;
    if (n) {
        Partition__Destroy(n, 2);
        n->prev = *r;
        *r = n;
    }
}
extern "C" void fn_801CCE2C(O* o)
{
    L* l = &o->l;
    Nd* n = l->head;
    if (n) {
        l->head = n->next;
        if (l->tail == n) l->tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        l->count--;
        o->cur = n;
        char buf[0x40];
        Partition__BuildFileName(o, buf, n->q->f8c);
        int h = FileHandle__Open(buf, 0, 2);
        o->h = h;
        if (!h) {
            DebugPrintf("Unable to open partition file %s\n", buf);
            Free(o, n);
            o->cur = 0;
            fn_801CCE2C(o);
            return;
        }
        n->f18 = fn_801B8FD4(h);
        void* p = MemAlloc(n->f18, 8);
        n->p14 = p;
        if (!p) {
            DebugPrintf("No memory available for partition file %s, space needed = %d\n", buf, n->f18);
            FileHandle__Close(o->h, 0);
            Free(o, n);
            o->cur = 0;
            fn_801CCE2C(o);
            return;
        }
        FileHandle__Read(o->h, p, n->f18, 0);
    }
}
