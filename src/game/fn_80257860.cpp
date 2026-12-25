// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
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
        if (!head) {
            if (!n || !Grow(n)) return 0;
        }
        T* p = head;
        head = p->next;
        return p;
    }
};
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
    float Area() const { return (x1 - x0) * (z1 - z0); }
    bool Contains(const Rect& o) const { return o.x0 >= x0 && o.x1 <= x1 && o.z0 >= z0 && o.z1 <= z1; }
};
struct ItemList {
    GP(Item) head;
    GP(Item) tail;
    S32 f8;
    S32 count;
    ItemList() { tail = 0; head = 0; f8 = 0; count = 0; }
    void AddTail(Item* n);
};
struct Item {
    Rect box;
    GP(Node) owner;
    GP(void) obj;
    GP(Item) prev;
    GP(Item) next;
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
struct FreeNode {
    GP(FreeNode) next;
    char pad4[0x2c];
};
typedef Pool<FreeNode> NodePool;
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
};
// Puts an item into the smallest node that holds it, making nodes down to minArea.
extern "C" int fn_80257860(Node* n, NodePool* pool, float minArea, Item* it)
{
    int quad = n->Quadrant(it->box);
    Rect r = n->Quarter(quad);
    if (r.Contains(it->box)) {
        if (!n->Kid(quad)) n->kids[quad] = Node::Create(pool, r, minArea);
        if (n->Kid(quad)) {
            return fn_80257860(n->Kid(quad), pool, minArea, it);
        }
    }
    it->owner = n;
    n->items.AddTail(it);
    return 1;
}
