// The quadtree of the moving entities: puts an entry into the smallest node that holds it, and moves the entries when the
// entities have moved. CActorMgr__Advance contains the same steps for the root.
#define OWNS_80253DD4
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"

inline void* operator new(unsigned, void* p) { return p; }

// These two are the same as in game/pool.h, but with one condition for both failures: two tests give other registers.
template <> inline int NodePool<SpatialNode>::Grow(int c)
{
    SpatialNode* block = PORT_NEW_ARR(SpatialNode, c);
    if (!block || !blocks->Add(block)) return 0;
    SpatialNode* first;
    SpatialNode* last;
    SpatialNode* node = block;
    for (unsigned i = 0; i < (unsigned)c; i++) {
        if (i == 0) first = node;
        if ((int)i == c - 1) last = node;
        SpatialNode* next = node + 1;
        Link(node)->next = Link(next);
        node = next;
    }
    Link(last)->next = Link(head);
    head = first;
    return 1;
}
template <> inline SpatialNode* NodePool<SpatialNode>::Alloc()
{
    if (!blocks) Init(perBlock);
    if (!head) {
        if (!perBlock || !Grow(perBlock)) return 0;
    }
    SpatialNode* node = head;
    head = (SpatialNode*)(void*)Link(node)->next;
    return node;
}

extern "C" {
int SpatialTree__InsertEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry);
void SpatialTree__SinkEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry);
void SpatialTree__Rebalance(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialNode* parent);
}

static inline float MidX(const RectXZ& r) { return (r.minX + r.maxX) * 0.5f; }
static inline float MidZ(const RectXZ& r) { return (r.minZ + r.maxZ) * 0.5f; }
static inline void SetRect(RectXZ& r, float minX, float minZ, float maxX, float maxZ)
{
    r.minX = minX;
    r.minZ = minZ;
    r.maxX = maxX;
    r.maxZ = maxZ;
}
static inline float Width(const RectXZ& r) { return r.maxX - r.minX; }
static inline float Depth(const RectXZ& r) { return r.maxZ - r.minZ; }
static inline float Area(const RectXZ& r) { return Width(r) * Depth(r); }
static inline bool Contains(const RectXZ& r, const RectXZ& part)
{
    return part.minX >= r.minX && part.maxX <= r.maxX && part.minZ >= r.minZ && part.maxZ <= r.maxZ;
}

// Quadrant of the node with the middle of a rectangle: 0 has high x and high z, then counterclockwise.
static inline int Quadrant(const SpatialNode* node, const RectXZ& r)
{
    float midX = MidX(node->rect);
    float x = MidX(r);
    float midZ = MidZ(node->rect);
    float z = MidZ(r);
    if (x > midX) {
        if (z > midZ) return 0;
        return 3;
    }
    if (z > midZ) return 1;
    return 2;
}
// Rectangle of a child, half as wide as the node. Its middle is only an eighth of the width away from the middle of the
// node, so the four children overlap and do not reach the border.
static inline RectXZ ChildRect(const SpatialNode* node, int quadrant)
{
    float half = (node->rect.maxX - node->rect.minX) * 0.5f;
    float x, z;
    switch (quadrant) {
    case 0:
        x = MidX(node->rect) + half * 0.25f;
        z = MidZ(node->rect) + half * 0.25f;
        break;
    case 1:
        x = MidX(node->rect) - half * 0.25f;
        z = MidZ(node->rect) + half * 0.25f;
        break;
    case 2:
        x = MidX(node->rect) - half * 0.25f;
        z = MidZ(node->rect) - half * 0.25f;
        break;
    case 3:
        x = MidX(node->rect) + half * 0.25f;
        z = MidZ(node->rect) - half * 0.25f;
        break;
    }
    float reach = half * 0.5f;
    RectXZ r;
    SetRect(r, x - reach, z - reach, x + reach, z + reach);
    return r;
}
// The list of a node does not own its entries, unlike a List made by its default constructor.
struct EmptyNode {
    RectXZ rect;
    struct EntryList {
        GP(SpatialEntry) head;
        GP(SpatialEntry) tail;
        S32 owns;
        S32 count;

