// Bezier path that keeps its original points, so that it can be placed again with a matrix.
#define OWNS_8026F3D0
#include "game/functions.h"
#include "math/mtx.h"
#include "game/path.h"

CopiedBezierPath::CopiedBezierPath(const char* name, Vec3f* points, int count, int forceOpen)
    : BezierPath(name, points, count, forceOpen)
{
    sourceHandles = new Vec3f[handleCount];
    for (int i = 0; i < handleCount; i++) sourceHandles[i] = handles[i];

    sourcePoints = new Vec3f[pointCount];
    for (int i = 0; i < pointCount; i++) sourcePoints[i] = this->points[i];
}

CopiedBezierPath::~CopiedBezierPath()
{
    if (sourceHandles) delete[] sourceHandles;
    if (sourcePoints) delete[] sourcePoints;
}

// Moves the knots and handles to the original ones transformed by the matrix. The segments and the length stay as they are.
extern "C" void CopiedBezierPath__Transform(CopiedBezierPath* path, const Mtx44* transform)
{
    for (int i = 0; i < path->handleCount; i++) path->handles[i] = path->sourceHandles[i] * *transform;
    for (int i = 0; i < path->pointCount; i++) path->points[i] = path->sourcePoints[i] * *transform;
}
