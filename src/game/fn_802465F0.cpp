#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#include <new>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
#ifndef TAK2_HOST
inline void* operator new(unsigned, void* p) { return p; }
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
        if (initial == 0) blocks = 0;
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
struct Node { GP(Node) next; char pad[0x14]; };
struct O;
struct Hook;
extern "C" {
extern char lbl_803811B0[], lbl_803811D0[];
void fn_8023DE0C(Hook*, O*);
}
struct Hook { char pad[8]; GP(char) vt; Hook(O* o) { fn_8023DE0C(this, o); vt = lbl_803811D0; } };
struct List { S32 head, tail, pad, count; List() { tail = 0; head = 0; pad = 0; count = 0; } };
struct Item { GP(Item) next; S32 pad[7]; };
struct Pairs { S32 a[2]; S32 b[2]; Pairs() { for (unsigned i = 0; i < 2; i++) { a[i] = 0; b[i] = 0; } } };
struct O { GP(char) vt; Pool<Item> h; Pairs prs; Hook s24; Hook s30; List list; Pool<Node> pool; };
extern "C" O* fn_802465F0(O* o)
{
    o->vt = lbl_803811B0;
    new (&o->h) Pool<Item>(0x40, 0);
    new (&o->prs) Pairs;
    new (&o->s24) Hook(o);
    new (&o->s30) Hook(o);
    new (&o->list) List;
    new (&o->pool) Pool<Node>(16, 16);
    return o;
}
