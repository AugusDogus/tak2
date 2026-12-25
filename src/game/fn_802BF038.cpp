// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
struct Rec { S32 id0; S32 id4; char pad[0x98]; U16 fl; U16 fl2; char pad2[4]; };
struct R {
    U16 w0, w2;
    GP(Rec) recs;
    Rec* Get(int id)
    {
        if (!recs) return 0;
        return &recs[id - w0];
    }
};
struct Pool;
struct Chunk;
extern "C" void fn_801BADE8(Chunk*);
struct Chunk {
    GP(Chunk) prev;
    GP(Chunk) next;
    S32 arr[100];
    S32 cnt;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Chunk() { cnt = 0; }
    int Add(int x)
    {
        if (cnt >= 100) return 0;
        arr[cnt] = x;
        cnt++;
        return 1;
    }
};
struct ChunkList {
    GP(Chunk) head;
    GP(Chunk) tail;
    S32 pad;
    S32 count;
    void AddHead(Chunk* c)
    {
        if (!head) {
            tail = c;
            head = c;
            c->next = 0;
            c->prev = 0;
        } else {
            c->next = head;
            c->prev = 0;
            head->prev = c;
            head = c;
        }
        count++;
    }
};
struct Trash {
    char pad[0x10];
    ChunkList l;
    GP(Chunk) cur;
    void NewChunk()
    {
        cur = new Chunk;
        fn_801BADE8(cur);
        l.AddHead(cur);
    }
    void Add(int x)
    {
        if (!cur) NewChunk();
        if (!cur->Add(x)) {
            NewChunk();
            cur->Add(x);
        }
    }
};
extern "C" {
extern GP(Trash) lbl_8040586C;
extern GP(Pool) lbl_804058EC;
extern GP(Rec) lbl_803DAFA0[8];
R* fn_802C15D8(Pool*, int);
void fn_802C0538(Rec*);
void fn_801BAC74(void*);
}
static inline Rec* Find(int id)
{
    R* r = fn_802C15D8(lbl_804058EC, id);
    if (!r) return 0;
    return r->Get(id);
}
extern "C" {
}
extern "C" void fn_802BF038(int id, int flag)
{
    Rec* rec = Find(id);
    fn_802C0538(rec);
    if (flag == 0 && (rec->fl & 0x20)) return;
    if (rec->fl & 1) {
        if (rec->fl2 & 1) lbl_8040586C->Add(rec->id0);
        if (rec->fl & 2) {
            if (rec->fl2 & 2) lbl_8040586C->Add(rec->id4);
        }
        R* q = fn_802C15D8(lbl_804058EC, id);
        memset(q->Get(id), 0, 0xa8);
        q->w2++;
        if (q->w2 == 100) {
            fn_801BAC74(q->recs);
            q->recs = 0;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (lbl_803DAFA0[i] == rec) lbl_803DAFA0[i] = 0;
    }
}
