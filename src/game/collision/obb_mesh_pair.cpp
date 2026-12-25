// Oriented box against the terrain meshes: the triangles that touch it, the sum of their normals and the contact points.
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

extern "C" {
extern char ObbMeshPair__vtable[];             // vtable of ObbMeshPair
extern U8 lbl_80407010, lbl_80407011, lbl_80407012, lbl_80407013, lbl_80407014, lbl_80407015;
}
// Bits of the corners in PlaneCut::valid
#define kCorner0 lbl_80407010           // 0x01
#define kCorner1 lbl_80407011           // 0x02
#define kCorner2 lbl_80407012           // 0x04
#define kCorner3 lbl_80407013           // 0x08
#define kCorner4 lbl_80407014           // 0x10
#define kCorner5 lbl_80407015           // 0x20

static inline void Set(MeshFace* face, TerrainTriangle* t, const Vec3f& normal, const Vec3f& a, const Vec3f& b, const Vec3f& c)
{
    face->triangle = t;
    face->normal = normal;
    face->points[0] = a;
    face->points[1] = b;
    face->points[2] = c;
}

static inline void DeletePoints(ObbMeshPair* pair)
{
    Delete(pair->inner);
    Delete(pair->crossings);
    pair->crossings = 0;
    pair->inner = 0;
}
// Half lengths of the axis-aligned box around an oriented box.
static inline void GetExtent(const ObbShape* box, Vec3f& e)
{
    const Vec3f& h = box->box.hi;
    e.x = h.x * __builtin_fabsf(box->rot->m[0]) + h.y * __builtin_fabsf(box->rot->m[3]) + h.z * __builtin_fabsf(box->rot->m[6]);
    e.y = h.x * __builtin_fabsf(box->rot->m[1]) + h.y * __builtin_fabsf(box->rot->m[4]) + h.z * __builtin_fabsf(box->rot->m[7]);
    e.z = h.x * __builtin_fabsf(box->rot->m[2]) + h.y * __builtin_fabsf(box->rot->m[5]) + h.z * __builtin_fabsf(box->rot->m[8]);
}
static inline void SetBounds(ObbMeshPair* pair)
{
    ObbShape* box = pair->box;
    Vec3f e;
    GetExtent(box, e);
    pair->walk.parts.walk.box.SetAround(*box->pos, e.Ref());
}

