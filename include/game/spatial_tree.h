#ifndef GAME_SPATIAL_TREE_H
#define GAME_SPATIAL_TREE_H
// The quadtree of the moving entities (SpatialTree in game/collision.h): its nodes, and the entries of the entities. The recursive
// functions are inline for the root in CActorMgr__Advance.
#include "game/collision.h"
#include "game/functions.h"
#include "game/pool.h"
#include "game/inline/placement_new.h"


extern "C" {
int SpatialTree__InsertEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry);
void SpatialTree__SinkEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry);
void SpatialTree__Rebalance(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialNode* parent);
}

// ---- Entries ----

inline SpatialEntry::SpatialEntry(CStageEntity* e)
{
    rect.Set(0.0f, 0.0f, 0.0f, 0.0f);
    node = 0;
    entity = e;
}
inline int IsNoEntry(const void* p) { return p == 0; }
// Gives an entity its entry. CActorMgr__Advance puts it into a node. The detour through `node` and IsNoEntry, and the last line, make the
// code come out right.
inline void AddEntry(SpatialTree* tree, CStageEntity* entity)
{
    void* node = tree->entryPool.Alloc();
    SpatialEntry* entry = (SpatialEntry*)node;
    if (IsNoEntry(entry)) return;
    new (entry) SpatialEntry(entity);
    tree->all.Add(entry);
    entry = 0;
}
// Takes the entry of an entity out of the tree and frees it.
inline void RemoveEntry(SpatialTree* tree, CStageEntity* entity)
{
    int count = tree->all.Count();
    for (int i = 0; i < count; i++) {
        SpatialEntry* entry = tree->all.Get(i);
        if (entry->entity == entity) {
            if (entry->node) {
                entry->node->entries.Remove(entry);
                entry->node = 0;
            }
            tree->entryPool.Free(entry);
            tree->all.Delete(i);
            return;
        }
    }
}

// ---- Steps for one node ----

inline float MidX(const RectXZ& r) { return (r.minX + r.maxX) * 0.5f; }
inline float MidZ(const RectXZ& r) { return (r.minZ + r.maxZ) * 0.5f; }
inline float Area(const RectXZ& r) { return r.Width() * r.Depth(); }

// Quadrant of the node with the middle of a rectangle: 0 has high x and high z, then counterclockwise.
inline int Quadrant(const SpatialNode* node, const RectXZ& r)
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
inline RectXZ ChildRect(const SpatialNode* node, int quadrant)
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
    r.Set(x - reach, z - reach, x + reach, z + reach);
    return r;
}
inline SpatialNode* NewNode(NodePool<SpatialNode>* pool)
{
    void* node = pool->Alloc();
    if (!node) return 0;
    return new (node) SpatialNode;
}
// A new node without children; 0 if it would be smaller than minArea.
inline SpatialNode* CreateNode(NodePool<SpatialNode>* pool, const RectXZ& r, float minArea)
{
    if (Area(r) < minArea) return 0;
    SpatialNode* node = NewNode(pool);
    if (!node) return 0;
    node->rect.Set(r.minX, r.minZ, r.maxX, r.maxZ);
    node->children[3] = 0;
    node->children[2] = 0;
    node->children[1] = 0;
    node->children[0] = 0;
    return node;
}
// Puts an entry into the smallest node below this one that holds it. Makes nodes down to minArea.
inline int SpatialTree__InsertEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
{
    int quadrant = Quadrant(node, entry->rect);
    RectXZ r = ChildRect(node, quadrant);
    if (r.Contains(entry->rect)) {
        if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
        if (node->children[quadrant]) return SpatialTree__InsertEntry(node->children[quadrant], pool, minArea, entry);
    }
    entry->node = node;
    node->entries.AddTail(entry);
    return 1;
}

// The same without a result, for entries that are in the tree already.
inline void SpatialTree__SinkEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
{
    int quadrant = Quadrant(node, entry->rect);
    RectXZ r = ChildRect(node, quadrant);
    if (r.Contains(entry->rect)) {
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
inline int Leave(SpatialNode* node, SpatialNode* parent, SpatialEntry* entry)
{
    if (!node->rect.Contains(entry->rect) && parent) {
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
inline void FreeNode(NodePool<SpatialNode>* pool, SpatialNode* node)
{
    pool->Link(node)->next = pool->Link(pool->head);
    pool->head = node;
}
// Moves the entries of a subtree to the nodes that fit them now, from the leaves up. Children that are empty afterwards go
// back to the pool.
inline void SpatialTree__Rebalance(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialNode* parent)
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
        if (r.Contains(entry->rect)) {
            if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
            if (node->children[quadrant]) {
                node->entries.Remove(entry);
                SpatialTree__SinkEntry(node->children[quadrant], pool, minArea, entry);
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
#endif
