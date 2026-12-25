// The test of a terrain mesh for faulty triangles. Not in retail: its linker dropped the functions and kept the string and the constants.
// The code is a guess, no larger than these need.
#include "game/functions.h"
#include "game/collision.h"

// Counted the suspect triangles of a mesh, by its text.
void MeshShape__Dropped2(MeshShape* mesh, TerrainMeshPart* part)
{
    int count = part->header->triangleCount;
    for (int i = 0; i < count; i++) {
        DebugPrintf("Testing triangle %d of %d triangles (%d suspects).\n", i, count, mesh->suspectCount);
        if (LenSq(part->triangles[i].normal) == 0.0f) mesh->suspectCount++;
    }
}

// By the constants whether the normal does not have length 1.
int TerrainTriangle__Dropped1(const TerrainTriangle* t)
{
    float error = 1.0f;
    error -= LenSq(t->normal);
    return Abs(error) > 1e-7f;
}

// By the constants whether the normal points to the other side.
int TerrainTriangle__Dropped2(const Vec3f* n, const Vec3f* normal)
{
    if (LenSq(*n) < 1e-7f) return 0;
    return Dot(*n, *normal) < -0.8f;
}
