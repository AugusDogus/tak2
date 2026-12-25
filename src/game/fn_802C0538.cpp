// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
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
}
struct O { char pad[0x3c]; S32 slot[8]; char pad2[0x7c - 0x5c]; S32 ff[8]; };
extern "C" void fn_802C0538(O* o)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (o->slot[i]) {
            lbl_8040586C->Add(o->slot[i]);
            o->slot[i] = 0;
        }
    }
    for (i = 0; i < 8; i++) o->ff[i] = 0xff;
}