// Whether the triangle a, b, c with the normal n touches the box. First the bounding sphere against the plane and the edges, then the
// separating axes: the faces of the box, the plane, the products of the three edges with the axes of the box.
// localNormal and p0 to p2 get the normal and the corners in the frame of the box.
static inline bool TouchesTriangle(const ObbShape* box, const Vec3f& n, const Vec3f& a, const Vec3f& b, const Vec3f& c,
                                   Vec3f& localNormal, Vec3f& p0, Vec3f& p1, Vec3f& p2)
{
    p0 = a - *box->pos;
    float dist = __builtin_fabsf(Dot(n, p0));
    if (dist > box->radius) return false;
    float d;
    float r2 = box->radius * box->radius - dist * dist;
    p1 = b - *box->pos;
    Vec3f e = p1 - p0;
    d = Dot(p0, EdgeCross(n, e));
    if (d > 0.0f && d * d > LenSq(e.Ref()) * r2) return false;
    p2 = c - *box->pos;
    e = p2 - p1;
    d = Dot(p1, EdgeCross(n, e));
    if (d > 0.0f && d * d > LenSq(e.Ref()) * r2) return false;
    e = p0 - p2;
    d = Dot(p2, EdgeCross(n, e));
    if (d > 0.0f && d * d > LenSq(e.Ref()) * r2) return false;
    p0 = ObbShape::Rows(p0, *box->rot);
    p1 = ObbShape::Rows(p1, *box->rot);
    p2 = ObbShape::Rows(p2, *box->rot);
    if ((p0.x > box->Half().x && p1.x > box->Half().x && p2.x > box->Half().x)
        || (p0.x < -box->Half().x && p1.x < -box->Half().x && p2.x < -box->Half().x)) return false;
    if ((p0.y > box->Half().y && p1.y > box->Half().y && p2.y > box->Half().y)
        || (p0.y < -box->Half().y && p1.y < -box->Half().y && p2.y < -box->Half().y)) return false;
    if ((p0.z > box->Half().z && p1.z > box->Half().z && p2.z > box->Half().z)
        || (p0.z < -box->Half().z && p1.z < -box->Half().z && p2.z < -box->Half().z)) return false;
    localNormal = ObbShape::Rows(n, *box->rot);
    Vec3f absNormal = Abs(localNormal);
    if (dist > Dot(absNormal, box->Half())) return false;
    float r, q;
    Vec3f cross[3];
    cross[0] = EdgeCross(p1, p0);
    cross[1] = EdgeCross(p2, p1);
    cross[2] = EdgeCross(p0, p2);
    Vec3f s12 = cross[1] + cross[2];
    Vec3f s01 = cross[0] + cross[1];
    Vec3f s02 = cross[0] + cross[2];
    e = Abs(p1 - p0);
    q = s12.x;
    r = box->Half().y * e.z + box->Half().z * e.y + 1e-4f;
    if ((cross[0].x > r && q < -r) || (cross[0].x < -r && q > r)) return false;
    q = s12.y;
    r = box->Half().x * e.z + box->Half().z * e.x + 1e-4f;
    if ((cross[0].y > r && q < -r) || (cross[0].y < -r && q > r)) return false;
    q = s12.z;
    r = box->Half().x * e.y + box->Half().y * e.x + 1e-4f;
    if ((cross[0].z > r && q < -r) || (cross[0].z < -r && q > r)) return false;
    e = Abs(p2 - p1);
    q = s02.x;
    r = box->Half().y * e.z + box->Half().z * e.y + 1e-4f;
    if ((cross[1].x > r && q < -r) || (cross[1].x < -r && q > r)) return false;
    q = s02.y;
    r = box->Half().x * e.z + box->Half().z * e.x + 1e-4f;
    if ((cross[1].y > r && q < -r) || (cross[1].y < -r && q > r)) return false;
    q = s02.z;
    r = box->Half().x * e.y + box->Half().y * e.x + 1e-4f;
    if ((cross[1].z > r && q < -r) || (cross[1].z < -r && q > r)) return false;
    e = Abs(p0 - p2);
    q = s01.x;
    r = box->Half().y * e.z + box->Half().z * e.y + 1e-4f;
    if ((cross[2].x > r && q < -r) || (cross[2].x < -r && q > r)) return false;
    q = s01.y;
    r = box->Half().x * e.z + box->Half().z * e.x + 1e-4f;
    if ((cross[2].y > r && q < -r) || (cross[2].y < -r && q > r)) return false;
    q = s01.z;
    r = box->Half().x * e.y + box->Half().y * e.x + 1e-4f;
    if ((cross[2].z > r && q < -r) || (cross[2].z < -r && q > r)) return false;
    return true;
}

