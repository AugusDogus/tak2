#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/array.h"

// 2D (XZ) query rectangle (see fn_8001C8D0).
struct Rect2 { F32 x0, z0, x1, z1; };

struct QItem {
    char pad[0x14];
    GP(char) obj;
    char pad2[4];
    GP(QItem) next;
};

// Quadtree node: bounds, item list, four children.
struct QNode {
    F32 x0, z0, x1, z1;
    GP(QItem) items;
    char pad[0xc];
    GP(QNode) kids[4];

    bool Overlaps(const Rect2* r) const {
        return x1 >= r->x0 && x0 <= r->x1 && z0 <= r->z1 && z1 >= r->z0;
    }
};

// Collect the objects of this node and its children overlapping the rectangle.
extern "C" void fn_8002E788(QNode* n, Array<GP(char)>* out, Rect2* r) {
    if (n->Overlaps(r)) {
        for (QItem* it = n->items; it; it = it->next) out->Add(it->obj);
        if (n->kids[0]) fn_8002E788(n->kids[0], out, r);
        if (n->kids[1]) fn_8002E788(n->kids[1], out, r);
        if (n->kids[2]) fn_8002E788(n->kids[2], out, r);
        if (n->kids[3]) fn_8002E788(n->kids[3], out, r);
    }
}
