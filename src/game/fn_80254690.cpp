// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8023E000=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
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
    void Init(int c)
    {
        if (n == 0) blocks = new Array<GP(T)>(1, 0);
        else blocks = new Array<GP(T)>(8, 4);
        Grow(c);
    }
    int Grow(int c)
    {
        GP(T) blk = PORT_NEW_ARR(T, c);
        if (!blk || !blocks->Add(blk)) return 0;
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
        if (!head) { if (!n || !Grow(n)) return 0; }
        T* p = head;
        head = p->next;
        return p;
    }
};
struct Link;
struct LinkList {
    GP(Link) head;
    GP(Link) tail;
    S32 f8;
    S32 count;
};
struct Group {
    char pad0[0x10];
    LinkList list;
};
// Pool node that ties an object to the group it was spawned by.
struct Link {
    F32 x, y, z, w;
    GP(Group) group;
    GP(void) obj;
    GP(Link) prev;
    GP(Link) next;
    Link(void* o)
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 0.0f;
        group = 0;
        obj = o;
    }
};
// A Link while it is on the free list.
struct FreeLink {
    GP(FreeLink) next;
    char pad4[0x1c];
};
inline int IsNull(void* p) { return p == 0; }
struct LinkRef {
    GP(Array<GP(Link)>) a;
    S32 owns;
    int Add(Link* l) { return a->Add(l); }
};
struct Spawner {
    char pad0[0x40];
    Pool<FreeLink> pool;
    LinkRef links;
    // Gives a new object its link.
    void Track(void* obj)
    {
        void* mem = pool.Alloc();
        Link* l = (Link*)mem;
        if (IsNull(l)) return;
        new (l) Link(obj);
        links.Add(l);
        l = 0;   // the array owns it now
    }
};
struct World {
    char pad0[0x10e4];
    GP(Spawner) spawner;
};
struct Stage;
extern "C" {
extern GP(World) lbl_80405750;
extern GP(Stage) lbl_80405778;
}
extern "C" {
int fn_8023E000(void* list, void* obj, void* to);
void fn_80246AA8(void*, void*);
}
struct Entry {
    GP(void) obj;
    char pad4[0x10];
    GP(Entry) next;
};
struct ObjList {
    GP(Entry) head;
    S32 f4, f8;
};
struct Stage {
    char pad0[0x14];
    ObjList l14, l20, l2c, l38, l44, l50, l5c, l68, l74;
    char groups[4];
};
// Moves the object between the stage lists and gives it its link in the world.
extern "C" void fn_80254690(Stage* o, void* obj)
{
    fn_8023E000(&o->l20, obj, &o->l2c);
    if (fn_8023E000(&o->l50, obj, &o->l5c)) return;
    fn_8023E000(&o->l38, obj, &o->l44);
    fn_80246AA8(lbl_80405778->groups, obj);
    lbl_80405750->spawner->Track(obj);
}
