#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Rec { S32 id0; S32 id4; char pad[0x98]; U16 fl; U16 fl2; };
struct R { U16 w0, w2; GP(Rec) recs; };
struct Chunk { GP(Chunk) prev; GP(Chunk) next; S32 arr[100]; S32 cnt; };
struct L { GP(Chunk) head; GP(Chunk) tail; S32 pad; S32 count; };
struct G { char pad[0x10]; L l; GP(Chunk) cur; };
struct Pool;
extern "C" {
extern GP(Pool) lbl_804058EC;
extern GP(G) lbl_8040586C;
extern GP(Rec) lbl_803DAFA0[];
R* fn_802C15D8(Pool*, int);
void fn_802C0538(Rec*);
void fn_801BADE8(void);
void fn_801BAC74(void*);
void* memset(void*, int, unsigned);
}
static inline void NewChunk(G* g)
{
    Chunk* c = new Chunk;
    c->cnt = 0;
    g->cur = c;
    fn_801BADE8();
    L* l = &g->l;
    Chunk* nc = g->cur;
    if (!l->head) {
        l->tail = nc;
        l->head = nc;
        nc->prev = 0;
        nc->next = 0;
    } else {
        nc->next = l->head;
        nc->prev = 0;
        l->head->prev = nc;
        l->head = nc;
    }
    l->count++;
}
static inline void PushId(int x)
{
    G* g = lbl_8040586C;
    if (!g->cur) NewChunk(g);
    int ok;
    Chunk* c = g->cur;
    if (c->cnt > 99) {
        ok = 0;
    } else {
        c->arr[c->cnt] = x;
        ok = 1;
        c->cnt++;
    }
    if (!ok) {
        NewChunk(g);
        c = g->cur;
        if (c->cnt <= 99) {
            c->arr[c->cnt] = x;
            c->cnt++;
        }
    }
}
extern "C" void fn_802BF038(int id, int flag)
{
    Rec* rec;
    R* r = fn_802C15D8(lbl_804058EC, id);
    if (!r) {
        rec = 0;
    } else if (!r->recs) {
        rec = 0;
    } else {
        rec = (Rec*)((char*)r->recs + (id - r->w0) * 0xa8);
    }
    fn_802C0538(rec);
    if (flag == 0 && (rec->fl & 0x20)) return;
    if (rec->fl & 1) {
        if (rec->fl2 & 1) PushId(rec->id0);
        if ((rec->fl & 2) && (rec->fl2 & 2)) PushId(rec->id4);
        R* q = fn_802C15D8(lbl_804058EC, id);
        Rec* p;
        if (!q->recs) p = 0;
        else p = (Rec*)((char*)q->recs + (id - q->w0) * 0xa8);
        memset(p, 0, 0xa8);
        q->w2 = q->w2 + 1;
        if (q->w2 == 100) {
            fn_801BAC74(q->recs);
            q->recs = 0;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (lbl_803DAFA0[i] == rec) lbl_803DAFA0[i] = 0;
    }
}
