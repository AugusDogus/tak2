#ifndef GAME_QTREE_H
#define GAME_QTREE_H
// Collision quadtree query types (from Sheep__MovingForward): Region2 rectangle, QNode::Query, QTree::Find.
#include "port/types.h"
#include "math/vec.h"
#include "game/array.h"
extern "C" void Rect__SetFromAabbXZ(float* rect, void* poly);

// 2D (XZ) region: rectangle, origin + size, or a polygon converted by Rect__SetFromAabbXZ.
struct Region2 {
    int type;
    float x0, z0, x1, z1;
    Vec3f o;
    Vec3f size;
    char poly[0x3c];

    Region2(const Vec3f& lo, const Vec3f& hi) {
        type = 0;
        x0 = lo.x;
        z0 = lo.z;
        x1 = hi.x;
        z1 = hi.z;
        // Update(), written out: g++ 2.95 will not inline it here and the game has no
        // out-of-line copy
        switch (*(volatile int*)&type) {
        case 1: {
            const Vec3f& p = o;
            const Vec3f& s = size;
            if (s.x >= 0.0f) { x0 = p.x; x1 = p.x + s.x; }
            else { x1 = p.x; x0 = p.x + s.x; }
            if (s.z >= 0.0f) { z0 = p.z; z1 = p.z + s.z; }
            else { z0 = p.z + s.z; z1 = p.z; }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&x0, poly);
            break;
        }
    }
    void Update() {
        switch (type) {
        case 1: {
            const Vec3f& p = o;
            const Vec3f& s = size;
            if (s.x >= 0.0f) { x0 = p.x; x1 = p.x + s.x; }
            else { x1 = p.x; x0 = p.x + s.x; }
            if (s.z >= 0.0f) { z0 = p.z; z1 = p.z + s.z; }
            else { z0 = p.z + s.z; z1 = p.z; }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&x0, poly);
            break;
        }
    }
};


struct QNode;
// The query functions take the region's float box (&r.x0), not the Region2 itself (Sheep__MovingForward, fn_80116428).
struct QBox { float x0, z0, x1, z1; };
extern "C" void SpatialTree__CollectEntriesOverlappingBounds(QNode*, Array<GP(char)>*, QBox*);

struct QItem {   // guest data
    char pad[0x14];
    GP(char) obj;
    char pad2[4];
    GP(QItem) next;
};

// Quadtree node; results array at +0x5c in the root.
struct QNode {   // guest data
    F32 x0, z0, x1, z1;
    GP(QItem) items;
    char pad[0xc];
    GP(QNode) kids[4];
    char pad2[0x2c];
    Array<GP(char)> results;

    bool Overlaps(const QBox* r) const {
        return x1 >= r->x0 && x0 <= r->x1 && z0 <= r->z1 && z1 >= r->z0;
    }
    void Query(Array<GP(char)>* out, QBox* r) {
        if (Overlaps(r)) {
            for (QItem* it = items; it; it = it->next) out->Add(it->obj);
            if (kids[0]) SpatialTree__CollectEntriesOverlappingBounds(kids[0], out, r);
            if (kids[1]) SpatialTree__CollectEntriesOverlappingBounds(kids[1], out, r);
            if (kids[2]) SpatialTree__CollectEntriesOverlappingBounds(kids[2], out, r);
            if (kids[3]) SpatialTree__CollectEntriesOverlappingBounds(kids[3], out, r);
        }
    }
};

struct ObjList {
    GP(char)* data;   // host-side view of the guest array (returned by value)
    int count;
};

struct QTree {   // guest data
    GP(QNode) root;
    ObjList Find(Region2* r) {
        QNode* n = root;
        Array<GP(char)>* out = &n->results;
        out->Clear();
        n->Query(out, (QBox*)&r->x0);
        ObjList l;
        l.count = out->count;
        l.data = l.count ? out->data : 0;
        return l;
    }
};

#endif
