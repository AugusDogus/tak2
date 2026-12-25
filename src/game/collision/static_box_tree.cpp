// Quadtrees of the static scenery boxes: loading them from the level file and collecting the boxes near a segment or in a rectangle.
#include "game/functions.h"
#include "game/collision.h"
#include "game/byte_order.h"
#include "game/pool.h"

// Head of the section in the level file. The trees of all layers follow it.
struct QuadtreeFile {
    U32 version;
    U32 sizes[32];              // bytes of the tree of each layer, 0: no tree
    U32 unk_84[7];
};
SIZE_CHECK(QuadtreeFile, 0xA0);

// Turns an offset from base into a pointer.
template <class T> static inline void Relocate(T** p, void* base) { *p = (T*)((int)base + (int)*p); }

// Clips the ray start + dir * t, seen from above, to the rectangle; false if it misses it.
static inline bool ClipRay(const RectXZ& r, const Vec3f& start, const Vec3f& dir, float& t0, float& t1)
{
    if (IsZero(dir.x, 1.0f)) {
        if (start.x < r.minX || start.x > r.maxX) return false;
        t0 = -kFarT;
        t1 = 3.39e-38f;     // sic, the minus sign is wrong: a ray without x movement only hits at its start
    } else {
        float inv = 1.0f / dir.x;
        if (!(inv < 0.0f)) {
            t0 = (r.minX - start.x) * inv;
            t1 = (r.maxX - start.x) * inv;
        } else {
            t0 = (r.maxX - start.x) * inv;
            t1 = (r.minX - start.x) * inv;
        }
    }
    if (IsZero(dir.z, 1.0f)) {
        return !(start.z < r.minZ) && start.z <= r.maxZ;
    } else {
        float inv = 1.0f / dir.z;
        float a, b;
        if (!(inv < 0.0f)) {
            a = (r.minZ - start.z) * inv;
            b = (r.maxZ - start.z) * inv;
        } else {
            a = (r.maxZ - start.z) * inv;
            b = (r.minZ - start.z) * inv;
        }
        if (a > t1 || !(b >= t0)) return false;
        if (!(a <= t0)) t0 = a;
        if (!(b >= t1)) t1 = b;
        return true;
    }
}

TerrainQuadtree::~TerrainQuadtree() {}

