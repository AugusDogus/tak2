// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memcpy(void*, const void*, ...);
#endif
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
char* fn_801BA0CC(int, int);
}
struct D { char pad[0x2c]; S32 f2c; S32 f30; char pad2[0x88 - 0x34]; S32 f88; };
struct O { GP(D) d; };
// Move the display list to a buffer of its own; the old one is freed when the GPU is done with it.
extern "C" void fn_802C0C7C(O* o)
{
    if (o->d->f2c == 0 || o->d->f88 != 0) {
        char* buf = fn_801BA0CC(o->d->f30, 8);
        if (o->d->f2c) {
            memcpy(buf, PORT_PTR(char, o->d->f2c), o->d->f30);
            lbl_8040586C->Add(o->d->f2c);
        }
        o->d->f2c = (int)PORT_ADDR(buf);
        o->d->f88 = 0;
    }
}
