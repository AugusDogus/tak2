#include "port/types.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
struct NodePool;
struct PoolMark {
    GP(void) node;
    GP(PoolMark) prev;
    GP(PoolMark) next;
    S32 top;
    S32 last;
    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    PoolMark() { Clear(); }
};
// The engine's stack-like pool; root is the bottom mark, marks the topmost one.
struct NodePool {
    GP(char) base;
    S32 owns;
    U32 size;
    S32 top;
    S32 last;
    U32 limit;
    S32 f18;
    PoolMark root;
    GP(PoolMark) marks;
    void Rewind()
    {
        top = marks->top;
        last = marks->last;
        limit = size;
    }
    NodePool()
    {
        base = 0;
        marks = &root;
        size = 0;
        limit = 0;
        Rewind();
    }
};
// Collision layers.
struct Bits {
    S32 v;
    Bits() {}
    void Clear() { v = 0; }
    Bits& operator=(const Bits& b) { v = b.v; return *this; }
    Bits& operator|=(const Bits& b) { v |= b.v; return *this; }
};
struct EntityId {
    S32 a, b, c, d;
    EntityId& operator=(const EntityId& o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; }
};
extern "C" {
extern char CStageEntity__vtable[], lbl_8037FD48[], lbl_8037FD18[], lbl_8037FC78[], lbl_8037FCA8[], lbl_8037FCE8[];
extern EntityId lbl_803C5C5C, kClass_40000000;
extern Bits kLayerNone, kLayerAll, lbl_80405BC0, lbl_80405BC4;
}
// Intrusive doubly linked list that can own its nodes.
struct ListBase {
    GP(void) head;
    GP(void) tail;
    S32 own;
    S32 count;
    ListBase() { tail = 0; head = 0; own = 1; count = 0; }
};
struct Shape {
    S32 kind;
    Shape(int k) { kind = k; }
};
struct Entity {
    EntityId id;
    Bits f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Shape) f28;
    GP(Shape) f2c;
    GP(void) vt;
    Entity(const EntityId& i)
    {
        vt = CStageEntity__vtable;
        id = i;
        f10.Clear(); f14.Clear(); f18.Clear(); f1c.Clear(); f20.Clear();
        f10 = kLayerNone;
        f14 = kLayerAll;
        f18 = kLayerNone;
        f1c = kLayerNone;
        f20 = kLayerNone;
        f24 = 1;
        f28 = 0;
        f2c = 0;
    }
    void SetShape(Shape* s)
    {
        f2c = s;
        f28 = 0;
        f24 = 0;
    }
};
struct Counter { S32 step, f4, f8; };
struct PartShape : Shape {
    GP(Counter) ids;
    ListBase ys;
    char p18[0x1018 - 0x18];
    S32 f1018;
    PartShape(Counter* c) : Shape(0), ids(c) { f1018 = 0; }
};
// The vtables are stored before the members are constructed.
struct PartsBase : Entity {
    PartsBase() : Entity(lbl_803C5C5C) { vt = lbl_8037FD48; }
};
struct Parts : PartsBase {
    PartShape shape;
    Parts(Counter* c) : shape(c)
    {
        f10 |= lbl_80405BC0;
        SetShape(&shape);
    }
};
struct Owner {
    GP(void) vt2;
    Owner() { vt2 = lbl_8037FD18; }
};
struct Filter {
    GP(void) vt;
    S32 f4, f8;
    Filter() { vt = lbl_8037FCE8; f8 = 0; }
    void Set(int a) { f4 = a; }
};
struct BodiesBase : Entity, Owner {
    GP(Counter) ids;
    BodiesBase(Counter* c) : Entity(kClass_40000000)
    {
        vt2 = lbl_8037FC78;
        vt = lbl_8037FCA8;
        ids = c;
    }
};
struct Bodies : BodiesBase {
    ListBase zs;
    Filter filter;
    char pe0[0x10e4 - 0x10e0];
    Bodies(Counter* c) : BodiesBase(c)
    {
        f10 |= lbl_80405BC4;
        filter.Set(0);
    }
};
struct QTree {
    GP(void) root;
    QTree() { root = 0; }
};
struct World {
    S32 f0;
    NodePool pool;
    Parts parts;
    Bodies bodies;
    QTree tree;
    ListBase xs;
    Counter ids;
    World();
};
extern "C" void fn_8021D368(World*);
inline World::World() : parts(&ids), bodies(&ids)
{
    ids.step = 1;
    fn_8021D368(this);
}
// Constructor of the collision world.
extern "C" World* CCollisionMgr_ctor(World* o) { return new (o) World; }