extern "C" {
// Loads the quadtrees of a level file; 0 if it has none.
TerrainQuadtree* TerrainQuadtree__Load(DatabaseFile* file, U32* layers)
{
    int size;
    QuadtreeFile* data = (QuadtreeFile*)dblFindSection(kDataStaticBoxes, "1000", (DatabaseFile*)file, &size);
    if (data == 0) return 0;
    if (size == 0) return 0;
    char* trees = (char*)(data + 1);
    data->version = Swapped(data->version);
    for (int i = 0; i < 32; i++) Swap(data->sizes[i]);
    return TerrainQuadtree__Construct((TerrainQuadtree*)operator new(sizeof(TerrainQuadtree)), layers, data, trees);
}

// Collects the boxes near the segment from start to start + dir, in the layers that are switched on.
void TerrainQuadtree__QueryLine(TerrainQuadtree* self, StaticBoxArray* out, const Vec3f* start, const Vec3f* dir)
{
    for (int i = 0; i < self->count; i++) {
        TerrainQuadtree::Part* part = &self->parts[i];
        if (*self->layers & part->layer) StaticBoxNode__CollectLine(part->root, out, start, dir);
    }
}

// Collects the boxes near the rectangle, in the layers that are switched on.
void TerrainQuadtree__QueryRect(TerrainQuadtree* self, StaticBoxArray* out, const RectXZ* rect)
{
    for (int i = 0; i < self->count; i++) {
        TerrainQuadtree::Part* part = &self->parts[i];
        if (*self->layers & part->layer) StaticBoxNode__CollectRect(part->root, out, rect);
    }
}

TerrainQuadtree* TerrainQuadtree__Construct(TerrainQuadtree* self, U32* layers, QuadtreeFile* file, char* trees)
{
    self->layers = layers;
    self->count = 0;
    char* tree = trees;
    U32* size = (U32*)file;     // one word before the size of the layer
    for (int i = 0; i < 32; i++, size++) {
        if (size[1] != 0) {
            self->parts[self->count].root = (StaticBoxNode*)tree;
            self->parts[self->count].layer = 1 << i;
            StaticBoxNode__Load(self->parts[self->count].root);
            tree += size[1];
            self->count++;
        }
    }
    return self;
}

// Collects the boxes of every node that the segment from start to start + dir crosses, seen from above.
void StaticBoxNode__CollectLine(StaticBoxNode* node, StaticBoxArray* out, const Vec3f* start, const Vec3f* dir)
{
    float t0, t1;
    if (!ClipRay(node->rect, *start, *dir, t0, t1)) return;
    if (t0 > 1.0f) return;
    if (t1 < 0.0f) return;
    int count = node->count;
    if (count) {
        StaticBox** slot = out->Alloc(count);
        if (!slot) return;
        for (unsigned i = 0; i < node->count; i++) *slot++ = &node->boxes[i];
    }
    if (node->children[0]) StaticBoxNode__CollectLine(node->children[0], out, start, dir);
    if (node->children[1]) StaticBoxNode__CollectLine(node->children[1], out, start, dir);
    if (node->children[2]) StaticBoxNode__CollectLine(node->children[2], out, start, dir);
    if (node->children[3]) StaticBoxNode__CollectLine(node->children[3], out, start, dir);
}

// Not in retail, see collision_mgr.cpp: the middle of the node and a quarter of its area.
float StaticBoxNode__Dropped1(const StaticBoxNode* node, F32* x, F32* z)
{
    *x = (node->rect.minX + node->rect.maxX) * 0.5f;
    *z = (node->rect.minZ + node->rect.maxZ) * 0.5f;
    return node->rect.Width() * node->rect.Depth() * 0.25f;
}
// Not in retail, see collision_mgr.cpp: whether the box is too small to be hit.
int StaticBox__Dropped1(const StaticBox* box) { return LenSq(box->Half()) < 1e-7f || box->radius < 1e-5f; }

// Collects the boxes of every node that overlaps the rectangle.
void StaticBoxNode__CollectRect(StaticBoxNode* node, StaticBoxArray* out, const RectXZ* rect)
{
    if (!node->rect.Overlaps(rect)) return;
    int count = node->count;
    if (count) {
        StaticBox** slot = out->Alloc(count);
        if (!slot) return;
        for (unsigned i = 0; i < node->count; i++) *slot++ = &node->boxes[i];
    }
    if (node->children[0]) StaticBoxNode__CollectRect(node->children[0], out, rect);
    if (node->children[1]) StaticBoxNode__CollectRect(node->children[1], out, rect);
    if (node->children[2]) StaticBoxNode__CollectRect(node->children[2], out, rect);
    if (node->children[3]) StaticBoxNode__CollectRect(node->children[3], out, rect);
}

// Byte-swaps a node with its boxes and children, and turns its offsets into pointers.
void StaticBoxNode__Load(StaticBoxNode* node)
{
    node->rect.minX = Swapped(node->rect.minX);
    node->rect.minZ = Swapped(node->rect.minZ);
    node->rect.maxX = Swapped(node->rect.maxX);
    node->rect.maxZ = Swapped(node->rect.maxZ);
    for (int i = 0; i < 4; i++) Swap((U32&)node->children[i]);
    node->boxes = (StaticBox*)Swapped((S32)node->boxes);
    node->count = Swapped(node->count);
    if (node->boxes) {
        Relocate(&node->boxes, node);
        for (unsigned i = 0; i < node->count; i++) StaticBox__Load(&node->boxes[i]);
    }
    if (node->children[0]) {
        Relocate(&node->children[0], node);
        StaticBoxNode__Load(node->children[0]);
    }
    if (node->children[1]) {
        Relocate(&node->children[1], node);
        StaticBoxNode__Load(node->children[1]);
    }
    if (node->children[2]) {
        Relocate(&node->children[2], node);
        StaticBoxNode__Load(node->children[2]);
    }
    if (node->children[3]) {
        Relocate(&node->children[3], node);
        StaticBoxNode__Load(node->children[3]);
    }
}

// Byte-swaps a box and points it to its own frame.
void StaticBox__Load(StaticBox* box)
{
    if (Swapped(box->type) != kShapeObb) return;
    box->material = Swapped(box->material);
    Swap(box->ownPos);
    Mtx33* rot = &box->ownRot;
    box->ownRot.m[0] = Swapped(box->ownRot.m[0]);
    box->ownRot.m[1] = Swapped(box->ownRot.m[1]);
    box->ownRot.m[2] = Swapped(box->ownRot.m[2]);
    box->ownRot.m[3] = Swapped(box->ownRot.m[3]);
    box->ownRot.m[4] = Swapped(box->ownRot.m[4]);
    box->ownRot.m[5] = Swapped(box->ownRot.m[5]);
    box->ownRot.m[6] = Swapped(box->ownRot.m[6]);
    box->ownRot.m[7] = Swapped(box->ownRot.m[7]);
    box->ownRot.m[8] = Swapped(box->ownRot.m[8]);
    box->type = Swapped(box->type);
    Swap(box->box.lo);
    Swap(box->box.hi);
    box->radius = Swapped(box->radius);
    box->rot = rot;
    box->pos = &box->ownPos;
}

// Draws the edges of a shape if it is an oriented box.
void CollisionShape__DebugDraw(CollisionShape* shape, int color)
{
    if (shape->type == kShapeObb) OrientedBox__DebugDraw((ObbShape*)shape, color);
}
}
