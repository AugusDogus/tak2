// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=2
#include "port/types.h"
#include "game/alloc.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
struct Pair {
    S32 a, b;
    Pair() {}
};
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
    T& operator[](int i) { return data[i]; }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
    void Free()
    {
        if (data) PORT_DELETE(data);
        count = 0;
        cap = 0;
        data = 0;
    }
};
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
struct IndexArray : Array<U16> {
    void AddRun(Pair& run, const U16* src, unsigned n)
    {
        run.a = count;
        for (unsigned i = 0; i < n; i++) Add(src[i]);
        run.b = n;
    }
};
struct Strips {
    Array<Pair> prims;
    IndexArray idx;
    char pad[0x80 - 0x30];
    S32 list;
    void Dirty()
    {
        if (list) {
            lbl_8040586C->Add(list);
            list = 0;
        }
    }
};
struct O { char pad[0x14]; GP(Strips) s; };
extern "C" int fn_802BE000(O* o, int at, U16* src, unsigned n)
{
    Pair pr = o->s->prims[at];
    if (n <= (unsigned)pr.b) {
        for (unsigned short i = 0; i < n; i++) o->s->idx[pr.a + i] = src[i];
    } else {
        Pair np;
        o->s->idx.AddRun(np, src, n);
        o->s->prims[at] = np;
    }
    o->s->Dirty();
    return at;
}
