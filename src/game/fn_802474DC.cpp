// ppcdiff-run: PPC_POKE=a1+0x4c=0,a1+0x50=0,a1+0x54=0x92000000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x50=4
// ppcdiff-plain-note: with a block count of 0 the original threads an uninitialised pointer (Grow: first) into the pool and constructs on it; n is never 0 in the game
// ppcdiff-run: PPC_FEWVALS=2 PPC_POKE=a1+0x50=4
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
        Init(initial);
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
struct Node { GP(Node) next; char pad[8]; GP(Node) prv; GP(Node) nxt; S32 stamp; };
struct List {
    GP(Node) head; GP(Node) tail; S32 pad; S32 count;
    void AddTail(Node* n)
    {
        if (!head) {
            tail = n;
            head = n;
            n->nxt = 0;
            n->prv = 0;
        } else {
            n->nxt = 0;
            n->prv = tail;
            tail->nxt = n;
            tail = n;
        }
        count++;
    }
};
struct Owner { char pad[0x3c]; List list; Pool<Node> pool; };
extern "C" {
Node* fn_80242E24(Node*, Owner*);
extern S32 lbl_803D525C[];
}
static inline Node* Take(Pool<Node>& p) { return p.Alloc(); }
extern "C" Node* fn_802474DC(Owner* o)
{
    Node* n = Take(o->pool);
    if (n) n = fn_80242E24(n, o);
    if (n) {
        o->list.AddTail(n);
        n->stamp = lbl_803D525C[0];
    }
    return n;
}
