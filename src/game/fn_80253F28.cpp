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
    T& Get(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data[i];
    }
    T* Slot(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data + i;
    }
    void RemoveAt(int i)
    {
        if (i >= 0) {
            if (i < count) goto ok;
            return;
        }
        i = count - 1;
    ok:
        T* p = data + i;
        int next = i + 1;
        int tail = count - next;
        if (tail > 0) memmove(p, p + 1, tail * sizeof(T));
        count--;
        if (clearOnFree)
            memset(data + count, 0, sizeof(T));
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
    void Free(T* p)
    {
        if (p) {
            p->next = head;
            head = p;
        }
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
struct Link;
struct LinkList {
    GP(Link) head;
    GP(Link) tail;
    S32 f8;
    S32 count;
    void Remove(Link* n);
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
inline void LinkList::Remove(Link* n)
{
    if (head == n) head = n->next;
    else n->prev->next = n->next;
    if (tail == n) tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    count--;
}
inline int IsNull(void* p) { return p == 0; }
struct LinkRef {
    GP(Array<GP(Link)>) a;
    S32 owns;
    int Count() const { return a->count; }
    int Add(Link* l) { return a->Add(l); }
    void Remove(int i)
    {
        if (owns) {
            GP(Link)* p = a->Slot(i);
            if (p) PORT_DELETE(*p);
        }
        a->RemoveAt(i);
    }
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
    // Drops the link of an object that goes away.
    void Forget(void* obj)
    {
        int n = links.Count();
        for (int i = 0; i < n; i++) {
            Link* l = links.a->Get(i);
            if (l->obj == obj) {
                if (l->group) {
                    l->group->list.Remove(l);
                    l->group = 0;
                }
                pool.Free((FreeLink*)(void*)l);
                links.Remove(i);
                return;
            }
        }
    }
};
struct World {
    char pad0[0x10e4];
    GP(Spawner) spawner;
};
extern "C" GP(World) gCollision;
extern "C" {
int fn_8023E000(void* list, void* obj, void* to);
void fn_8023E12C(void* list);
void fn_80246D68(void*, void*);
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
    Entry* Next(Entry* e)
    {
        if (e) return e->next;
        return head;
    }
    int Has(void* obj)
    {
        for (Entry* e = head; e; e = e->next)
            if (obj == e->obj) return 1;
        return 0;
    }
};
struct Stage {
    char pad0[0x14];
    ObjList l14, l20, l2c, l38, l44, l50, l5c, l68, l74;
    char groups[4];
};
// Carries out the queued removals (l74) and additions (l68).
extern "C" void fn_80253F28(Stage* o)
{
    Entry* e = 0;
    while ((e = o->l74.Next(e)) != 0) {
        void* obj = e->obj;
        if (fn_8023E000(&o->l38, obj, &o->l50)) continue;
        fn_8023E000(&o->l44, obj, &o->l5c);
        fn_80246D68(o->groups, obj);
        gCollision->spawner->Forget(obj);
    }
    fn_8023E12C(&o->l74);
    while ((e = o->l68.Next(e)) != 0) {
        void* obj = e->obj;
        if (fn_8023E000(&o->l50, obj, &o->l38)) continue;
        if (o->l38.Has(obj)) continue;
        fn_8023E000(&o->l5c, obj, &o->l44);
        fn_80246AA8(o->groups, obj);
        gCollision->spawner->Track(obj);
    }
    fn_8023E12C(&o->l68);
}
