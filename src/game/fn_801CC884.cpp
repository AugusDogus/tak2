#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; GP(struct Q) q; S32 ic; S32 i10; char pad[8]; F32 f1c; };
struct Q { char pad[0x84]; U32 flags; };
struct L { GP(Nd) head; GP(Nd) tail; S32 flag; S32 count; };
struct O { char pad[0x114]; L l; L l124; char pad2[0x154 - 0x134]; S32 i154; char pad3[8]; GP(GP(Nd)) l2; };
extern "C" {
extern F32 lbl_803D5278[];
extern char lbl_8037B0A8[];
extern S32 gCollision;
int PartitionMgr__ListContains(O*, void*, Q*);
void* dblFindSection(int, char*, int, int);
void SceneNode__Unlink(void* n);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_8021D0B0(int, int);
void Partition__Destroy(Nd*, int);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline void Unlink(L* l, Nd* n)
{
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
}
static inline void Release(O* o, L* l, Nd* n)
{
    Unlink(l, n);
    if (l->flag) {
        if (n) Partition__Destroy(n, 3);
    } else {
        n->prev = 0;
        n->next = 0;
    }
    l->count--;
    GP(Nd)* r = o->l2;
    if (n) {
        Partition__Destroy(n, 2);
        n->prev = *r;
        *r = n;
    }
}
extern "C" void fn_801CC884(O* o, int flag)
{
    float dt = Min(lbl_803D5278[0], 1.0f / 15.0f);
    if (flag) dt = 4.0f;
    Nd* n = o->l.head;
    while (n) {
        Nd* cur = n;
        n = cur->next;
        if (PartitionMgr__ListContains(o, &o->l124, cur->q)) cur->f1c = 2.0f;
        cur->f1c -= dt;
        if (!(cur->f1c >= 0.0f)) {
            SceneNode__Unlink(dblFindSection(0x68, lbl_8037B0A8, cur->ic, 0));
            fn_8021D0B0(gCollision, cur->i10);
            cur->q->flags &= ~4u;
            Release(o, &o->l, cur);
            o->i154 = 1;
        }
    }
}
