#ifndef GAME_COLLISION_SHAPES_H
#define GAME_COLLISION_SHAPES_H
// The collision shapes, the terrain and the walks over its triangles.
#include "port/types.h"
#include "math/geom.h"
#include "math/vec.h"
#include "game/array.h"
#include "game/box.h"
#include "game/check.h"
#include "game/entity.h"
#include "game/files.h"
#include "game/flags.h"
#include "game/list.h"
#include "game/pool.h"
#include "game/ring.h"

struct CollisionPair;
struct MeshEdge;
struct MeshFace;
struct MeshVertex;
struct StaticBox;
struct TerrainMesh;
struct TerrainTriangle;
struct Touch;
struct TriangleHit;

// Each of these arrays has one vtable in the game, in the unit collision, which includes game/inline/pooled_array.h.
#ifndef WHOLE_UNIT
extern template struct PooledArray<TriangleHit>;        // 0x8037FE30
extern template struct PooledArray<MeshFace>;           // 0x8037FEA8
extern template struct PooledArray<MeshVertex>;         // 0x8037FEC0
extern template struct PooledArray<MeshEdge>;           // 0x8037FED8
extern template struct PooledArray<Segment>;            // 0x8037FBC8
extern template struct PooledArray<Vec3f>;              // 0x8037FBE0
extern template struct PooledArray<GP(StaticBox)>;      // 0x8037FC60
#endif

// ---- Shapes ----

// CollisionShape::type. A pair class exists for every combination in which the first type is not below the second,
// except two meshes, two rays, and a sphere with a kShapeAabb box or another sphere.
enum CollisionShapeType {
    kShapeMesh = 0,
    kShapeRay = 1,
    kShapeObb = 2,
    kShapeAabb = 3,
    kShapeSphere = 4
};

// Common head of the collision shapes (descriptive name).
struct CollisionShape {
    S32 type;   // CollisionShapeType

    CollisionShape() {}
    CollisionShape(int t) { type = t; }
};

// Bits of RayShape::flags. The original keeps them in constants, which the code loads from memory.
extern "C" {
extern const U32 kRayFromT0, kRayToT1, kRaySegment;
extern const U32 kRayHitFront, kRayHitBack, kRayHitBoth;
extern const U32 kRayAll, kRayNearest, kRayFarthest, kRayAny;
extern const U32 kRayRangeMask, kRaySideMask, kRayModeMask;
}
#define kRayFromT0 kRayFromT0      // 0x01: t0 limits the ray
#define kRayToT1 kRayToT1        // 0x02: t1 limits the ray
#define kRaySegment kRaySegment     // 0x03: both limits
#define kRayHitFront kRayHitFront    // 0x04: hits faces turned to the start
#define kRayHitBack kRayHitBack     // 0x08: hits faces turned away from the start
#define kRayHitBoth kRayHitBoth     // 0x0C
#define kRayAll kRayAll         // 0x00: every hit is kept
#define kRayNearest kRayNearest     // 0x10: only the hit with the smallest t is kept
#define kRayFarthest kRayFarthest    // 0x20: only the hit with the largest t is kept
#define kRayAny kRayAny         // 0x30: the first hit found ends the search
#define kRayRangeMask kRayRangeMask   // 0x03
#define kRaySideMask kRaySideMask    // 0x0C
#define kRayModeMask kRayModeMask    // 0x30

// Bits of `done` of the pair classes, in the same way: what is known about the pair. The enums in the classes have the values.
extern "C" {
extern const U32 kAabbAabbTested, kAabbMeshTested, kRayAabbTested, kRayObbTested, kRayObbEntryPos, kRayObbEntryNormal, kRayObbExitPos, kRayObbExitNormal;
extern const U32 kRaySphereTested, kObbObbSpheres, kObbObbRelative, kObbObbPoints, kObbObbAxis, kObbMeshTested, kObbMeshCrossings, kObbMeshInner;
extern const U32 kSphereObbSpheres, kSphereMeshTested;
}
#define kAabbAabbTested kAabbAabbTested
#define kAabbMeshTested kAabbMeshTested
#define kRayAabbTested kRayAabbTested
#define kRayObbTested kRayObbTested
#define kRayObbEntryPos kRayObbEntryPos
#define kRayObbEntryNormal kRayObbEntryNormal
#define kRayObbExitPos kRayObbExitPos
#define kRayObbExitNormal kRayObbExitNormal
#define kRaySphereTested kRaySphereTested
#define kObbObbSpheres kObbObbSpheres
#define kObbObbRelative kObbObbRelative
#define kObbObbPoints kObbObbPoints
#define kObbObbAxis kObbObbAxis
#define kObbMeshTested kObbMeshTested
#define kObbMeshCrossings kObbMeshCrossings
#define kObbMeshInner kObbMeshInner
#define kSphereObbSpheres kSphereObbSpheres
#define kSphereMeshTested kSphereMeshTested

