#ifndef GAME_INLINE_OCTREE_H
#define GAME_INLINE_OCTREE_H
// Members of the octree cells that read a stored cell, and the constructors that clear them.
#include "game/collision_shapes.h"

static inline OctreeNode** ChildLinks(const OctreeNode* node) { return (OctreeNode**)((char*)node + (node->count * 4 + 4)); }
// The children of a stored cell, 0 where there is none.
static inline void GetChildren(const OctreeNode* node, GP(OctreeNode)* to)
{
    unsigned bits = node->children;
    OctreeNode** from = ChildLinks(node);
    for (int i = 0; i < 8; i++, bits >>= 1) {
        if (bits & 1) to[i] = *from++;
        else to[i] = 0;
    }
}

inline void OctreeBranch::Load(const OctreeNode* node)
{
    SetCount(node->count);
    SetTriangles((char*)node + 4);
    GetChildren(node, children);
}
inline void OctreeBranch::Unpack(const OctreeNode* node)
{
    if (node) {
        SetCount(node->count);
        SetTriangles((char*)node + 4);
        unsigned bits = node->children;
        OctreeNode** from = ChildLinks(node);
        GP(OctreeNode)* to = children;
        for (int i = 0; i < 8; i++, bits >>= 1) {
            if (bits & 1) to[i] = *from++;
            else to[i] = 0;
        }
    } else {
        count = 0;
        for (int i = 0; i < 8; i++) children[i] = 0;
    }
}
inline OctreeBranch::OctreeBranch(const OctreeNode* node) { Unpack(node); }
inline OctreeBranch& OctreeBranch::operator=(const OctreeBranch& o)
{
    count = o.count;
    triangles = o.triangles;
    for (int i = 0; i < 8; i++) children[i] = o.children[i];
    return *this;
}
inline OctreeCell::OctreeCell() : OctreeBranch(0) {}
inline OctreePath::OctreePath() { top = 0; }

#endif
