#ifndef GAME_AABB_PAIRS_H
#define GAME_AABB_PAIRS_H
// The pairs with an axis-aligned box, and the faces of the terrain that touch a shape. Not in collision.h, because the unit collision has
// them before the other pairs, all other units behind the rays.
#include "game/collision_shapes.h"

// Two axis-aligned boxes, vtable 0x8037FF08.
struct AabbAabbPair : CollisionPair {
    GP(AabbShape) a;            // 0x18
    GP(AabbShape) b;            // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24

    AabbAabbPair(MarkPool* p, AabbShape* x, AabbShape* y) : CollisionPair(p, kPairAabbAabb), a(x), b(y) { done = 0; }
    virtual ~AabbAabbPair();    // 0x80237A1C
};
SIZE_CHECK(AabbAabbPair, 0x28);

// Axis-aligned with oriented box, vtable 0x8037FEF0.
struct AabbObbPair : CollisionPair {
    GP(AabbShape) aabb;         // 0x18
    GP(ObbShape) obb;           // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24

    AabbObbPair(MarkPool* p, AabbShape* a, ObbShape* b) : CollisionPair(p, kPairAabbObb), aabb(a), obb(b) { done = 0; }
    int Test();
    virtual ~AabbObbPair();     // 0x80237A50
};
SIZE_CHECK(AabbObbPair, 0x28);

// Triangle that touches a box or a sphere. The normal and the points are only set for an oriented box, the numbers of the vertices and edges
// by MeshFaces__BuildVertices and MeshFaces__BuildEdges.
struct MeshFace {
    GP(TerrainTriangle) triangle;
    Vec3f normal;               // 0x04: in the frame of the box, like the points
    Vec3f points[3];            // 0x10
    S32 vertices[3];            // 0x34
    S32 edges[3];               // 0x40
};
SIZE_CHECK(MeshFace, 0x4C);

// Corner shared by the faces.
struct MeshVertex {
    Vec3f pos;                  // world
    Vec3f local;                // in the frame of the box
};
SIZE_CHECK(MeshVertex, 0x18);

// Edge shared by the faces, two vertex numbers.
struct MeshEdge {
    S32 a, b;
};

// The arrays of the faces, in the order in which the unit collision has their vtables.
typedef PooledArray<MeshEdge> MeshEdgeArray;
typedef PooledArray<MeshVertex> MeshVertexArray;
typedef PooledArray<MeshFace> MeshFaceArray;
SIZE_CHECK(MeshEdgeArray, 0x24);
SIZE_CHECK(MeshVertexArray, 0x24);
SIZE_CHECK(MeshFaceArray, 0x24);

// The triangles that touch a shape. Vertices and edges are filled in when they are asked for.
struct MeshFaces {
    S32 unk_00;                 // set to 5, never read
    GP(MarkPool) pool;          // 0x04
    S32 open;                   // 0x08: triangles are being added
    GP(PooledArray<MeshFace>) faces;        // 0x0C
    GP(PooledArray<MeshVertex>) vertices;   // 0x10
    GP(PooledArray<MeshEdge>) edges;        // 0x14

    MeshFaces() { unk_00 = 5; pool = 0; open = 0; faces = 0; vertices = 0; edges = 0; }
    int Count() const { if (faces) return faces->Count(); return 0; }
};
SIZE_CHECK(MeshFaces, 0x18);

// Axis-aligned box with the terrain meshes, vtable 0x8037FE90.
struct AabbMeshPair : CollisionPair {
    GP(AabbShape) box;          // 0x18
    GP(MeshShape) mesh;         // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    MeshFaces touching;         // 0x28
    BoxTerrainWalk walk;        // 0x40

    AabbMeshPair(MarkPool* p, AabbShape* b, MeshShape* m) : CollisionPair(p, kPairAabbMesh), box(b), mesh(m) { walk.parts.pool = p; done = 0; }
    void Test();
    void DebugDraw();
    virtual ~AabbMeshPair();    // 0x802195CC
};
SIZE_CHECK(AabbMeshPair, 0x80);

#endif