// The points start + dir * t of a ray or a segment (descriptive name).
struct RayShape : CollisionShape {
    Vec3f start;            // 0x04
    Vec3f dir;              // 0x10
    U32 flags;              // 0x1C
    F32 t0, t1;             // 0x20
    F32 t;                  // 0x28: t of the kept hit, after the cast
    GP(CollisionPair) hit;  // 0x2C: pair of the kept hit
    S32 active;             // 0x30: 1 during the cast

    // The values of kRayAll to kRayAny and of the limits in kRayRangeMask, for switches.
    enum Mode { kAll = 0, kNearest = 0x10, kFarthest = 0x20, kAny = 0x30 };
    enum Range { kNoLimit = 0, kFromT0 = 1, kToT1 = 2, kBothLimits = 3 };

    static U32 Mix(U32 f, U32 bits, U32 mask) { return (f & ~mask) | (bits & mask); }
    static bool Has(U32 v, U32 f) { return (v & f) != 0; }
    RayShape()
    {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        active = 0;
        flags = 0;
        flags = Mix(flags, kRayHitBoth, kRaySideMask);
        flags = Mix(flags, kRaySegment, kRayRangeMask);
        t0 = 0.0f;
        t1 = 1.0f;
        flags = Mix(flags, kRayAll, kRayModeMask);
    }
    // Inline functions stand before their callers in the class: g++ 2.95 does not inline them otherwise.
    void SetRange(U32 k) { flags = (flags & ~kRayRangeMask) | (k & kRayRangeMask); }
    void SetSides(U32 k) { flags = (flags & ~kRaySideMask) | (k & kRaySideMask); }
    void SetMode(U32 k) { flags = (flags & ~kRayModeMask) | (k & kRayModeMask); }
    void Init(U32 mode, float a, float b)
    {
        t0 = a;
        t1 = b;
        // Written out: calls of the setters above give other code (proved by Actor__FindGroundXYZ).
        flags = (flags & ~kRaySideMask) | (kRayHitBoth & kRaySideMask);
        flags = (flags & ~kRayRangeMask) | (kRaySegment & kRayRangeMask);
        flags = (flags & ~kRayModeMask) | (mode & kRayModeMask);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { Start() = s; Dir() = d; }
    void SetSegment(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    void SetT0(float v) { t0 = v; flags |= kRayFromT0 & kRayRangeMask; }
    void SetT1(float v) { t1 = v; flags |= kRayToT1 & kRayRangeMask; }
    int HasT0() const { int r = 1; if (!(flags & kRayFromT0)) r = 0; return r; }
    int HasT1() const { int r = 1; if (!(flags & kRayToT1)) r = 0; return r; }
    // One hit is kept, so its point and normal can be asked for.
    int KeepsHit() const { U32 k = flags & kRayModeMask; return k == kRayNearest || k == kRayFarthest; }

    Vec3f At(float s) const { Vec3f r = start + dir * s; return r; }
    void At(float s, Vec3f& out) const { out = start + dir * s; }
    bool InRange(float s) const
    {
        switch (flags & kRayRangeMask) {
        case kNoLimit: return false;    // does not happen in a cast: CQueryLine::Begin sets limits
        case kFromT0: return s >= t0;
        case kToT1: return s <= t1;
        default: return s >= t0 && s <= t1;
        }
    }
    // Whether the ray has points between the parameters a and b, which may come in any order.
    bool Overlaps(float a, float b) const
    {
        if (a > b) {
            float s = a;
            a = b;
            b = s;
        }
        switch (flags & kRayRangeMask) {
        case kNoLimit: return false;
        case kFromT0: return b >= t0;
        case kToT1: return a <= t1;
        default: return b >= t0 && a <= t1 && t0 <= t1;
        }
    }
    // The ray parameter of the plane through p with the normal n; false if it does not count as a hit.
    bool HitPlane(const Vec3f& n, const Vec3f& p, F32* out) const
    {
        float den = Dot(n, dir);
        U32 f = flags;
        if ((!Has(f, kRayHitFront) && den <= 0.0f) || (!Has(f, kRayHitBack) && den >= 0.0f)) return false;
        float num = Dot(n, (p - start).Ref());
        *out = num;
        if (IsZero(den, num)) return false;
        *out = *out / den;
        return InRange(*out);
    }
    bool Nearer(float s) { if (!(s >= t1)) { t1 = s; return true; } return false; }
    bool Farther(float s) { if (!(s <= t0)) { t0 = s; return true; } return false; }
    // Hits move one of the limits. The limit of the caller is kept in t during the cast; End exchanges the two.
    void Begin()
    {
        active = 1;
        hit = 0;
        switch (flags & kRayModeMask) {
        case kNearest: t = t1; break;
        case kFarthest: t = t0; break;
        }
    }
    void End()
    {
        active = 0;
        switch (flags & kRayModeMask) {
        case kNearest: { float a = t1; float b = t; t = a; t1 = b; break; }
        case kFarthest: { float a = t0; float b = t; t = a; t0 = b; break; }
        }
    }
    void SetLimit(float s)
    {
        switch (flags & kRayModeMask) {
        case kNearest: t1 = s; break;
        case kFarthest: t0 = s; break;
        case kAny: t = s; break;
        }
    }
};
SIZE_CHECK(RayShape, 0x34);
OFFSET_CHECK(RayShape, flags, 0x1C);
OFFSET_CHECK(RayShape, hit, 0x2C);

// Oriented box around the origin of its frame (named after OrientedBox__InitFromCenterExtents).
struct ObbShape : CollisionShape {
    Aabb box;           // 0x04: in the frame, from -half to half
    F32 radius;         // 0x1C: length of half
    GP(Mtx33) rot;      // 0x20: rows are the axes
    GP(Vec3f) pos;      // 0x24

    ObbShape() {}
    ObbShape(Mtx33* rot, Vec3f* pos, const Aabb* bounds);       // 0x8022944C, see OrientedBox__Construct
    const Vec3f& Half() const { return box.hi; }
    const Vec3f& Pos() const { return *pos; }
    static Vec3f Rows(const Vec3f& v, const Mtx33& m)
    {
        return Vec3f(v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2],
                     v.x * m.m[3] + v.y * m.m[4] + v.z * m.m[5],
                     v.x * m.m[6] + v.y * m.m[7] + v.z * m.m[8]);
    }
    bool Contains(const Vec3f& p) const { return box.Contains(Rows(p - *pos, *rot).Ref()); }
};
SIZE_CHECK(ObbShape, 0x28);
OFFSET_CHECK(ObbShape, radius, 0x1C);
OFFSET_CHECK(ObbShape, rot, 0x20);

// Clips the range t0 to t1 of a line with the two faces of one axis of a box around the origin. d: direction of the line, s: its start,
// negated, h: half size of the box. face0 and face1 get the faces that cut the range, axis * 2 + side. False if nothing is left.
inline bool ClipAxis(float d, float s, float h, int axis, S32& face0, F32& t0, S32& face1, F32& t1)
{
    if (!IsZero(d, Abs(s) + h)) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (lo <= hi) {
            if (lo > t1 || hi < t0) return false;
            if (lo > t0) { face0 = axis * 2; t0 = lo; }
            if (hi < t1) { face1 = axis * 2 + 1; t1 = hi; }
        } else {
            if (hi > t1 || lo < t0) return false;
            if (hi > t0) { face0 = axis * 2 + 1; t0 = hi; }
            if (lo < t1) { face1 = axis * 2; t1 = lo; }
        }
    } else {
        if (Abs(s) > h) return false;
    }
    return true;
}
// The same for all three axes: the points where the line enters and leaves the box from -box.hi to box.hi.
inline int ClipLine(const Aabb& box, const Vec3f& start, const Vec3f& dir, S32& face0, F32& t0, S32& face1, F32& t1)
{
    if (ClipAxis(dir.x, -start.x, box.Hi().x, 0, face0, t0, face1, t1) &&
        ClipAxis(dir.y, -start.y, box.Hi().y, 1, face0, t0, face1, t1) &&
        ClipAxis(dir.z, -start.z, box.Hi().z, 2, face0, t0, face1, t1)) return 1;
    return 0;
}
#define kFarT 3.39e38f      // t0 and t1 before the clipping: -kFarT and kFarT