// IsZero of math/vec.h with the arguments swapped: v / n cannot be calculated.
static inline bool TooSmall(float v, float n)
{
    unsigned e = (*(unsigned*)&n >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&v >> 23) & 0xff) >= e + 127;
    return true;
}
inline void PlaneCut::Mark(U8 b)
{
    valid |= b;
    fresh |= b;
}
// Corner i on an edge of the box: two coordinates come from the box, the third is the given number divided by that of the normal.
inline void PlaneCut::SolveX(int i, U8 b, float x, float y, float z, const Vec3f& n)
{
    Self(v[i]).Set(x, y, z);
    if (!TooSmall(X(v[i]), n.x)) SetX(v[i], X(v[i]) / n.x);
    else SetX(v[i], 0.0f);
    Mark(b);
}
inline void PlaneCut::SolveY(int i, U8 b, float y, float x, float z, const Vec3f& n)
{
    Self(v[i]).Set(x, y, z);
    if (!TooSmall(Y(v[i]), n.y)) SetY(v[i], Y(v[i]) / n.y);
    else SetY(v[i], 0.0f);
    Mark(b);
}
inline void PlaneCut::SolveZ(int i, U8 b, float z, float x, float y, const Vec3f& n)
{
    Self(v[i]).Set(x, y, z);
    if (!TooSmall(Z(v[i]), n.z)) SetZ(v[i], Z(v[i]) / n.z);
    else SetZ(v[i], 0.0f);
    Mark(b);
}
// The plane goes through p with the normal n, in the frame of the box; 0 if it misses the box.
inline int PlaneCut::Cut(const ObbShape* box, const Vec3f& n, const Vec3f& p)
{
    valid = 0;
    fresh = 0;
    Vec3f h = box->Half();
    if (n.x < 0.0f) h.x = -h.x;
    if (n.y < 0.0f) h.y = -h.y;
    if (n.z < 0.0f) h.z = -h.z;
    Vec3f e = h.Ref() * n;
    float r = e.x + e.y + e.z;
    float d = Dot(n, p);
    if (d > r || d < -r) return 0;
    r = e.y + e.z - e.x;
    if (d > r) {
        SolveX(5, kCorner5, d - e.y - e.z, h.y, h.z, n);
        v[0] = v[5];
        valid |= kCorner0;
    }
    if (d < -r) {
        SolveX(2, kCorner2, d + e.y + e.z, -h.y, -h.z, n);
        v[3] = v[2];
        valid |= kCorner3;
    }
    if (!(valid & (kCorner1 | kCorner2)) || !(valid & (kCorner4 | kCorner5))) {
        r = e.x - e.y + e.z;
        if (d > r) {
            SolveY(1, kCorner1, d - e.x - e.z, h.x, h.z, n);
            v[2] = v[1];
            valid |= kCorner2;
        }
        if (d < -r) {
            SolveY(4, kCorner4, d + e.x + e.z, -h.x, -h.z, n);
            v[5] = v[4];
            valid |= kCorner5;
        }
    }
    if (!(valid & (kCorner3 | kCorner4)) || !(valid & (kCorner0 | kCorner1))) {
        r = e.x + e.y - e.z;
        if (d > r) {
            SolveZ(3, kCorner3, d - e.x - e.y, h.x, h.y, n);
            v[4] = v[3];
            valid |= kCorner4;
        }
        if (d < -r) {
            SolveZ(0, kCorner0, d + e.x + e.y, -h.x, -h.y, n);
            v[1] = v[0];
            valid |= kCorner1;
        }
    }
    if (!(valid & kCorner0)) {
        SolveY(0, kCorner0, d + e.x - e.z, -h.x, h.z, n);
    }
    if (!(valid & kCorner1)) {
        SolveX(1, kCorner1, d + e.y - e.z, -h.y, h.z, n);
    }
    if (!(valid & kCorner2)) {
        SolveZ(2, kCorner2, d - e.x + e.y, h.x, -h.y, n);
    }
    if (!(valid & kCorner3)) {
        SolveY(3, kCorner3, d - e.x + e.z, h.x, -h.z, n);
    }
    if (!(valid & kCorner4)) {
        SolveX(4, kCorner4, d - e.y + e.z, h.y, -h.z, n);
    }
    if (!(valid & kCorner5)) {
        SolveZ(5, kCorner5, d + e.x - e.y, -h.x, h.y, n);
    }
    return 1;
}
// Side of the line a-b on which the point (x, y) lies: the sign of the cross product.
static inline int Side(float bx, float by, float x, float y, float ax, float ay)
{
    float ex = bx - ax, ey = by - ay, dx = x - bx, dy = y - by;
    return Triangle__EdgeSign(ex * dy - ey * dx);
}
// Whether v is inside the triangle a, b, c, seen along one axis.
static inline int InYZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& v)
{
    int s0 = Side(b.y, b.z, v.y, v.z, a.y, a.z);
    int s1 = Side(c.y, c.z, v.y, v.z, b.y, b.z);
    int s2 = Side(a.y, a.z, v.y, v.z, c.y, c.z);
    return Triangle__IsInsideFromEdgeSigns(s0, s1, s2);
}
static inline int InXZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& v)
{
    int s0 = Side(b.x, b.z, v.x, v.z, a.x, a.z);
    int s1 = Side(c.x, c.z, v.x, v.z, b.x, b.z);
    int s2 = Side(a.x, a.z, v.x, v.z, c.x, c.z);
    return Triangle__IsInsideFromEdgeSigns(s0, s1, s2);
}
static inline int InXY(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& v)
{
    int s0 = Side(b.x, b.y, v.x, v.y, a.x, a.y);
    int s1 = Side(c.x, c.y, v.x, v.y, b.x, b.y);
    int s2 = Side(a.x, a.y, v.x, v.y, c.x, c.y);
    return Triangle__IsInsideFromEdgeSigns(s0, s1, s2);
}

