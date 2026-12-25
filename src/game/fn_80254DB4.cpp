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
        count = 0;
        cap = c;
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
        if (!head) {
            if (!n || !Grow(n)) return 0;
        }
        T* p = head;
        head = p->next;
        return p;
    }
    void Free(T* p)
    {
        p->next = head;
        head = p;
    }
};
struct Shape;
struct Item;
struct Node;
// XZ rectangle.
struct Rect {
    F32 x0, z0, x1, z1;
    Rect() {}
    Rect(float a, float b, float c, float d) { x0 = a; z0 = b; x1 = c; z1 = d; }
    void Set(float a, float b, float c, float d) { x0 = a; z0 = b; x1 = c; z1 = d; }
    float MidX() const { return (x0 + x1) * 0.5f; }
    float MidZ() const { return (z0 + z1) * 0.5f; }
    float W() const { return x1 - x0; }
    float H() const { return z1 - z0; }
    float Area() const { return W() * H(); }
    bool Contains(const Rect& o) const { return o.x0 >= x0 && o.x1 <= x1 && o.z0 >= z0 && o.z1 <= z1; }
};
struct ItemList {
    GP(Item) head;
    GP(Item) tail;
    S32 f8;
    S32 count;
    ItemList() { tail = 0; head = 0; f8 = 0; count = 0; }
    void AddTail(Item* n);
    void Remove(Item* n);
};
// Ties a shape to the node that holds it.
struct Item {
    Rect box;
    GP(Node) owner;
    GP(Shape) obj;
    GP(Item) prev;
    GP(Item) next;
    void SetBox(const Rect& r) { box.Set(r.x0, r.z0, r.x1, r.z1); }
};
inline void ItemList::AddTail(Item* n)
{
    if (!head) {
        tail = n;
        head = n;
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = 0;
        n->prev = tail;
        tail->next = n;
        tail = n;
    }
    count++;
}
inline void ItemList::Remove(Item* n)
{
    if (head == n) head = n->next;
    else n->prev->next = n->next;
    if (tail == n) tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    count--;
}
struct FreeNode {
    GP(FreeNode) next;
    char pad4[0x2c];
};
struct FreeItem {
    GP(FreeItem) next;
    char pad4[0x1c];
};
typedef Pool<FreeNode> NodePool;
extern "C" {
int fn_80257860(Node* n, NodePool* pool, float minArea, Item* it);
void fn_80257F24(Node* n, NodePool* pool, float minArea, Item* it);
void fn_802585E4(Node* n, NodePool* pool, float minArea, Node* parent);
}
struct Node {
    Rect box;
    ItemList items;
    GP(Node) kids[4];
    Node* Kid(int q) const { return kids[q]; }
    // Quadrant of the middle of a rectangle.
    int Quadrant(const Rect& r) const
    {
        float cx = box.MidX();
        float x = r.MidX();
        float cz = box.MidZ();
        float z = r.MidZ();
        if (!(x <= cx)) {
            if (!(z <= cz)) return 0;
            return 3;
        }
        if (!(z <= cz)) return 1;
        return 2;
    }
    Rect Quarter(int quad) const
    {
        float half = (box.x1 - box.x0) * 0.5f;
        float x, z;
        switch (quad) {
        case 0:
            x = box.MidX() + half * 0.25f;
            z = box.MidZ() + half * 0.25f;
            break;
        case 1:
            x = box.MidX() - half * 0.25f;
            z = box.MidZ() + half * 0.25f;
            break;
        case 2:
            x = box.MidX() - half * 0.25f;
            z = box.MidZ() - half * 0.25f;
            break;
        case 3:
            x = box.MidX() + half * 0.25f;
            z = box.MidZ() - half * 0.25f;
            break;
        }
        float h = half * 0.5f;
        Rect t(x - h, z - h, x + h, z + h);
        return t;
    }
    static Node* New(NodePool* pool)
    {
        void* mem = pool->Alloc();
        if (!mem) return 0;
        return new (mem) Node;
    }
    static Node* Create(NodePool* pool, const Rect& r, float minArea)
    {
        if (r.Area() < minArea) return 0;
        Node* n = New(pool);
        if (!n) return 0;
        n->box.Set(r.x0, r.z0, r.x1, r.z1);
        n->kids[3] = 0;
        n->kids[2] = 0;
        n->kids[1] = 0;
        n->kids[0] = 0;
        return n;
    }
    // Puts an item into the smallest node that holds it, making nodes down to minArea (one level of fn_80257860).
    int Insert(NodePool* pool, float minArea, Item* it)
    {
        int quad = Quadrant(it->box);
        Rect r = Quarter(quad);
        if (r.Contains(it->box)) {
            if (!Kid(quad)) kids[quad] = Create(pool, r, minArea);
            if (Kid(quad)) {
                return fn_80257860(Kid(quad), pool, minArea, it);
            }
        }
        it->owner = this;
        items.AddTail(it);
        return 1;
    }
    // One level of fn_80257F24.
    void Sink(NodePool* pool, float minArea, Item* it)
    {
        int quad = Quadrant(it->box);
        Rect r = Quarter(quad);
        if (r.Contains(it->box)) {
            if (!Kid(quad)) kids[quad] = Create(pool, r, minArea);
            if (Kid(quad)) {
                fn_80257F24(Kid(quad), pool, minArea, it);
                return;
            }
        }
        it->owner = this;
        items.AddTail(it);
    }
    // Hands an item that has left the box to the parent.
    int Leave(Node* parent, Item* it)
    {
        if (!box.Contains(it->box) && parent) {
            items.Remove(it);
            it->owner = parent;
            parent->items.AddTail(it);
            return 1;
        }
        return 0;
    }
    // One level of fn_802585E4 for the root.
    void Rebalance(NodePool* pool, float minArea, Node* parent)
    {
        if (kids[0]) fn_802585E4(kids[0], pool, minArea, this);
        if (kids[1]) fn_802585E4(kids[1], pool, minArea, this);
        if (kids[2]) fn_802585E4(kids[2], pool, minArea, this);
        if (kids[3]) fn_802585E4(kids[3], pool, minArea, this);
        Item* next;
        for (Item* it = items.head; it; it = next) {
            next = it->next;
            if (Leave(parent, it)) continue;
            int quad = Quadrant(it->box);
            Rect r = Quarter(quad);
            if (r.Contains(it->box)) {
                if (!Kid(quad)) kids[quad] = Create(pool, r, minArea);
                if (Kid(quad)) {
                    items.Remove(it);
                    Kid(quad)->Sink(pool, minArea, it);
                }
            }
        }
        // Empty children go back to the pool.
        Node* k = kids[0];
        if (k && !k->kids[0] && !k->kids[1] && !k->kids[2] && !k->kids[3] && !k->items.head) {
            pool->Free((FreeNode*)(void*)k);
            kids[0] = 0;
        }
        k = kids[1];
        if (k && !k->kids[0] && !k->kids[1] && !k->kids[2] && !k->kids[3] && !k->items.head) {
            pool->Free((FreeNode*)(void*)k);
            kids[1] = 0;
        }
        k = kids[2];
        if (k && !k->kids[0] && !k->kids[1] && !k->kids[2] && !k->kids[3] && !k->items.head) {
            pool->Free((FreeNode*)(void*)k);
            kids[2] = 0;
        }
        k = kids[3];
        if (k && !k->kids[0] && !k->kids[1] && !k->kids[2] && !k->kids[3] && !k->items.head) {
            pool->Free((FreeNode*)(void*)k);
            kids[3] = 0;
        }
    }
};
extern "C" void Rect__SetFromAabbXZ(F32* rect, F32* poly);
// 2D (XZ) region: rectangle, origin + size, or a polygon converted by Rect__SetFromAabbXZ.
struct V3 { F32 x, y, z; };
struct Region2 {
    S32 type;
    Rect box;
    V3 o;
    V3 size;
    F32 poly[7];
    void Update()
    {
        F32* corners = poly;
        switch (type) {
        case 1: {
            Rect& b = box;
            const V3& p = o;
            const V3& s = size;
            if (s.x >= 0.0f) { b.x0 = p.x; b.x1 = p.x + s.x; }
            else { b.x0 = p.x + s.x; b.x1 = p.x; }
            if (s.z >= 0.0f) { b.z0 = p.z; b.z1 = p.z + s.z; }
            else { b.z0 = p.z + s.z; b.z1 = p.z; }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&box.x0, corners);
            break;
        }
    }
    const Rect& Bounds() { Update(); return box; }
};
extern "C" {
extern U32 kLayer20000000;
extern F32 lbl_803D5284[];
}
static inline int Test(U32 a, U32 b) { int f = 1; if (!(a & b)) f = 0; return f; }
#ifdef TAK2_HOST
struct Shape {
    char p0[0x14];
    U32 is, isNot, no, noNot;
    char p24[0xc];
    GP(char) vt;
    int GetRegion(Region2* r) { return PORT_FNAT(int, (char*, Region2*), vt, 0xc)((char*)this + PORT_F(S16, vt, 8), r); }
#else
struct Shape {
    char p0[0x14];
    U32 is, isNot, no, noNot;
    char p24[0xc];
    virtual int GetRegion(Region2* r);
#endif
    int Passes() const
    {
        return (Test(is, kLayer20000000) || Test(isNot, ~kLayer20000000)) && !Test(no, kLayer20000000) && !Test(noNot, ~kLayer20000000);
    }
};
struct ItemRef {
    GP(Array<GP(Item)>) a;
    S32 owns;
    int Count() const { return a->count; }
    Item* Get(int i) const { return a->Get(i); }
};
// Quadtree root with its pools and the items of all shapes.
struct Tree {
    Node root;
    NodePool nodes;
    Pool<FreeItem> itemPool;
    ItemRef items;
    F32 minArea;
    // Puts an item into the tree or takes it out.
    void Place(Item* it, int in)
    {
        if (in) {
            if (!it->owner) root.Insert(&nodes, minArea, it);
        } else if (it->owner) {
            it->owner->items.Remove(it);
            it->owner = 0;
        }
    }
};
struct TreeRef {
    GP(Tree) t;
    void Update()
    {
        const ItemRef& items = t->items;
        int n = items.Count();
        for (int i = 0; i < n; i++) {
            Item* it = items.Get(i);
            PORT_TEMP0(Region2, region);
            Region2* r = &region;
            int has = it->obj->GetRegion(r);
            it->SetBox(r->Bounds());
            int in = 0;
            if (has && it->obj->Passes()) in = 1;
            t->Place(it, in);
        }
        t->root.Rebalance(&t->nodes, t->minArea, 0);
    }
};
struct World {
    char pad0[0x10e4];
    TreeRef tree;
};
extern "C" {
extern GP(World) gCollision;
void Profiler_Start(int id);
void Profiler_Stop(int id);
void fn_8023E1D0(void* list);
void fn_8023E234(void* list);
void fn_8023E2E8(void* list);
void fn_8023E34C(void* list);
void fn_8023E3A4(void* list);
void fn_80246FB4(void* groups, float dt);
}
struct Entry;
struct ObjList {
    GP(Entry) head;
    S32 f4, f8;
};
#ifdef TAK2_HOST
struct Part {
    S32 f0, f4;
    GP(char) vt;
    void Move() { PORT_FNAT(void, (char*), vt, 0x1c)((char*)this + PORT_F(S16, vt, 0x18)); }
    void Finish() { PORT_FNAT(void, (char*), vt, 0x2c)((char*)this + PORT_F(S16, vt, 0x28)); }
};
#else
struct Part {
    S32 f0, f4;
    virtual void v0();
    virtual void v1();
    virtual void Move();
    virtual void v3();
    virtual void Finish();
};
#endif
struct Actor : Part {
    S32 fc;
    GP(Actor) next;
};
struct Stage {
    char pad0[0x14];
    ObjList l14, l20, l2c, l38, l44, l50, l5c, l68, l74;
    char groups[0x24];
    Part a4;
    Part b0;
    GP(Actor) actors;
    Part* A() { return &a4; }
    Part* B() { return &b0; }
};
extern "C" void fn_80253F28(Stage* o);
// One step of the stage: the object lists, the physics groups, then the collision quadtree. The numbers are profiler sections.
extern "C" void CActorMgr_Advance(Stage* o)
{
    Profiler_Start(0x12);
    Profiler_Start(0x13);
    fn_8023E1D0(&o->l14);
    fn_80253F28(o);
    Profiler_Stop(0x13);
    Profiler_Start(0x14);
    fn_80246FB4(o->groups, lbl_803D5284[0]);
    Profiler_Stop(0x14);
    Profiler_Start(0x15);
    Profiler_Start(0x16);
    o->A()->Move();
    Profiler_Stop(0x16);
    Profiler_Start(0x17);
    Actor* a;
    for (a = o->actors; a; a = a->next) a->Move();
    Profiler_Stop(0x17);
    Profiler_Start(0x18);
    o->B()->Move();
    Profiler_Stop(0x18);
    Profiler_Stop(0x15);
    Profiler_Start(0x19);
    fn_8023E234(&o->l38);
    Profiler_Stop(0x19);
    Profiler_Start(0x21);
    fn_8023E2E8(&o->l14);
    Profiler_Stop(0x21);
    Profiler_Start(0x1a);
    o->A()->Finish();
    for (a = o->actors; a; a = a->next) a->Finish();
    o->B()->Finish();
    fn_8023E34C(&o->l5c);
    fn_8023E34C(&o->l20);
    Profiler_Stop(0x1a);
    Profiler_Start(0x1f);
    fn_80253F28(o);
    fn_8023E3A4(&o->l14);
    Profiler_Stop(0x1f);
    gCollision->tree.Update();
    Profiler_Stop(0x12);
}