// Oriented box that holds its own frame.
struct OwnedObbShape : ObbShape {
    Mtx33 ownRot;       // 0x28
    Vec3f ownPos;       // 0x4C

    OwnedObbShape()
    {
        type = kShapeObb;
        rot = &ownRot;
        pos = &ownPos;
    }
    // Takes over the size and the frame of another box.
    OwnedObbShape(const ObbShape& from)
    {
        type = kShapeObb;
        rot = &ownRot;
        pos = &ownPos;
        box.lo = from.box.lo;
        box.hi = from.box.hi;
        radius = from.radius;
        ownRot.Assign(*from.rot);
        ownPos = *from.pos;
    }
};
SIZE_CHECK(OwnedObbShape, 0x58);

// Axis-aligned box.
struct AabbShape : CollisionShape {
    Aabb box;           // 0x04

    AabbShape() { type = kShapeAabb; }
    Vec3f& Lo() { return box.lo; }
    Vec3f& Hi() { return box.hi; }
    void Set(const Vec3f& a, const Vec3f& b) { Lo() = a; Hi() = b; }
};
SIZE_CHECK(AabbShape, 0x1C);

// Sphere.
struct SphereShape : CollisionShape {
    Vec3f center;       // 0x04
    F32 radius;         // 0x10

    SphereShape() { type = kShapeSphere; center.Zero(); radius = 0.0f; }
    const Vec3f& Center() const { return center; }
    void Set(const Vec3f& c, float r) { center = c; radius = r; }
};
SIZE_CHECK(SphereShape, 0x14);