        EntryList() { tail = 0; head = 0; owns = 0; count = 0; }
    } entries;
    GP(SpatialNode) children[4];
};
static inline SpatialNode* NewNode(NodePool<SpatialNode>* pool)
{
    void* node = pool->Alloc();
    if (!node) return 0;
    return (SpatialNode*)new (node) EmptyNode;
}
// A new node without children; 0 if it would be smaller than minArea.
static inline SpatialNode* CreateNode(NodePool<SpatialNode>* pool, const RectXZ& r, float minArea)
{
    if (Area(r) < minArea) return 0;
    SpatialNode* node = NewNode(pool);
    if (!node) return 0;
    SetRect(node->rect, r.minX, r.minZ, r.maxX, r.maxZ);
    node->children[3] = 0;
    node->children[2] = 0;
    node->children[1] = 0;
    node->children[0] = 0;
    return node;
}
// One level of SpatialTree__SinkEntry.
static inline void Sink(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
{
    int quadrant = Quadrant(node, entry->rect);
    RectXZ r = ChildRect(node, quadrant);
    if (Contains(r, entry->rect)) {
        if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
        if (node->children[quadrant]) {
            SpatialTree__SinkEntry(node->children[quadrant], pool, minArea, entry);
            return;
        }
    }
    entry->node = node;
    node->entries.AddTail(entry);
}
// Hands an entry that has left the rectangle of its node to the parent.
static inline int Leave(SpatialNode* node, SpatialNode* parent, SpatialEntry* entry)
{
    if (!Contains(node->rect, entry->rect) && parent) {
        node->entries.Remove(entry);
        entry->node = parent;
        parent->entries.AddTail(entry);
        return 1;
    }
    return 0;
}
// A macro because an inline function computes the result first and tests it after that.
#define IS_UNUSED(node) \
    (!node->children[0] && !node->children[1] && !node->children[2] && !node->children[3] && !node->entries.head)
// NodePool::Free would run the destructor of the node.
static inline void FreeNode(NodePool<SpatialNode>* pool, SpatialNode* node)
{
    pool->Link(node)->next = pool->Link(pool->head);
    pool->head = node;
}

// Puts an entry into the smallest node below this one that holds it. Makes nodes down to minArea.
extern "C" int SpatialTree__InsertEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
{
    int quadrant = Quadrant(node, entry->rect);
    RectXZ r = ChildRect(node, quadrant);
    if (Contains(r, entry->rect)) {
        if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
        if (node->children[quadrant]) return SpatialTree__InsertEntry(node->children[quadrant], pool, minArea, entry);
    }
    entry->node = node;
    node->entries.AddTail(entry);
    return 1;
}

// The same without a result, for entries that are in the tree already.
extern "C" void SpatialTree__SinkEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
{
    int quadrant = Quadrant(node, entry->rect);
    RectXZ r = ChildRect(node, quadrant);
    if (Contains(r, entry->rect)) {
        if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
        if (node->children[quadrant]) {
            SpatialTree__SinkEntry(node->children[quadrant], pool, minArea, entry);
            return;
        }
    }
    entry->node = node;
    node->entries.AddTail(entry);
}

// Moves the entries of a subtree to the nodes that fit them now, from the leaves up. Children that are empty afterwards go
// back to the pool.
extern "C" void SpatialTree__Rebalance(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialNode* parent)
{
    if (node->children[0]) SpatialTree__Rebalance(node->children[0], pool, minArea, node);
    if (node->children[1]) SpatialTree__Rebalance(node->children[1], pool, minArea, node);
    if (node->children[2]) SpatialTree__Rebalance(node->children[2], pool, minArea, node);
    if (node->children[3]) SpatialTree__Rebalance(node->children[3], pool, minArea, node);
    SpatialEntry* next;
    for (SpatialEntry* entry = node->entries.head; entry; entry = next) {
        next = entry->next;
        if (Leave(node, parent, entry)) continue;
        int quadrant = Quadrant(node, entry->rect);
        RectXZ r = ChildRect(node, quadrant);
        if (Contains(r, entry->rect)) {
            if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
            if (node->children[quadrant]) {
                node->entries.Remove(entry);
                Sink(node->children[quadrant], pool, minArea, entry);
            }
        }
    }
    SpatialNode* child = node->children[0];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[0] = 0;
    }
    child = node->children[1];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[1] = 0;
    }
    child = node->children[2];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[2] = 0;
    }
    child = node->children[3];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[3] = 0;
    }
}
