#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g)
    {
        data = PORT_NEW_ARR(T, c);
        cap = c;
        count = 0;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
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
};
// Free-list pool: blocks of n nodes; the first word of a free node points to the next one.
template <class T> struct Pool {
    GP(T) head;
    S32 n;
    GP(Array<GP(T)>) blocks;
    S32 used;
    Pool(int perBlock, int initial)
    {
        n = perBlock;
        head = 0;
        used = 0;
        if (!initial) blocks = 0;
        else Init(initial);
    }
    void Init(int c)
    {
        if (n == 0) blocks = new Array<GP(T)>(1, 0);
        else blocks = new Array<GP(T)>(8, 4);
        Grow(c);
    }
    int Grow(int c)
    {
        GP(T) blk = PORT_NEW_ARR(T, c);
        if (!blk) return 0;
        if (!blocks->Add(blk)) return 0;
        T* first;
        T* last;
        T* p = blk;
        for (unsigned i = 0; i < (unsigned)c; i++) {
            if (i == 0) first = p;
            if ((int)i == c - 1) last = p;
            T* nx = p + 1;
            p->next = nx;
            p = nx;
        }
        last->next = head;
        head = first;
        return 1;
    }
    T* Alloc()
    {
        if (!blocks) Init(n);
        if (!head) {
            if (n) {
                if (!Grow(n)) return 0;
            } else {
                return 0;
            }
        }
        T* p = head;
        head = p->next;
        return p;
    }
};

struct Node { GP(Node) next; char a[0x98]; };
struct List { GP(Node) head; GP(Node) tail; S32 owns; S32 count; List() { head = tail = 0; owns = 0; count = 0; } };
struct PoolList : List {
    Pool<Node> pool;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    PoolList(int perBlock, int initial) : pool(perBlock, initial) {}
};
struct Rec { S32 w0; S32 pad4; U16 h8; char rest[0x8c - 0xa]; };
struct RList { GP(Rec) head; GP(Rec) tail; S32 count; };
struct Mgr {
    RList free;                          // +0x00
    RList used;                          // +0x0c
    GP(Rec) records;                     // +0x18
    S32 pad1c;
    S32 count;                           // +0x20
    S32 nodes;                           // +0x24
    GP(PoolList) pool;                   // +0x28
    S32 block[10];                       // +0x2c
    char rest[0xa8 - 0x54];
};
extern "C" {
extern Mgr lbl_803D7078;
void* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(RList*, int);           // list ctor (link offset)
void SList__LinkArray(RList*, Rec*, int, int);// chain array elements into list
}
// Init: n records (0x8c bytes, link at +4) on the free list, and a pool of m 0x9c-byte nodes.
extern "C" int fn_802A0504(int n, int m)
{
    memset(&lbl_803D7078, 0, sizeof(lbl_803D7078));
    if (n) {
        lbl_803D7078.count = n;
        lbl_803D7078.nodes = m;
        lbl_803D7078.records = (Rec*)MemAlloc(n * sizeof(Rec), 8);
        fn_801BBAB8(&lbl_803D7078.free, 4);
        SList__LinkArray(&lbl_803D7078.free, lbl_803D7078.records, lbl_803D7078.count, sizeof(Rec));
        fn_801BBAB8(&lbl_803D7078.used, 4);
        Rec* r = lbl_803D7078.records;
        for (int i = 0; i < lbl_803D7078.count; i++, r++) {
            r->w0 = 0;
            r->h8 = 0;
        }
        lbl_803D7078.pool = new PoolList(0, m);
        lbl_803D7078.pool->pool.used = 1;
        memset(lbl_803D7078.block, 0, sizeof(lbl_803D7078.block));
    }
    return 1;
}