inline void ContactCursor::SetAxis(const Vec3f& normal)
{
    const Vec3f& a = Abs(normal);
    if (X(a) > Y(a)) {
        if (X(a) > Z(a)) axis = 0;
        else axis = 2;
    } else {
        if (Y(a) > Z(a)) axis = 1;
        else axis = 2;
    }
}
inline int ContactCursor::InTriangle(const MeshFace* f)
{
    switch (axis) {
    case 0: return InYZ(f->points[0], f->points[1], f->points[2], cut.v[corner]);
    case 1: return InXZ(f->points[0], f->points[1], f->points[2], cut.v[corner]);
    case 2:
    default: return InXY(f->points[0], f->points[1], f->points[2], cut.v[corner]);
    }
}

// The two places where the line start + t * dir crosses the surface of the box; 0 if it misses the box.
static inline int ClipLine(const ObbShape* box, const Vec3f& start, const Vec3f& dir, S32& face0, F32& t0, S32& face1, F32& t1)
{
    Vec3f o = ObbShape::Rows(start - *box->pos, *box->rot);
    Vec3f d = ObbShape::Rows(dir, *box->rot);
    t0 = -kFarT;
    t1 = kFarT;
    return ClipLine(box->box, o, d, face0, t0, face1, t1);
}

static inline MeshFace& Face(const MeshFaces& m, int i) { return (*m.faces)[i]; }
static inline int VertexCount(const MeshFaces& m) { if (m.vertices) return m.vertices->Count(); return 0; }
static inline int EdgeCount(const MeshFaces& m) { if (m.edges) return m.edges->Count(); return 0; }
static inline MeshVertex& Vertex(const MeshFaces& m, int i) { return (*m.vertices)[i]; }
static inline MeshEdge& Edge(const MeshFaces& m, int i) { return (*m.edges)[i]; }
static inline Vec3f VertexPos(const MeshFaces& m, int i) { return Vertex(m, i).pos; }