// ---- Interfaces that give out shapes ----

// First argument of ReportCollision.
enum CollisionReport {
    kReportNoShape = 0,     // the other side has no shape at this level
    kReportApart = 1,       // the shapes do not touch
    kReportRejected = 2,    // they touch, but RejectsPair dropped the pair
    kReportTouch = 3        // they touch, a Touch was made
};

// ---- Pairs of shapes ----

// CollisionPair::kind
enum CollisionPairKind {
    kPairRayMesh = 0,
    kPairRayObb = 1,
    kPairObbMesh = 2,
    kPairObbObb = 3,
    kPairRayAabb = 4,
    kPairAabbMesh = 5,
    kPairAabbObb = 6,
    kPairAabbAabb = 7,
    kPairRaySphere = 8,
    kPairSphereMesh = 9,
    kPairSphereObb = 10
};

// Test of two shapes and what it found out about them (all pair names are descriptive).
struct CollisionPair : PooledObject {
    S32 kind;                   // 0x14: CollisionPairKind

    enum { kDoneTest = 1 };     // bit of `done` in the classes with one test

    CollisionPair(MarkPool* p, int k) : PooledObject(p) { kind = k; }
    CollisionPair(int k) { pool = 0; kind = k; }    // for a pair on the stack
    // the compiler makes the destructor
};
SIZE_CHECK(CollisionPair, 0x18);

// Point where a ray meets a triangle.
struct TriangleHit {
    GP(TerrainTriangle) triangle;
    Vec3f pos;                  // 0x04
    F32 t;                      // 0x10
};
SIZE_CHECK(TriangleHit, 0x14);

// ---- Terrain ----

// Triangle as stored in the file. Corners and corner colours are indices into the arrays of the mesh part.
struct TerrainTriangle {
    S32 stamp;                  // 0x00: last query that visited it
    U16 material;               // 0x04
    U8 surface;                 // 0x06: surface type, 0xFF: none
    U8 unk_07;
    Vec3f normal;               // 0x08
    S32 corner0;                // 0x14
    S32 corner1;                // 0x18
    Index24 corner2;            // 0x1C
    U8 part;                    // 0x1F: index into gPartCorners and gPartColors
    Index24 color;              // 0x20
    U8 shade;                   // 0x23: 0: no colour, else 1 + 254 * brightness

