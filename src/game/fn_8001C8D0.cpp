#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/array.h"
extern "C" {
extern GP(char) gCollision;
extern char gEvents[];   // message dispatcher
struct TypeId { U32 value, mask; };
extern TypeId kClass_Mover[];
void CEventDispatcher_SendTo(void*, int, int, void*, void*);
}
extern "C" void Rect__SetFromAabbXZ(F32* rect, F32* poly);
struct V3 { F32 x, y, z; };
// 2D (XZ) region: rectangle, origin + size, or a polygon converted by Rect__SetFromAabbXZ.
struct QBox {
    F32 x0, z0, x1, z1;
    void Set(float ax0, float az0, float ax1, float az1) { x0 = ax0; z0 = az0; x1 = ax1; z1 = az1; }
};
struct Region2 {
    S32 type;
    QBox box;
    V3 o;
    V3 size;
    F32 poly[7];
    void Update(F32* pts) {
        QBox& b = box;
        switch (type) {
        case 1: {
            const V3& p = o;
            const V3& s = size;
            if (s.x >= 0.0f) { b.x0 = p.x; b.x1 = p.x + s.x; }
            else { b.x0 = p.x + s.x; b.x1 = p.x; }
            if (s.z >= 0.0f) { b.z0 = p.z; b.z1 = p.z + s.z; }
            else { b.z0 = p.z + s.z; b.z1 = p.z; }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&b.x0, pts);
            break;
        }
    }
    Region2* Updated(F32* pts) { Update(pts); return this; }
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
    S32 Get(GP(GP(Shape))& list, Region2& r, F32* pts) { S32 n; Find(list, &r.Updated(pts)->box, n); return n; }
};

static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
static inline Shape* Rd(GP(Shape)* p) { return *p; }
static inline Vec3f operator-(const Vec3f& v, float s) { return Vec3f(v.x - s, v.y - s, v.z - s); }
static inline Vec3f operator+(const Vec3f& v, float s) { return Vec3f(v.x + s, v.y + s, v.z + s); }
static inline Vec3f operator-=(Vec3f& v, float s) { v = v - s; return v; }
static inline Vec3f operator+=(Vec3f& v, float s) { v = v + s; return v; }
struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};

// Script: send message 0x2007f to each object of type kClass_Mover (state 0x27) within
// half a unit of the caller and roughly in front of it (cos < 30 degrees).
extern "C" void Sheep__MovingForward(char* a) {
    char* self = F(char*, a, 0xc8);
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f fwd, lo, hi;
    fwd = F(Rot, self, 0x40).Fwd();
    lo = F(Vec3f, self, 0x34);
    hi = F(Vec3f, self, 0x34);
    lo -= 0.5f;
    hi += 0.5f;
    Region2 r;
    r.type = 0;
    QBox& box = r.box;
    box.Set(lo.x, lo.z, hi.x, hi.z);
    F32* pts = r.poly;
    GP(GP(Shape)) list;
    int n = ((QTree*)(gCollision + 0x10e4))->Get(list, r, pts);
    for (int i = 0; i < n; i++) {
        char* o = (char*)Rd(&list[i]);
        if (IsType(o, kClass_Mover) && F(int, o, 0x1fc) == 0x27) {
            Vec3f v = F(Vec3f, o, 0x34);
            Vec3f d;
            Vec3f t = v - p;
            d = t;
            d.Normalize();
            fwd.Normalize();
            if ((d * fwd).Ref().Sum() > 0.866f)
                CEventDispatcher_SendTo(gEvents, 0x2007f, 0, self, o);
        }
    }
}
