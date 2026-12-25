// ppcdiff-run: PPC_RET=fn_8028D180=0 PPC_FEWVALS=2
// ppcdiff-coverage: the pool-size-0 creation path is not compared: the original then links the block through first/last registers (r21/r22) it never set (undefined behaviour, garbage free-list head); ours uses 0. See docs/for_port.md
// ppcdiff-run: PPC_RET=fn_8028D180=1 PPC_POKE=0x803D70A0=0x81000000,0x81000010=0,0x81000018=0,0x81000014=3,0x81000000=0
// ppcdiff-run: PPC_RET=fn_8028D180=1,fn_8028D180=1,fn_802A1768=0x83000000 PPC_POKE=0x803D70A0=0x81000000,0x81000010=0,0x81000018=0,0x81000014=2,0x81000000=0x82000000,0x81000004=0x82000000
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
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
struct Node { GP(Node) next; GP(Node) nxt; char pad[0x9c - 8]; };
struct List {
    GP(Node) head; GP(Node) tail; S32 owns; S32 count;
    void AddTail(Node* n)
    {
        if (!head) {
            tail = n;
            head = n;
            n->nxt = 0;
            n->next = 0;
        } else {
            n->nxt = 0;
            n->next = tail;
            tail->nxt = n;
            tail = n;
        }
        count++;
    }
};
struct Mgr { List list; Pool<Node> pool; };
extern "C" {
extern GP(Mgr) lbl_803D70A0[];
int fn_8028D180(void*, int*, int*);  // out a2=1 a3=1
Node* fn_802A1768(Node*);
int fn_8028E894(int, int);
void fn_802A1900(Node*, int, int, int, int);
}
static inline Node* Construct(Node* n)
{
    if (!n) return 0;
    return fn_802A1768(n);
}
static inline Node* Create(Mgr* m)
{
    Node* n = Construct(m->pool.Alloc());
    if (n) m->list.AddTail(n);
    return n;
}
extern "C" Node* fn_802A1054(void* a1, int a2, int a3)
{
    int A;
    int B;
    if (!fn_8028D180(a1, &A, &B)) return 0;
    Node* n = Create(lbl_803D70A0[0]);
    if (!n) return 0;
    fn_802A1900(n, fn_8028E894(A, B), A, a2, a3);
    return n;
}
