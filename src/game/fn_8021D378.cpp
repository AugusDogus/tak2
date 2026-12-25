#include "port/types.h"
#include "game/vtab.h"
#include "game/array.h"
extern "C" void Rect__SetFromAabbXZ(F32* rect, F32* poly);
// 2D (XZ) region: rectangle, origin + size, or a polygon converted by Rect__SetFromAabbXZ.
struct V3 { F32 x, y, z; };
struct QBox { F32 x0, z0, x1, z1; };
struct Region2 {
    S32 type;
    QBox box;
    V3 o;
    V3 size;
    F32 poly[7];
    void Update() {
        switch (type) {
        case 1: {
            QBox& b = box;
            const V3& p = o;
            const V3& s = size;
            if (s.x >= 0.0f) { b.x0 = p.x; b.x1 = p.x + s.x; }
            else { b.x0 = p.x + s.x; b.x1 = p.x; }
            if (s.z >= 0.0f) { b.z0 = p.z; b.z1 = p.z + s.z; }
            else { b.z0 = p.z + s.z; b.z1 = p.z; }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&box.x0, poly);
            break;
        }
    }
    Region2& Ref() { Update(); return *this; }
    Region2* Updated() { Update(); return this; }
};
struct Shape;
struct QNode;
extern "C" void SpatialTree__CollectEntriesOverlappingBounds(QNode*, Array<GP(Shape)>*, QBox*);
struct QItem {
    char pad[0x14];
    GP(Shape) obj;
    char pad2[4];
    GP(QItem) next;
};
// Quadtree node; results array at +0x5c in the root.
struct QNode {
    F32 x0, z0, x1, z1;
    GP(QItem) items;
    char pad[0xc];
    GP(QNode) kids[4];
    char pad2[0x2c];
    Array<GP(Shape)> results;

    bool Overlaps(const QBox* r) const {
        return x1 >= r->x0 && x0 <= r->x1 && z0 <= r->z1 && z1 >= r->z0;
    }
    void Query(Array<GP(Shape)>* out, QBox* r) {
        if (Overlaps(r)) {
            for (QItem* it = items; it; it = it->next) out->Add(it->obj);
            if (kids[0]) SpatialTree__CollectEntriesOverlappingBounds(kids[0], out, r);
            if (kids[1]) SpatialTree__CollectEntriesOverlappingBounds(kids[1], out, r);
            if (kids[2]) SpatialTree__CollectEntriesOverlappingBounds(kids[2], out, r);
            if (kids[3]) SpatialTree__CollectEntriesOverlappingBounds(kids[3], out, r);
        }
    }
};
static inline S32 Count(const Array<GP(Shape)>& a) { return a.count; }
static inline GP(Shape)& At(const Array<GP(Shape)>& a, int i) { return a.data[i]; }
struct QTree {
    GP(QNode) root;
    // &At(.., 0): the inline element access is needed for the retail order of the null case
    void Find(GP(GP(Shape))& list, QBox* r, S32& n) {
        QNode* q = root;
        q->results.Clear();
        q->Query(&q->results, r);
        n = Count(q->results);
        list = n ? &At(q->results, 0) : 0;
    }
    S32 Get(GP(GP(Shape))& list, Region2& r) { S32 n; Find(list, &r.Updated()->box, n); return n; }
};
// Mask test of the caster's type.
struct TypeId { U32 value, mask; };
extern "C" U32 kLayer1FBFFFFF;
struct Caster {
    U32 type;
    char p4[0x10];
    U32 hitsA, hitsB;
    char p1c[0x14];
    virtual int GetRegion(Region2* r);
    VS5(a)
    virtual void Begin();
    virtual void End();
    bool Is(const TypeId& t) const { return ((type & t.mask) ^ t.value) == 0; }
    bool HitsA() const { return (hitsA & kLayer1FBFFFFF) != 0; }
    bool HitsB() const { return (hitsB & kLayer1FBFFFFF) != 0; }
};
struct Result;
struct Hit { char p0[0x20]; GP(Result) owner; S32 f24; GP(Hit) next; S32 f2c, f30; };
struct Result {
    char p0[0x14];
    GP(Hit) head;
    void Add(Hit* h, int flag)
    {
        Hit* n = head;
        h->owner = this;
        h->f24 = 0;
        h->next = n;
        h->f30 = flag;
        head = h;
    }
};
struct World { char p0[0x38]; char dyn[0x1050]; char sta[0x5c]; QTree tree; };
extern "C" {
extern TypeId lbl_803C5C7C[];
void Profiler_Start(int);
void Profiler_Stop(int);
Hit* fn_8021EC98(Caster*, void*, void*);
}
// Casts against the shapes the quadtree returns for the region, then against the two fixed lists.
extern "C" void CCollisionMgr_Cast(World* w, Result* res, void* ctx, Caster* c)
{
    Profiler_Start(4);
    bool prep = false;
    if (c->Is(lbl_803C5C7C[0])) prep = true;
    if (prep) c->Begin();
    int useTree = 0;
    if (c->HitsA() || c->HitsB()) useTree = 1;
    Region2 r;
    if (useTree && c->GetRegion(&r)) {
        GP(GP(Shape)) list;
        int n = w->tree.Get(list, r);
        for (int i = 0; i < n; i++) {
            Hit* h = fn_8021EC98(c, list[i], ctx);
            if (h) res->Add(h, 1);
        }
    }
    Hit* h = fn_8021EC98(c, w->sta, ctx);
    if (h) res->Add(h, 1);
    h = fn_8021EC98(c, w->dyn, ctx);
    if (h) res->Add(h, 1);
    if (prep) c->End();
    Profiler_Stop(4);
}
