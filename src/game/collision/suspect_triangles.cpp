// The test of a terrain mesh for faulty triangles. Not in retail: its linker dropped the functions and kept the string and the constants.
// What the code did is a guess.
#include "game/functions.h"
#include "game/collision.h"

extern "C" {
int TerrainTriangle__Dropped1(const TerrainTriangle* t);
int TerrainTriangle__Dropped2(const TerrainTriangle* t);
int TerrainTriangle__Dropped3(const TerrainTriangle* t, const TerrainTriangle* other, int edge);

// Tests the triangles of a mesh and records the suspect ones for MeshShape__DebugDrawTriangles.
void MeshShape__Dropped2(MeshShape* mesh, TerrainMeshPart* part)
{
    int count = part->header->triangleCount;
    for (int i = 0; i < count; i++) {
        if (i % 100 == 0) DebugPrintf("Testing triangle %d of %d triangles (%d suspects).\n", i, count, mesh->suspectCount);
        TerrainTriangle* t = &part->triangles[i];
        if (LenSq(t->normal) == 0.0f) continue;     // no area
        unsigned faults = 0;
        if (TerrainTriangle__Dropped2(t)) faults |= SuspectTriangle::kRightHanded;
        if (TerrainTriangle__Dropped1(t)) faults |= SuspectTriangle::kUnitNormal;
        for (int edge = 0; edge < 3; edge++) {
            int shared = 0;
            for (int k = 0; k < count; k++) shared += TerrainTriangle__Dropped3(t, &part->triangles[k], edge);
            if (shared > 1) faults |= SuspectTriangle::kMulti1 << edge * 2;
            if (shared == 0) faults |= SuspectTriangle::kCorner1 << edge * 2;
        }
        if (faults && mesh->suspectCount < 0x200) {
            mesh->suspects[mesh->suspectCount].triangle = t;
            mesh->suspects[mesh->suspectCount].faults = faults;
            mesh->suspectCount++;
        }
    }
}

// Whether the normal does not have length 1.
int TerrainTriangle__Dropped1(const TerrainTriangle* t)
{
    float error = 1.0f;
    error -= LenSq(t->normal);
    return Abs(error) > 1e-7f;
}

// Whether the normal points to the side from which the corners run the other way.
int TerrainTriangle__Dropped2(const TerrainTriangle* t)
{
    Vec3f n = Cross((t->P1() - t->P0()).Ref(), (t->P2() - t->P0()).Ref());
    if (LenSq(n) < 1e-7f) return 0;
    return Dot(n, t->normal) < -0.8f * n.Length();
}

// Whether the other triangle has the edge as well, in the other direction.
int TerrainTriangle__Dropped3(const TerrainTriangle* t, const TerrainTriangle* other, int edge)
{
    S32 a[3] = { t->corner0, t->corner1, t->corner2.Get() };
    S32 b[3] = { other->corner0, other->corner1, other->corner2.Get() };
    int next = (edge + 1) % 3;
    for (int i = 0; i < 3; i++) {
        if (a[edge] == b[(i + 1) % 3] && a[next] == b[i]) return 1;
    }
    return 0;
}
}