    Vec3f Normal() const { return normal; }
    int HasColor() const { int r = 1; if (shade == 0) r = 0; return r; }
    float Shade() const { return (float)(shade - 1) * (1.0f / 254.0f); }
    Vec3f Color() const;
    Vec3f& P0() const;
    Vec3f& P1() const;
    Vec3f& P2() const;
};
SIZE_CHECK(TerrainTriangle, 0x24);
OFFSET_CHECK(TerrainTriangle, normal, 0x08);
OFFSET_CHECK(TerrainTriangle, part, 0x1F);
OFFSET_CHECK(TerrainTriangle, shade, 0x23);

extern "C" {
extern GP(Vec3f) gPartCorners[];        // corners of the registered mesh parts, 256
extern GP(Vec3f) gPartColors[];        // colours of the registered mesh parts, 256
extern Vec3f gOctreeChildDirections[8];           // directions of the children of an octree cell
}

inline Vec3f TerrainTriangle::Color() const { return gPartColors[part][color.Get()]; }
inline Vec3f& TerrainTriangle::P0() const { return gPartCorners[part][corner0]; }
inline Vec3f& TerrainTriangle::P1() const { return gPartCorners[part][corner1]; }
inline Vec3f& TerrainTriangle::P2() const { return gPartCorners[part][corner2.Get()]; }

// Cube of an octree cell.
struct OctreeCube {
    Vec3f center;
    F32 half;                   // 0x0C

    OctreeCube& operator=(const OctreeCube& o) { center = o.center; half = o.half; return *this; }
    OctreeCube Child(int i) const
    {
        float s = half * 0.5f;
        Vec3f p = center + gOctreeChildDirections[i] * s;
        OctreeCube r;
        r.center = p;
        r.half = s;
        return r;
    }
};
SIZE_CHECK(OctreeCube, 0x10);

// Octree cell as stored: the triangles, then one word for every child whose bit is set in children.
struct OctreeNode {
    U16 children;
    U16 count;
    S32 data[1];
};

// Octree cell with a slot for each child, 0 where there is none. The methods are in game/inline/octree.h.
struct OctreeBranch {
    S32 count;
    GP(GP(TerrainTriangle)) triangles;
    GP(OctreeNode) children[8];     // 0x08

    OctreeBranch() {}
    OctreeBranch(const OctreeNode* node);
    OctreeBranch& operator=(const OctreeBranch& o);
    void SetCount(int n) { count = n; }
    void SetTriangles(void* t) { triangles = (GP(TerrainTriangle)*)t; }
    void Load(const OctreeNode* node);
    void Unpack(const OctreeNode* node);    // the same, also for no node
};

// The same with its cube.
struct OctreeCell : OctreeBranch {
    OctreeCube cube;                // 0x28

    OctreeCell();                           // an empty one
    OctreeCell(const OctreeCube& c, const OctreeNode* node);
    bool Contains(const Vec3f& p) const;
    int ChildAt(const Vec3f& p) const;      // number of the child that p is in
    OctreeCell Child(int i) const;
};
SIZE_CHECK(OctreeCell, 0x38);
OFFSET_CHECK(OctreeCell, cube, 0x28);

// The path from the root of an octree to a cell.
struct OctreePath {
    OctreeCell cells[32];
    S32 top;                        // 0x700

    OctreePath();
    OctreeCell& Top() { return cells[top]; }
    bool Contains(const Vec3f& p);
    int ChildAt(const Vec3f& p);
    int Depth() const { return top; }
    void Start(const OctreeCube& c, const OctreeNode* node);
    void Pop() { top--; }
    void Push(int i);
};
SIZE_CHECK(OctreePath, 0x704);

// Types of the collision data in a level file, for dblFindSection.
enum CollisionDataType {
    kDataTerrainMesh = 640,
    kDataStaticBoxes = 641,
    kDataCollisionBounds = 643
};

// Head of a mesh part in the file. The corners, the colours, the triangles and the octree follow it.
struct TerrainPartHeader {
    S32 version;
    Vec3f min, max;             // 0x04
    OctreeCube cube;            // 0x1C
    U32 cornerCount;            // 0x2C
    S32 triangleCount;          // 0x30
    S32 depth;                  // 0x34: levels of the octree
    U32 colorCount;             // 0x38
    S32 unk_3C;

    Vec3f* Corners() { return (Vec3f*)(this + 1); }
};
SIZE_CHECK(TerrainPartHeader, 0x40);
OFFSET_CHECK(TerrainPartHeader, depth, 0x34);

