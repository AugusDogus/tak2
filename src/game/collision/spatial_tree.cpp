// The quadtree of the moving entities: puts an entry into the smallest node that holds it, and moves the entries when the
// entities have moved. The functions are Insert, Sink and Rebalance of game/spatial_tree.h written out: calls of these give other code.
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"
#include "game/spatial_tree.h"

// Puts an entry into the smallest node below this one that holds it. Makes nodes down to minArea.
extern "C" int SpatialTree__InsertEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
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
extern "C" void SpatialTree__SinkEntry(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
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
        if (r.Contains(entry->rect)) {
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
