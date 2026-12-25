// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-plain: off a pool count of 0 makes the original store an uninitialised word as the pool head (NpGrow, see game/nodepool.h)
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_RET=fn_8023AAC0=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92000000,0x920010e4=0x92100000,0x92100044=4 PPC_RET=fn_8023AAC0=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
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
#include "math/vec.h"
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
extern "C" GP(World) lbl_80405750;

struct Object;
extern "C" {
extern S32 lbl_80405BBC;
int fn_8023AAC0(Object*, int);
}
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Box { Vec3f lo, hi; };
struct Mesh { char p0[0x14]; Box box; };
struct LodSet { GP(Mesh) s0; GP(Mesh) s1; union { GP(Mesh) s2; F32 d0; }; F32 d1; };
struct Inst {
    U8 b0, flags;
    U16 h2;
    char p4[0x78 - 4];
    union { GP(Mesh) mesh; GP(LodSet) lods; };
    // The mesh for distance d, none for special instances.
    Mesh* Lod(float d)
    {
        if (flags & 0x20) return 0;
        if (!(h2 & 4)) return mesh;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
};
// Box around the origin and its half diagonal.
struct Shape {
    F32 radius;
    Vec3f lo, hi;
    F32 half;
    void SetExtents(const Box* b)
    {
        Vec3f p = Abs(b->lo);
        Vec3f q = Abs(b->hi);
        hi = Max(p, q);
        lo = -hi;
    }
    void Fit(const Box* b)
    {
        if (b) {
            SetExtents(b);
            half = hi.Length();
        }
    }
};
struct Object {
    char p0[0x80];
    GP(Inst) inst;        // 0x80
    char p84[0x134 - 0x84];
    S32 mask;             // 0x134
    Shape shape;          // 0x138
};
// Set up the object: symmetric collision box from the bounds of its mesh, then a link in the spawner's list.
extern "C" int fn_802503A4(Object* o, int arg)
{
    if (!fn_8023AAC0(o, arg)) return 0;
    if (o->inst->Lod(0.0f)) o->shape.Fit(&o->inst->Lod(0.0f)->box);
    lbl_80405750->spawner->Track(o);
    o->mask = lbl_80405BBC;
    return 1;
}