// Number of the current query. When it wraps, the numbers in the triangles are cleared.
struct TriangleStamp {
    S32 current;
    GP(TerrainTriangle) triangles;
    S32 count;

    void Set(TerrainTriangle* t, int n)
    {
        current = 0;
        triangles = t;
        count = n;
    }
    TriangleStamp() { Set(0, 0); }
    void Next()
    {
        current++;
        if (current == 0) {
            for (int i = 0; i < count; i++) triangles[i].stamp = 0;
            current = 1;
        }
    }
};

// All triangles of a mesh part.
struct TriangleRange {
    GP(TerrainTriangle) triangles;
    S32 count;

    TriangleRange();
    void Set(TerrainTriangle* t, int n);
};

// Triangles of one collision layer.
struct TerrainMeshPart {
    U32 layer;                  // 0x00: bit of the layer
    GP(TerrainPartHeader) header;
    GP(Vec3f) corners;
    GP(Vec3f) colors;
    U8 slot;                    // 0x10: result of TerrainMesh__RegisterPart
    GP(TerrainTriangle) triangles;      // 0x14
    GP(OctreeNode) root;        // 0x18
    TriangleStamp stamp;        // 0x1C
    TriangleRange all;          // 0x28: not read

    TerrainMeshPart();
    void Init(int layer, TerrainPartHeader* header);
    int Destroy();
};
SIZE_CHECK(TerrainMeshPart, 0x30);
OFFSET_CHECK(TerrainMeshPart, stamp, 0x1C);

// Collision mesh of a level or level section.
struct TerrainMesh {
    GP(U32) layers;             // 0x00: CCollisionMgr::layers
    TerrainMeshPart parts[32];  // 0x04
    S32 count;                  // 0x604
    GP(TerrainMesh) prev;       // 0x608
    GP(TerrainMesh) next;       // 0x60C

    TerrainMesh(U32* layersOn, U32* sizes, char* data, DatabaseFile* file);
    bool Active(const TerrainMeshPart& p) const { return (p.layer & *layers) != 0; }
    ~TerrainMesh();             // TerrainMesh__Destroy
};
SIZE_CHECK(TerrainMesh, 0x610);
OFFSET_CHECK(TerrainMesh, count, 0x604);

// A triangle with a fault, found by a test that retail does not have any more (its strings are left, see collision/terrain_mesh.cpp).
struct SuspectTriangle {
    GP(TerrainTriangle) triangle;
    U32 faults;

    enum {
        kRightHanded = 0x01,        // the normal points to the other side
        kUnitNormal = 0x02,         // its length is not 1
        // for each edge
        kCorner1 = 0x04, kMulti1 = 0x08,
        kCorner2 = 0x10, kMulti2 = 0x20,
        kCorner3 = 0x40, kMulti3 = 0x80
    };
};

// The edges of the triangles that a ray hit, each edge once, for debug drawing (descriptive name).
struct HitEdges {
    GP(MarkPool) pool;
    GP(PooledArray<Segment>) edges;
};

// All loaded terrain meshes as one shape.
struct MeshShape : CollisionShape {
    GP(U32) layers;             // 0x04: CCollisionMgr::layers
    List<TerrainMesh> meshes;   // 0x08
    SuspectTriangle suspects[0x200];    // 0x18
    U32 suspectCount;           // 0x1018

    MeshShape(U32* l) : CollisionShape(kShapeMesh), layers(l) { suspectCount = 0; }
};
SIZE_CHECK(MeshShape, 0x101C);
OFFSET_CHECK(MeshShape, suspectCount, 0x1018);

// Oriented box of the static scenery, 0x5C bytes in the file.
struct StaticBox : OwnedObbShape {
    U16 material;               // 0x58
    U8 surface;                 // 0x5A: surface type, 0xFF: none
};
SIZE_CHECK(StaticBox, 0x5C);
OFFSET_CHECK(StaticBox, surface, 0x5A);

// Node of the quadtree of the static boxes.
struct StaticBoxNode {
    RectXZ rect;
    GP(StaticBoxNode) children[4];  // 0x10
    GP(StaticBox) boxes;            // 0x20
    U32 count;                      // 0x24
};
SIZE_CHECK(StaticBoxNode, 0x28);

struct QuadtreeFile;

