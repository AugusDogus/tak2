// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=3 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=8 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=0,a1+0x1ac=8 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8025D7B4=0 PPC_POKE=a1+0x1b0=3,a1+0x1ac=3 PPC_SEEDSTUB=1 PPC_FEWVALS=3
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
struct Node { GP(Node) next; char pad[0x78 - 4]; };
struct Group;
struct Bank { char pad[0x180]; S32 owner; char pad2[4]; GP(Array<GP(Group)>) groups; char pad3[0x1c]; Pool<Node> pool; };
extern "C" {
int fn_8025D7B4(Bank*, int);
int fn_8026715C(int);
Group* fn_80269C70(Node*, int, int, int, int);
int fn_8025D08C(Bank*);
int fn_8025D044(Bank*);
void fn_801B77D8(const char*, ...);
extern char lbl_8038192C[], lbl_80381904[], lbl_80381928[];
}
extern "C" int fn_8025C378(Bank* o, int a, int b, int c)
{
    if (fn_8025D7B4(o, a)) return 1;
    Node* n = o->pool.Alloc();
    if (!n) return 0;
    Group* g = fn_80269C70(n, a, o->owner, b, fn_8026715C(c));
    o->groups->Add(g);
    fn_801B77D8(lbl_8038192C, a, b, fn_8025D08C(o), fn_8025D044(o), fn_8025D08C(o) > fn_8025D044(o) ? lbl_80381904 : lbl_80381928);
    return 1;
}