extern "C" {
// Destructor of ObbMeshPair. It is not written as ~ObbMeshPair because an inline ~PooledObject, which it needs, would leave a second copy
// of that destructor in this file.
void ObbMeshPair__dtor(ObbMeshPair* self, int flags)
{
    OFF(void*, self, 0x10) = ObbMeshPair__vtable;
    Delete(self->inner);
    Delete(self->crossings);
    self->walk.parts.walk.found.Release();
    MeshFaces& touching = self->touching;
    Delete(touching.edges);
    Delete(touching.vertices);
    Delete(touching.faces);
    OFF(void*, self, 0x10) = PooledObject__vtable;
    if (flags & 1) delete (char*)self;
}

// Collects the triangles that touch the box, with their normal and corners in its frame, and makes room for the contact points.
int ObbMeshPair__Test(ObbMeshPair* self)
{
    self->done |= ObbMeshPair::kDoneTest;
    DeletePoints(self);
    SetBounds(self);
    if (BeginFaces(self->touching, self->pool)) {
        if (self->walk.First(self->mesh)) {
            for (;;) {
                TerrainTriangle* t = self->walk.Next();
                if (!t) break;
                Vec3f normal, p0, p1, p2;
                Vec3f& n = normal;
                if (TouchesTriangle(self->box, t->Normal(), t->P0(), t->P1(), t->P2(), n, p0, p1, p2)) {
                    MeshFace* face = AddFace(self->touching);
                    if (face) Set(face, t, n, p0, p1, p2);
                }
            }
        }
    }
    EndFaces(self->touching);
    int n = self->touching.Count();
    if (n > 0) {
        self->hit = 1;
        n *= 3;
        self->crossings = NewArray((PooledArray<Vec3f>*)0, self->pool);
        if (self->crossings) self->crossings->Reserve(n * 2);
        self->inner = NewArray((PooledArray<Vec3f>*)0, self->pool);
        if (self->inner) self->inner->Reserve(n);
    } else {
        self->hit = 0;
    }
    // The original returns nothing here.
}

// The sum of the normals of the triangles that touch the box, computed once.
const Vec3f* ObbMeshPair__GetNormalSum(ObbMeshPair* self)
{
    int done = self->done;
    if ((done & ObbMeshPair::kDoneNormalSum) == 0) {
        if ((done & ObbMeshPair::kDoneTest) == 0) ObbMeshPair__Test(self);
        ObbMeshPair__ComputeNormalSum(self);
    }
    return &self->normalSum;
}

void ObbMeshPair__ComputeNormalSum(ObbMeshPair* self)
{
    self->done |= ObbMeshPair::kDoneNormalSum;
    ZeroVec(self->normalSum);
    int n = self->touching.Count();
    for (int i = 0; i < n; i++) self->normalSum += Face(self->touching, i).triangle->Normal();
}

// Sets the cursor before the first contact point; 0 if no triangle touches the box.
int ObbMeshPair__FirstContactPoint(ObbMeshPair* self, ContactCursor* cursor)
{
    if ((self->done & ObbMeshPair::kDoneTest) == 0) ObbMeshPair__Test(self);
    if (self->touching.Count() <= 0) return 0;
    cursor->face = 0;
    cursor->corner = 0;
    return 1;
}

// The next contact point: a corner of the cut between the plane of a triangle and the box, if it is inside the triangle. Gives the
// triangle and the point in world space; 0 at the end.
int ObbMeshPair__NextContactPoint(ObbMeshPair* self, ContactCursor* cursor, TerrainTriangle** triangle, Vec3f* pos)
{
    for (; cursor->face < self->touching.Count(); cursor->face++) {
        MeshFace* f = &Face(self->touching, cursor->face);
        if (cursor->corner == 0) {
            if (cursor->cut.Cut(self->box, f->normal, f->points[0])) cursor->SetAxis(f->normal);
            else cursor->corner = 6;
        }
        for (; cursor->corner <= 5; cursor->corner++) {
            if ((cursor->cut.fresh >> cursor->corner) & 1) {
                if (cursor->InTriangle(f)) {
                    *triangle = f->triangle;
                    *pos = cursor->cut.v[cursor->corner] * *self->box->rot + *self->box->pos;
                    cursor->corner++;
                    return 1;
                }
            }
        }
        cursor->corner = 0;
    }
    return 0;
}

// Collects the points where the edges of the touching triangles cross the surface of the box.
void ObbMeshPair__CollectCrossings(ObbMeshPair* self)
{
    self->done |= ObbMeshPair::kDoneCrossings;
    if ((self->done & ObbMeshPair::kDoneTest) == 0) ObbMeshPair__Test(self);
    if (!self->crossings) return;
    if (!MeshFaces__BuildVertices(&self->touching)) return;
    if (!MeshFaces__BuildEdges(&self->touching)) return;
    int n = EdgeCount(self->touching);
    for (int i = 0; i < n; i++) {
        const MeshEdge& edge = Edge(self->touching, i);
        Vec3f a = Vertex(self->touching, edge.a).pos;
        Vec3f b = VertexPos(self->touching, edge.b);
        Vec3f dir;
        dir = b - a;
        S32 face0, face1;
        F32 t0, t1;
        if (ClipLine(self->box, a, dir, face0, t0, face1, t1)) {
            if (t0 >= 0.0f && t0 <= 1.0f) {
                Vec3f* p = self->crossings->Alloc(1);
                if (!p) return;
                *p = a + dir * t0;
            }
            if (t1 >= 0.0f && t1 <= 1.0f) {
                Vec3f* p = self->crossings->Alloc(1);
                if (!p) return;
                *p = a + dir * t1;
            }
        }
    }
}

// Collects the corners of the touching triangles that are inside the box.
void ObbMeshPair__CollectInnerVertices(ObbMeshPair* self)
{
    self->done |= ObbMeshPair::kDoneInner;
    if ((self->done & ObbMeshPair::kDoneTest) == 0) ObbMeshPair__Test(self);
    if (!self->inner) return;
    if (!MeshFaces__BuildVertices(&self->touching)) return;
    int n = VertexCount(self->touching);
    for (int i = 0; i < n; i++) {
        Vec3f p = Vertex(self->touching, i).pos;
        if (self->box->Contains(p)) {
            Vec3f* to = self->inner->Alloc(1);
            if (!to) return;
            *to = p;
        }
    }
}

// Draws the edges of the touching triangles.
void ObbMeshPair__DebugDraw(ObbMeshPair* self)
{
    if ((self->done & ObbMeshPair::kDoneTest) == 0) ObbMeshPair__Test(self);
    MeshFaces__DebugDrawEdges(&self->touching, 1);
}
}

// The rest of this class is in static_box_tree.cpp.
TerrainQuadtree::~TerrainQuadtree() {}