// Quadtrees of the static boxes, one for every collision layer. (The recovered function names call it a terrain quadtree.)
struct TerrainQuadtree {
    struct Part {
        U32 layer;
        GP(StaticBoxNode) root;
    };
    GP(U32) layers;                 // 0x00: CCollisionMgr::layers
    Part parts[32];                 // 0x04
    S32 count;                      // 0x104
    GP(TerrainQuadtree) prev;       // 0x108
    GP(TerrainQuadtree) next;       // 0x10C

    TerrainQuadtree(U32* layersOn, QuadtreeFile* file, char* trees);
    ~TerrainQuadtree();             // 0x802304BC
};
SIZE_CHECK(TerrainQuadtree, 0x110);
OFFSET_CHECK(TerrainQuadtree, count, 0x104);

// Triangles of the octree cells that a walk visited, in the upper end of the pool, and a cursor over them.
// Valid as long as stamp is the lock number of the pool.
struct TriangleCells {
    struct Cell {
        GP(GP(TerrainTriangle)) triangles;
        S32 count;
    };
    GP(MarkPool) pool;
    S32 count;
    GP(Cell) last;                  // cells are added downwards, so this is the first in memory
    S32 lock;                       // 0x0C
    S32 cell;                       // 0x10
    S32 triangle;                   // 0x14

    TriangleCells() { pool = 0; lock = 0; cell = 0; triangle = 0; }
    Cell& At(int i) { return last[count - i - 1]; }
    int Count() const { return count; }
    // Inline in game/terrain_walk.h
    void Release();                 // gives the memory back
    TerrainTriangle* Next(int stamp);   // the next triangle without this stamp, 0 at the end
};
SIZE_CHECK(TriangleCells, 0x18);

// Walk over the triangles near a box (descriptive name).
struct BoxToTerrain {
    Aabb box;
    TriangleCells found;            // 0x18
};
SIZE_CHECK(BoxToTerrain, 0x30);

// Walk along a segment through the octree cells (named after LineToTerrain__SetHitPoint).
struct LineToTerrain {
    Vec3f from, to;
    Vec3f mid, extent;              // 0x18
    Vec3f pos;                      // 0x30: centre of the current smallest cell
    F32 step;                       // 0x3C: size of the smallest cell
    OctreeCube root;                // 0x40
    GP(OctreeNode) node;            // 0x50
    U32 depth;                      // 0x54
    GP(MarkPool) pool;                  // 0x58
    S32 stop;                       // 0x5C: a hit was found, stop behind it
    Vec3f stopPos;                  // 0x60
    S32 done;                       // 0x6C
    OctreePath path;                // 0x70: to the current cell
    TriangleCells found;            // 0x774

    LineToTerrain();                // 0x801C14E8, inline in sound/collision_sound_occlusion.cpp
    void SetSegment(const Vec3f& a, const Vec3f& b)
    {
        from = a;
        to = b;
    }
};
SIZE_CHECK(LineToTerrain, 0x78C);
OFFSET_CHECK(LineToTerrain, done, 0x6C);
OFFSET_CHECK(LineToTerrain, found, 0x774);

// Walk over the triangles of one mesh, part after part, and over those of all meshes. First gives 0 if there are none, Next at the end.
// The methods are inline in game/terrain_walk.h.
struct BoxPartWalk {
    GP(TerrainMesh) mesh;
    GP(MarkPool) pool;              // 0x04
    S32 part;                       // 0x08
    BoxToTerrain walk;              // 0x0C

    int First(TerrainMesh* m);
    TerrainTriangle* Get(int stamp);
    TerrainTriangle* Next();
};
struct BoxTerrainWalk {
    GP(TerrainMesh) mesh;
    BoxPartWalk parts;              // 0x04

    int First(MeshShape* shape);
    TerrainTriangle* Next();
};
SIZE_CHECK(BoxTerrainWalk, 0x40);

// The same along a segment.
struct LinePartWalk {
    GP(MarkPool) pool;
    GP(TerrainMesh) mesh;           // 0x04
    S32 part;                       // 0x08
    LineToTerrain walk;             // 0x0C

    int First(TerrainMesh* m);
    TerrainTriangle* Next();
};
struct LineTerrainWalk {
    GP(TerrainMesh) mesh;
    LinePartWalk parts;             // 0x04

    void SetSegment(const Vec3f& from, const Vec3f& to);
    bool First(MeshShape* shape);
    TerrainTriangle* Next();
};
SIZE_CHECK(LineTerrainWalk, 0x79C);

#endif
