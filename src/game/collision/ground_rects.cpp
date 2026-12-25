// The list of all triangles of a mesh part, and rectangles on the ground plane.
#include "game/functions.h"
#include "game/collision.h"
#include "game/inline/collision_pairs.h"

extern "C" {
// Constructor of TriangleRange.
TriangleRange* TriangleRange__ctor(TriangleRange* self)
{
    self->triangles = 0;
    self->count = 0;
    return self;
}

void TriangleRange__Set(TriangleRange* self, TerrainTriangle* triangles, int count)
{
    self->triangles = triangles;
    self->count = count;
}

void Rect__SetFromAabbXZ(RectXZ* self, const Aabb* box) { self->Set(box->lo.x, box->lo.z, box->hi.x, box->hi.z); }

// Makes the short side as long as the other one, around the same centre.
void Rect__ExpandToSquare(RectXZ* self)
{
    float maxX = self->maxX;
    float minX = self->minX;
    float maxZ = self->maxZ;
    float minZ = self->minZ;
    float width = maxX - minX;
    float depth = maxZ - minZ;
    if (width > depth) {
        float d = (width - depth) * 0.5f;
        self->minZ = minZ - d;
        self->maxZ = maxZ + d;
    } else if (width < depth) {
        float d = (depth - width) * 0.5f;
        self->minX = minX - d;
        self->maxX = maxX + d;
    }
}
}

// Not in retail: whether a point is in a triangle, seen along one axis or another. The functions after it are inline, but defined behind
// their caller, so that the unit gets copies of them with their constants, which retail has. What the code did is a guess.
struct TriangleSides {
    static bool Faces(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& direction);
    static int AlongX(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p);
    static int AlongY(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p);
    static int AlongZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p);
    // The sign of Side in game/inline/collision_pairs.h, here with the function that it calls inlined.
    static int Sign(float bx, float by, float x, float y, float ax, float ay)
    {
        return Triangle__EdgeSign((bx - ax) * (y - by) - (by - ay) * (x - bx));
    }
};
extern "C" int Triangle__Dropped1(int axis, const Vec3f* a, const Vec3f* b, const Vec3f* c, const Vec3f* p, const Vec3f* direction)
{
    if (!TriangleSides::Faces(*a, *b, *c, *direction)) return 0;
    switch (axis) {
    case 0: return TriangleSides::AlongX(*a, *b, *c, *p);
    case 1: return TriangleSides::AlongY(*a, *b, *c, *p);
    default: return TriangleSides::AlongZ(*a, *b, *c, *p);
    }
}
inline bool TriangleSides::Faces(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& direction)
{
    return Dot(Cross((b - a).Ref(), (c - a).Ref()).Ref(), direction) < 0.0f;
}
inline int TriangleSides::AlongX(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p)
{
    return Triangle__IsInsideFromEdgeSigns(Sign(b.y, b.z, p.y, p.z, a.y, a.z), Sign(c.y, c.z, p.y, p.z, b.y, b.z), Sign(a.y, a.z, p.y, p.z, c.y, c.z));
}
inline int TriangleSides::AlongY(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p)
{
    return Triangle__IsInsideFromEdgeSigns(Sign(b.x, b.z, p.x, p.z, a.x, a.z), Sign(c.x, c.z, p.x, p.z, b.x, b.z), Sign(a.x, a.z, p.x, p.z, c.x, c.z));
}
inline int TriangleSides::AlongZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p)
{
    return Triangle__IsInsideFromEdgeSigns(Sign(b.x, b.y, p.x, p.y, a.x, a.y), Sign(c.x, c.y, p.x, p.y, b.x, b.y), Sign(a.x, a.y, p.x, p.y, c.x, c.y));
}
