#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H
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

// Each of these arrays has one vtable in the game, which belongs to the file that builds the array.
extern template struct PooledArray<TriangleHit>;        // 0x8037FE30
extern template struct PooledArray<MeshFace>;           // 0x8037FEA8
extern template struct PooledArray<MeshVertex>;         // 0x8037FEC0
extern template struct PooledArray<MeshEdge>;           // 0x8037FED8
extern template struct PooledArray<Segment>;            // 0x8037FBC8
extern template struct PooledArray<Vec3f>;              // 0x8037FBE0
extern template struct PooledArray<GP(StaticBox)>;      // 0x8037FC60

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

// The interface of an entity with one shape, vtable 0x80344E68 (descriptive name).
class SingleShapeInterface : public CollisionInterface {
public:
    GP(CollisionShape) shape;   // 0x04

    SingleShapeInterface() { shape = 0; }
    void SetShape(void* s) { shape = (CollisionShape*)s; }
    virtual void* GetCollisionShape() { return shape; }            // slot 0, 0x80003EC0
};
SIZE_CHECK(SingleShapeInterface, 8);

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
    virtual ~CollisionPair();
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

// Octree cell with a slot for each child, 0 where there is none. The methods are inline in collision/terrain_octree.cpp.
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

    OctreeCell() {}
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

    void Next()
    {
        current++;
        if (current == 0) {
            for (int i = 0; i < count; i++) triangles[i].stamp = 0;
            current = 1;
        }
    }
};

// All triangles of a mesh part. The constructor and the setter are TriangleRange__ctor and TriangleRange__Set.
struct TriangleRange {
    GP(TerrainTriangle) triangles;
    S32 count;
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

    bool Active(const TerrainMeshPart& p) const { return (p.layer & *layers) != 0; }
    ~TerrainMesh();             // TerrainMesh__Destroy
};
SIZE_CHECK(TerrainMesh, 0x610);
OFFSET_CHECK(TerrainMesh, count, 0x604);

// A triangle recorded for debug drawing: two bits each for the normal and the three edges select the colours.
struct DrawnTriangle {
    GP(TerrainTriangle) triangle;
    U32 colors;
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
    DrawnTriangle drawn[0x200]; // 0x18
    U32 drawnCount;             // 0x1018

    MeshShape(U32* l) : CollisionShape(kShapeMesh), layers(l) { drawnCount = 0; }
};
SIZE_CHECK(MeshShape, 0x101C);
OFFSET_CHECK(MeshShape, drawnCount, 0x1018);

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

    LineToTerrain() asm("LineToTerrain__ctor");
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

// ---- The pair classes ----

// One of the two points where a ray crosses a surface.
struct RayCrossing {
    S32 face;                   // face of the box: axis * 2 + side
    F32 t;
};

// Ray with the terrain meshes, vtable 0x8037A2E0.
struct RayMeshPair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(MeshShape) mesh;         // 0x1C
    TriangleHit current;        // 0x20
    TriangleHit best;           // 0x34: the kept hit, no triangle if there is none
    GP(PooledArray<TriangleHit>) hits;  // 0x48: all hits, only with kRayAll
    LineTerrainWalk walk;       // 0x4C
    GP(CollisionPair) prevHit;  // 0x7E8: RayShape::hit before this pair
    F32 prevLimit;              // 0x7EC: limit of the ray before this pair

    RayMeshPair(MarkPool* p, RayShape* r, MeshShape* m) : CollisionPair(p, kPairRayMesh), ray(r), mesh(m)
    {
        walk.parts.pool = p;
        best.triangle = 0;
        hits = 0;
    }
    int Test() asm("RayMeshPair__Test");
    TriangleHit* Best() { if (!best.triangle) return 0; return &best; }
    const TriangleHit* Best() const { if (!best.triangle) return 0; return &best; }
    virtual ~RayMeshPair();     // 0x801C1554
};
SIZE_CHECK(RayMeshPair, 0x7F0);
OFFSET_CHECK(RayMeshPair, best, 0x34);
OFFSET_CHECK(RayMeshPair, walk, 0x4C);
OFFSET_CHECK(RayMeshPair, prevHit, 0x7E8);

// Ray with oriented box, vtable 0x8037FE18.
struct RayObbPair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(ObbShape) box;           // 0x1C
    U32 done;                   // 0x20: kDone
    S32 hit;                    // 0x24
    S32 entered, left;          // 0x28: the entry and the exit count for this ray
    RayCrossing entry, exit;    // 0x30
    Vec3f entryPos, entryNormal;    // 0x40
    Vec3f exitPos, exitNormal;  // 0x58
    S32 linked;                 // 0x70: this pair is or was RayShape::hit
    GP(CollisionPair) prevHit;  // 0x74
    F32 prevLimit;              // 0x78
    Vec3f pos, normal;          // 0x7C

    enum { kDoneEntryPos = 2, kDoneEntryNormal = 4, kDoneExitPos = 8, kDoneExitNormal = 0x10 };

    // Takes the pair out of the ray, if it is the kept hit: the ray gets back the hit and the limit from before it.
    static void Unlink(RayShape* ray, void* pair, CollisionPair* prev, float limit)
    {
        if (ray->active && pair == ray->hit) {
            ray->hit = prev;
            ray->SetLimit(limit);
        }
    }
    void Unlink() { if (linked) Unlink(ray, this, prevHit, prevLimit); }
    RayObbPair() : CollisionPair(0, kPairRayObb) { ray = 0; box = 0; linked = 0; done = 0; }
    RayObbPair(MarkPool* p, RayShape* r, ObbShape* b) : CollisionPair(p, kPairRayObb), ray(r), box(b) { linked = 0; done = 0; }
    void Set(RayShape* r, ObbShape* b) { Unlink(); box = b; linked = 0; done = 0; ray = r; }
    virtual ~RayObbPair();      // 0x80237B44
};
SIZE_CHECK(RayObbPair, 0x94);
OFFSET_CHECK(RayObbPair, linked, 0x70);
OFFSET_CHECK(RayObbPair, pos, 0x7C);

// Ray with axis-aligned box, vtable 0x8037FE00.
struct RayAabbPair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(AabbShape) box;          // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    S32 entered, left;          // 0x28
    RayCrossing entry, exit;    // 0x30
    Vec3f entryPos, exitPos;    // 0x40
    S32 linked;                 // 0x58
    GP(CollisionPair) prevHit;  // 0x5C
    F32 prevLimit;              // 0x60
    Vec3f pos, normal;          // 0x64

    RayAabbPair(MarkPool* p, RayShape* r, AabbShape* b) : CollisionPair(p, kPairRayAabb), ray(r), box(b) { linked = 0; done = 0; }
    virtual ~RayAabbPair();     // 0x80237C00
};
SIZE_CHECK(RayAabbPair, 0x7C);
OFFSET_CHECK(RayAabbPair, linked, 0x58);
OFFSET_CHECK(RayAabbPair, pos, 0x64);

// Ray with sphere, vtable 0x8037FDE8.
struct RaySpherePair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(SphereShape) sphere;     // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    S32 farCounts, nearCounts;  // 0x28
    F32 farT, nearT;            // 0x30
    char unk_38[0x30];
    S32 linked;                 // 0x68
    GP(CollisionPair) prevHit;  // 0x6C
    F32 prevLimit;              // 0x70
    Vec3f pos, normal;          // 0x74

    RaySpherePair(MarkPool* p, RayShape* r, SphereShape* s) : CollisionPair(p, kPairRaySphere), ray(r), sphere(s) { linked = 0; done = 0; }
    virtual ~RaySpherePair();   // 0x80237CBC
};
SIZE_CHECK(RaySpherePair, 0x8C);
OFFSET_CHECK(RaySpherePair, linked, 0x68);
OFFSET_CHECK(RaySpherePair, pos, 0x74);

// Axis-aligned with oriented box, vtable 0x8037FEF0.
struct AabbObbPair : CollisionPair {
    GP(AabbShape) aabb;         // 0x18
    GP(ObbShape) obb;           // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24

    AabbObbPair(MarkPool* p, AabbShape* a, ObbShape* b) : CollisionPair(p, kPairAabbObb), aabb(a), obb(b) { done = 0; }
    int Test() asm("AabbObbPair__Test");
    virtual ~AabbObbPair();     // 0x80237A50
};
SIZE_CHECK(AabbObbPair, 0x28);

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

// Two oriented boxes, vtable 0x803736A8.
struct ObbObbPair : CollisionPair {
    GP(ObbShape) a;             // 0x18
    GP(ObbShape) b;             // 0x1C
    U32 done;                   // 0x20: kDone
    S32 spheresHit;             // 0x24: the bounding spheres touch
    S32 hit;                    // 0x28
    F32 depth[15];              // 0x2C: overlap on the axes of a, of b and on their cross products
    Vec3f axis;                 // 0x68
    Mtx44 relative;             // 0x74: frame of a in the frame of b
    S32 count;                  // 0xB4
    S32 keys[48];               // 0xB8: axis * 2 + side of the face that cut the edge, | kFaceOfB
    Vec3f points[48];           // 0x178
    Vec3f pushAxis;             // 0x3B8: from the faces that were cut
    S32 fit;                    // 0x3C4
    Vec3f pos;                  // 0x3C8
    Vec3f normal;               // 0x3D4

    enum { kFaceOfB = 8 };      // bit of a key
    enum { kDoneSpheres = 1, kDoneBoxes = 2, kDoneRelative = 8, kDonePoints = 0x10, kDoneAxis = 0x20, kDoneNormal = 0x40 };

    ObbObbPair(MarkPool* p, ObbShape* x, ObbShape* y) : CollisionPair(p, kPairObbObb), a(x), b(y) { done = 0; }
    int Test() asm("ObbObbPair__Test");
    virtual ~ObbObbPair();      // 0x80181448
};
SIZE_CHECK(ObbObbPair, 0x3E0);
OFFSET_CHECK(ObbObbPair, relative, 0x74);
OFFSET_CHECK(ObbObbPair, points, 0x178);
OFFSET_CHECK(ObbObbPair, fit, 0x3C4);

// Sphere with oriented box, vtable 0x8037FD88.
struct SphereObbPair : CollisionPair {
    GP(SphereShape) sphere;     // 0x18
    GP(ObbShape) box;           // 0x1C
    U32 done;                   // 0x20: kDone
    S32 spheresHit;             // 0x24
    S32 hit;                    // 0x28
    S32 inside;                 // 0x2C: the centre is in the box
    Vec3f point;                // 0x30: point of the box nearest to the centre

    enum { kDoneSpheres = 1, kDoneBox = 2 };

    SphereObbPair(MarkPool* p, SphereShape* s, ObbShape* b) : CollisionPair(p, kPairSphereObb), sphere(s), box(b) { done = 0; }
    int Test() asm("SphereObbPair__Test");
    virtual ~SphereObbPair();   // 0x80237D78
};
SIZE_CHECK(SphereObbPair, 0x3C);
OFFSET_CHECK(SphereObbPair, point, 0x30);

// Triangle that touches a box or a sphere. The fields after normal are only set for an oriented box.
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

// The triangles that touch a shape. Vertices and edges are filled in when they are asked for.
struct MeshFaces {
    S32 unk_00;
    GP(MarkPool) pool;          // 0x04
    S32 open;                   // 0x08: triangles are being added
    GP(PooledArray<MeshFace>) faces;        // 0x0C
    GP(PooledArray<MeshVertex>) vertices;   // 0x10
    GP(PooledArray<MeshEdge>) edges;        // 0x14

    MeshFaces() { unk_00 = 5; pool = 0; open = 0; faces = 0; vertices = 0; edges = 0; }
    int Count() const { if (faces) return faces->Count(); return 0; }
};
SIZE_CHECK(MeshFaces, 0x18);

// Polygon in which a plane cuts a box. It always has six corners; where the cut has fewer, two of them are at the same place.
struct PlaneCut {
    Vec3f v[6];
    U8 valid;                   // 0x48: one bit for each corner that is set
    U8 fresh;                   // 0x49: the same without the copies of a neighbour

    // Inline in collision/obb_mesh_pair.cpp
    void Mark(U8 b);
    void SolveX(int i, U8 b, float x, float y, float z, const Vec3f& n);
    void SolveY(int i, U8 b, float y, float x, float z, const Vec3f& n);
    void SolveZ(int i, U8 b, float z, float x, float y, const Vec3f& n);
    int Cut(const ObbShape* box, const Vec3f& n, const Vec3f& p);
};
SIZE_CHECK(PlaneCut, 0x4C);

// Cursor over the contact points of an ObbMeshPair: triangle by triangle, corner by corner of the cut (for ObbMeshPair__FirstContactPoint
// and ObbMeshPair__NextContactPoint).
struct ContactCursor {
    S32 face;
    PlaneCut cut;               // 0x04
    S32 axis;                   // 0x50: largest component of the normal; the test in the triangle leaves it out
    S32 corner;                 // 0x54: 0: the cut of this face is not made yet

    // Inline in collision/obb_mesh_pair.cpp
    void SetAxis(const Vec3f& normal);
    int InTriangle(const MeshFace* f);
};
SIZE_CHECK(ContactCursor, 0x58);
OFFSET_CHECK(ContactCursor, corner, 0x54);

// Oriented box with the terrain meshes, vtable 0x8037FDD0.
struct ObbMeshPair : CollisionPair {
    GP(ObbShape) box;           // 0x18
    GP(MeshShape) mesh;         // 0x1C
    U32 done;                   // 0x20: kDone
    S32 hit;                    // 0x24
    MeshFaces touching;         // 0x28
    BoxTerrainWalk walk;        // 0x40
    Vec3f normalSum;            // 0x80
    char unk_8C[0x1C];
    GP(PooledArray<Vec3f>) crossings;   // 0xA8: edges of the mesh with faces of the box
    GP(PooledArray<Vec3f>) inner;       // 0xAC: vertices of the mesh in the box

    enum { kDoneNormalSum = 2, kDoneCrossings = 8, kDoneInner = 0x10 };

    ObbMeshPair(MarkPool* p, ObbShape* b, MeshShape* m) : CollisionPair(p, kPairObbMesh), box(b), mesh(m)
    {
        walk.parts.pool = p;
        crossings = 0;
        inner = 0;
        done = 0;
    }
    int Test() asm("ObbMeshPair__Test");
    virtual ~ObbMeshPair();     // 0x8022B6A4
};
SIZE_CHECK(ObbMeshPair, 0xB0);
OFFSET_CHECK(ObbMeshPair, normalSum, 0x80);
OFFSET_CHECK(ObbMeshPair, crossings, 0xA8);

// Axis-aligned box with the terrain meshes, vtable 0x8037FE90.
struct AabbMeshPair : CollisionPair {
    GP(AabbShape) box;          // 0x18
    GP(MeshShape) mesh;         // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    MeshFaces touching;         // 0x28
    BoxTerrainWalk walk;        // 0x40

    AabbMeshPair(MarkPool* p, AabbShape* b, MeshShape* m) : CollisionPair(p, kPairAabbMesh), box(b), mesh(m) { walk.parts.pool = p; done = 0; }
    virtual ~AabbMeshPair();    // 0x802195CC
};
SIZE_CHECK(AabbMeshPair, 0x80);

// Sphere with the terrain meshes, vtable 0x8037FDA0.
struct SphereMeshPair : CollisionPair {
    GP(SphereShape) sphere;     // 0x18
    GP(MeshShape) mesh;         // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    MeshFaces touching;         // 0x28
    BoxTerrainWalk walk;        // 0x40

    SphereMeshPair(MarkPool* p, SphereShape* b, MeshShape* m) : CollisionPair(p, kPairSphereMesh), sphere(b), mesh(m) { walk.parts.pool = p; done = 0; }
    virtual ~SphereMeshPair();  // 0x802331F0
};
SIZE_CHECK(SphereMeshPair, 0x80);

// Point and normal of the hit that a ray kept; 0 if its mode does not keep one.
inline int GetHitPos(const RayShape& ray, Vec3f& out)
{
    if (!ray.KeepsHit()) return 0;
    const CollisionPair* p = ray.hit;
    switch (p->kind) {
    case kPairRayMesh: out = ((const RayMeshPair*)p)->Best()->pos; break;
    case kPairRayObb: out = ((const RayObbPair*)p)->pos; break;
    case kPairRayAabb: out = ((const RayAabbPair*)p)->pos; break;
    default: return 0;
    }
    return 1;
}
inline int GetHitNormal(const RayShape& ray, Vec3f& out)
{
    if (!ray.KeepsHit()) return 0;
    const CollisionPair* p = ray.hit;
    switch (p->kind) {
    case kPairRayMesh: out = ((const RayMeshPair*)p)->Best()->triangle->Normal(); break;
    case kPairRayObb: out = ((const RayObbPair*)p)->normal; break;
    case kPairRayAabb: out = ((const RayAabbPair*)p)->normal; break;
    default: return 0;
    }
    return 1;
}

// ---- Pairs on the stack ----

extern "C" {
extern char PooledObject__vtable[];             // vtable of PooledObject
extern char ObbObbPair__vtable[];             // vtable of ObbObbPair
}

// Base of the pairs that a test makes on the stack. Their destructor is inline; the virtual one of the classes above would be a call.
struct StackPooledObject {
    GP(MarkPool) pool;
    S32 prev, self, end;
    GP(char) vtable;            // 0x10

    StackPooledObject(MarkPool* p) { vtable = PooledObject__vtable; pool = p; }
    ~StackPooledObject() { vtable = PooledObject__vtable; }
};

// ObbObbPair on the stack.
struct StackObbObbPairBase : StackPooledObject {
    S32 kind;                   // 0x14
    GP(ObbShape) a;             // 0x18
    GP(ObbShape) b;             // 0x1C

    StackObbObbPairBase(MarkPool* p, int k, ObbShape* x, ObbShape* y) : StackPooledObject(p) { kind = k; vtable = ObbObbPair__vtable; a = x; b = y; }
};
struct StackObbObbPair : StackObbObbPairBase {
    U32 done;                   // 0x20
    S32 spheresHit;             // 0x24
    S32 hit;                    // 0x28
    char unk_2C[0x14C];
    Vec3f points[48];           // 0x178: as an array, because its construction leaves a loop
    char unk_3B8[0x28];

    StackObbObbPair(ObbShape* x, ObbShape* y) : StackObbObbPairBase(0, kPairObbObb, x, y) { done = 0; }
    ObbObbPair* Pair() { return (ObbObbPair*)(void*)this; }
    int Test() { return Pair()->Test(); }
};
SIZE_CHECK(StackObbObbPair, sizeof(ObbObbPair));
OFFSET_CHECK(StackObbObbPair, points, 0x178);

// ---- Contacts ----

// Two shapes that touch, vtable 0x8037FE60. Holds the pair.
struct Touch : PooledObject {
    GP(CollisionShape) a;       // 0x14
    GP(CollisionShape) b;       // 0x18: of the static boxes a StaticBox
    GP(CollisionPair) pair;     // 0x1C
    GP(Contact) contact;        // 0x20
    GP(Touch) prev;             // 0x24
    GP(Touch) next;             // 0x28
    S32 ownsPair;               // 0x2C
    S32 owned;                  // 0x30: deleted with the contact

    Touch(MarkPool* p, CollisionShape* x, CollisionShape* y, CollisionPair* q, int own) : PooledObject(p)
    {
        a = x;
        b = y;
        pair = q;
        contact = 0;
        prev = 0;
        next = 0;
        ownsPair = own;
        owned = 0;
    }
    bool Is(const CollisionPair* p) const { return pair == p; }
    virtual ~Touch();           // 0x80237DAC
};
SIZE_CHECK(Touch, 0x34);
OFFSET_CHECK(Touch, pair, 0x1C);
OFFSET_CHECK(Touch, owned, 0x30);

struct Contact;

// Result of a query: the contacts found (name from the class evidence, descriptive). Its destructor deletes the owned ones.
struct PooledListChunk : PooledObject {
    GP(Contact) items;          // 0x14
    PooledListChunk(MarkPool* p) : PooledObject(p)
    {
        items = 0;
    }
    void Add(Contact* n, int own);
    virtual ~PooledListChunk(); // slot 0, 0x80003EC8, vtable 0x80344E50
};
SIZE_CHECK(PooledListChunk, 0x18);

// Two entities that touch, with their touching shapes, vtable 0x8037FE78.
struct Contact : PooledObject {
    GP(CStageEntity) a;         // 0x14: the entity that asked
    GP(CStageEntity) b;         // 0x18
    GP(Touch) touches;          // 0x1C
    GP(PooledListChunk) list;   // 0x20
    GP(Contact) prev;           // 0x24
    GP(Contact) next;           // 0x28
    GP(Contact) chain;          // 0x2C: next contact of the same two entities (ProtagonistSubgroup__ChainPairContacts)
    S32 owned;                  // 0x30: deleted with the list

    Contact(MarkPool* p) : PooledObject(p)
    {
        a = 0;
        b = 0;
        touches = 0;
        list = 0;
        prev = 0;
        next = 0;
        owned = 0;
    }
    void Add(Touch* t, int own)
    {
        Touch* h = touches;
        t->contact = this;
        t->prev = 0;
        t->next = h;
        t->owned = own;
        touches = t;
    }
    virtual ~Contact();         // 0x80237ED8

    // The first contact of a query result.
    static Contact* First(const PooledListChunk* list) { return list->items; }
};
SIZE_CHECK(Contact, 0x34);
OFFSET_CHECK(Contact, touches, 0x1C);
OFFSET_CHECK(Contact, next, 0x28);
OFFSET_CHECK(Contact, owned, 0x30);

inline void PooledListChunk::Add(Contact* n, int own)
{
    Contact* head = items;
    n->list = this;
    n->prev = 0;
    n->next = head;
    n->owned = own;
    items = n;
}

// Deletes the contacts that belong to the list.
inline PooledListChunk::~PooledListChunk()
{
    while (items) {
        Contact* c = items;
        if (c->owned) {
            items = c->next;
            if (c) PoolDelete(c);
        } else {
            items = c->next;
        }
    }
}

// ---- Quadtree of the moving entities ----

struct SpatialNode;

// Entry of an entity in the quadtree. It stays in the tree as long as the entity is on the stage.
struct SpatialEntry {
    RectXZ rect;
    GP(SpatialNode) node;       // 0x10
    GP(CStageEntity) entity;    // 0x14
    GP(SpatialEntry) prev;      // 0x18
    GP(SpatialEntry) next;      // 0x1C

    SpatialEntry(CStageEntity* e);  // inline in game/spatial_tree.h
};
SIZE_CHECK(SpatialEntry, 0x20);

// Node of the quadtree.
struct SpatialNode {
    RectXZ rect;
    List<SpatialEntry> entries;     // 0x10
    GP(SpatialNode) children[4];    // 0x20

    SpatialNode() : entries(0) {}   // the list does not own the entries
    void Collect(Array<GP(CStageEntity)>* out, RectXZ* r) asm("SpatialTree__CollectEntriesOverlappingBounds");
    // The same for the root: the game has this step inlined.
    void Query(Array<GP(CStageEntity)>* out, RectXZ* r)
    {
        if (rect.Overlaps(r)) {
            for (SpatialEntry* e = entries.head; e; e = e->next) out->Add(e->entity);
            if (children[0]) ((SpatialNode*)children[0])->Collect(out, r);
            if (children[1]) ((SpatialNode*)children[1])->Collect(out, r);
            if (children[2]) ((SpatialNode*)children[2])->Collect(out, r);
            if (children[3]) ((SpatialNode*)children[3])->Collect(out, r);
        }
    }
};
SIZE_CHECK(SpatialNode, 0x30);

// Quadtree over the ground plane (named after SpatialTree__CollectEntriesOverlappingBounds).
struct SpatialTree : SpatialNode {
    NodePool<SpatialNode> nodePool;     // 0x30
    NodePool<SpatialEntry> entryPool;   // 0x40
    RingRef<SpatialEntry> all;          // 0x50
    F32 minArea;                        // 0x58: smaller nodes are not divided
    Array<GP(CStageEntity)> results;    // 0x5C: of the last search

    // The tree covers a square with twice the side of the area. minSize: side of the smallest node that is divided.
    SpatialTree(const RectXZ& area, float minSize);     // inline in collision/collision_mgr.cpp
    ~SpatialTree() {}
};
SIZE_CHECK(SpatialTree, 0x74);
OFFSET_CHECK(SpatialTree, all, 0x50);
OFFSET_CHECK(SpatialTree, results, 0x5C);

// ---- The static world ----

// The terrain meshes as an entity (type string "Terrain", the class name is descriptive), vtable 0x8037FD48. Its one shape is the mesh.
class CStageTerrain : public CStageEntity {
public:
    MeshShape mesh;                 // 0x34

    CStageTerrain(U32* layers) : CStageEntity(kClass_Terrain[0]), mesh(layers)
    {
        category |= kLayerTerrain;
        shape = &mesh;
        ignoreActor = 0;
        selectShape = 0;
    }
    virtual void DebugDraw(Contact* contact);                     // slot 3, CStageTerrain__DebugDrawContact
    virtual const char* GetTypeName();                                  // slot 4, CStageTerrain__GetTypeName
};
SIZE_CHECK(CStageTerrain, 0x1050);
OFFSET_CHECK(CStageTerrain, mesh, 0x34);

// The static boxes near the entity that asks, one shape after the other, vtable 0x8037FCE8 (descriptive name).
class FoundBoxes : public CollisionInterface {
public:
    GP(MarkPool) pool;                          // 0x04
    GP(PooledArray<GP(StaticBox)>) boxes;       // 0x08, in the pool
    S32 current;                                // 0x0C: -1 before the first box

    FoundBoxes() { boxes = 0; }
    void SetPool(MarkPool* p) { pool = p; }
    virtual void* GetCollisionShape();                             // slot 0, StaticBoxIterator__GetShape
    virtual CollisionInterface* NextChild();
};
SIZE_CHECK(FoundBoxes, 0x10);

// The static boxes as an entity (type string "Static", the class name is descriptive), vtable 0x8037FCA8, as the root of its shape tree
// 0x8037FC78.
class CStageStatic : public CStageEntity, public CollisionInterface {
public:
    GP(U32) layers;                 // 0x38: CCollisionMgr::layers
    List<TerrainQuadtree> parts;    // 0x3C
    FoundBoxes found;               // 0x4C

    CStageStatic(U32* l) : CStageEntity(kClass_Static[0]), layers(l)
    {
        category |= kLayerStaticBoxes;
        found.SetPool(0);
    }
    ~CStageStatic() {}
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);   // slot 1, CStageStatic__GetCollisionInterface
    virtual int EndCollision(Contact* contact);                      // slot 2, CStageStatic__EndCollision
    virtual void DebugDraw(Contact* contact);                     // slot 3, CStageStatic__DebugDraw
    virtual const char* GetTypeName();                                  // slot 4, CStageStatic__GetTypeName
    virtual void* GetCollisionShape();
    virtual CollisionInterface* NextChild();               // slot 3, CStageStatic__NextBox
};
SIZE_CHECK(CStageStatic, 0x5C);
OFFSET_CHECK(CStageStatic, layers, 0x38);
OFFSET_CHECK(CStageStatic, found, 0x4C);

// ---- Zones ----

// Region on the stage, sphere or box; only the environment sounds use them, vtable 0x80382AC8 (name from the message "ZoneGrid %dx%d used %d bytes.").
class Zone {
public:
    S32 id;
    // vtable pointer at 0x04

    Zone() {}
    Zone(int n) { id = n; }
    virtual ~Zone();                                // slot 0, 0x8026B9A4
    virtual RectXZ GetBoundsXZ() = 0;               // slot 1
    virtual int IntersectsRect(const RectXZ& r) = 0; // slot 2
    virtual int Contains(const Vec3f& p) = 0;       // slot 3
    virtual int IsActive() = 0;                     // slot 4
    virtual void DebugDraw();                       // slot 5, 0x8026B9D8

    int Id() const { return id; }
};
SIZE_CHECK(Zone, 8);

// Vtable 0x80384C60, slot 4 is still pure.
class ZoneSphere : public Zone {
public:
    Vec3f center;               // 0x08
    F32 radius;                 // 0x14

    ZoneSphere() {}
    ZoneSphere(int id, const Vec3f& center, float radius);
    virtual ~ZoneSphere();                          // 0x802C54CC
    virtual RectXZ GetBoundsXZ();                   // 0x802C3DE0
    virtual int IntersectsRect(const RectXZ& r);    // 0x802C3E20
    virtual int Contains(const Vec3f& p);           // 0x802C3F24
    virtual void DebugDraw();                       // 0x802C3FB0
};
SIZE_CHECK(ZoneSphere, 0x18);

// Vtable 0x80384C20, slot 4 is still pure.
class ZoneBox : public Zone {
public:
    OwnedObbShape box;          // 0x08

    ZoneBox() {}
    ZoneBox(int id, const ObbShape& box);      // copies the frame of the box
    virtual ~ZoneBox();                             // 0x802C5500
    virtual RectXZ GetBoundsXZ();                   // 0x802C4110
    virtual int IntersectsRect(const RectXZ& r);    // 0x802C42DC
    virtual int Contains(const Vec3f& p);           // 0x802C4390
    virtual void DebugDraw();                       // 0x802C4498
};
SIZE_CHECK(ZoneBox, 0x60);

// Cell of a ZoneGrid: the zones that touch it. The game destroys the array of them in a loop, so the empty destructor is written.
struct ZoneCell {
    GP(GP(Zone)) zones;
    S32 count;

    ZoneCell() {}
    ~ZoneCell() {}
};
SIZE_CHECK(ZoneCell, 8);

// Grid over the ground plane (name from the same message).
struct ZoneGrid {
    RectXZ rect;
    F32 cellSize, invCellSize;  // 0x10
    S32 countX, countZ;         // 0x18
    RingRef<Zone> zones;        // 0x20
    S32 maxZones;               // 0x28: largest number of zones that a search visits
    S32 built;                  // 0x2C
    GP(GP(Zone)) lists;         // 0x30: memory of all cells
    GP(ZoneCell) cells;         // 0x34: the used cells, the first is everywhere
    GP(GP(ZoneCell)) table;     // 0x38: the cell of each place, 0 if no zone touches it
    GP(ZoneCell) everywhere;    // 0x3C: zones that every search visits: they cover at least half of the grid or lie outside of it
};
SIZE_CHECK(ZoneGrid, 0x40);
OFFSET_CHECK(ZoneGrid, zones, 0x20);

// ---- The volumes of a body ----

// Oriented box of one part of a body, vtable 0x80384BF0.
class CollisionVolume : public CollisionInterface {
public:
    OwnedObbShape box;          // 0x04

    CollisionVolume() {}
    virtual void* GetCollisionShape();                             // slot 0, 0x802C5534
};
SIZE_CHECK(CollisionVolume, 0x5C);

// The volumes of a body inside one bounding box, vtable 0x80384BC0 (named after CollisionVolumeSet__Next).
class CollisionVolumeSet : public CollisionInterface {
public:
    GP(ObbShape) bounds;        // 0x04
    GP(CollisionVolume) volumes;    // 0x08
    S32 count;                  // 0x0C
    S32 capacity;               // 0x10
    S32 current;                // 0x14: -1 before the first volume, count when the bounds were not touched

    CollisionVolumeSet(ObbShape* bounds, int count);
    ~CollisionVolumeSet();
    virtual void* GetCollisionShape();                             // slot 0, 0x802C37C0, the bounds
    virtual int RejectsPair(CollisionPair* pair);            // slot 1, 0x802C37C8, rejects: only the volumes count
    virtual void ReportCollision(int report, Touch* touch);      // slot 2, 0x802C37D0
    virtual CollisionInterface* NextChild();               // slot 3, CollisionVolumeSet__Next
};
SIZE_CHECK(CollisionVolumeSet, 0x18);

// ---- Surface types and tables ----

// List of names, base of the *.tbl loaders, vtable 0x8037B960.
class NameTable {
public:
    S32 count;
    // vtable pointer at 0x04
    virtual const char* GetEntryName(int i) = 0;        // slot 0
    virtual int FormatHeader(char* buf, int size);      // slot 1, 0x801D58DC
    virtual const char* FormatRow(int i, char* buf, int size);  // slot 2, 0x801D58E4
};
SIZE_CHECK(NameTable, 8);

// Names from the lines of a file, tables\WhlType.tbl and tables\AvaType.tbl, vtable 0x8037B938.
class SurfaceTypeTable : public NameTable {
public:
    struct Entry {
        GP(char) name;
        S32 unk_04;
    };
    GP(Entry) entries;          // 0x08

    SurfaceTypeTable() asm("NameList__Construct");
    virtual const char* GetEntryName(int i);            // NameList__GetEntryName
};
SIZE_CHECK(SurfaceTypeTable, 0xC);

// The surface types of the level, vtable 0x80381058 (named after CSurfaceTable__FindType). Names come from the level
// file and from a text file with entries name:state.
class CSurfaceTable : public NameTable {
public:
    struct Entry {
        GP(char) name;
        S32 fromFile;           // 0x04: not in the level file
        S32 kinetic;            // 0x08: the state; only these are rows of the pair table
        S32 fixed;              // 0x0C: the state was given in the file
    };
    S32 kineticCount;           // 0x08
    GP(Entry) entries;          // 0x0C
    S32 maxLength;              // 0x10: longest name

    CSurfaceTable() asm("SurfaceType__Construct");
    virtual const char* GetEntryName(int i);            // SurfaceType__GetEntryName
    virtual int FormatHeader(char* buf, int size);      // SurfaceType__FormatHeader
    virtual const char* FormatRow(int i, char* buf, int size);  // SurfaceType__FormatRow
};
SIZE_CHECK(CSurfaceTable, 0x14);
OFFSET_CHECK(CSurfaceTable, entries, 0xC);

class SurfacePairTable;

// One property set of a pair table, vtable 0x8037B8C0. It has one cell for every pair.
class SurfaceRecord {
public:
    GP(SurfacePairTable) table; // 0x00
    GP(SurfaceRecord) next;     // 0x04
    // vtable pointer at 0x08

    SurfaceRecord() { table = 0; next = 0; }
    virtual ~SurfaceRecord();                                   // slot 0, 0x801CEC4C
    virtual void AllocateCells(int count) = 0;                  // slot 1
    virtual int ReadProperty(const char* name, int pair) = 0;   // slot 2, 0 if the name is not one of its own
    virtual void WriteProperties(int pair) = 0;                 // slot 3
    virtual void FreeCells() = 0;                               // slot 4
};
SIZE_CHECK(SurfaceRecord, 0xC);

// Table for pairs of surface types, a *.tbd file, vtable 0x8037B8F8.
class SurfacePairTable {
public:
    S32 pairCount;              // 0x00
    GP(SurfaceRecord) records;  // 0x04
    TableReader reader;         // 0x08
    GP(File) output;            // 0x0C
    // vtable pointer at 0x10

    SurfacePairTable() asm("TableSet__Construct");
    virtual ~SurfacePairTable();                                // slot 0, 0x801CE5E8
    virtual void Clear();                                       // slot 1, 0x801CE640
    virtual int FindRow(const char* name) = 0;                  // slot 2
    virtual int FindColumn(const char* name) = 0;               // slot 3
    virtual int GetPair(int row, int column) = 0;               // slot 4, -1 if there is none
    virtual int GetPairNames(int pair, const char** row, const char** column) = 0;  // slot 5
};
SIZE_CHECK(SurfacePairTable, 0x14);
OFFSET_CHECK(SurfacePairTable, output, 0xC);

// Table of the pairs of level surface types (each pair once), vtable 0x803810A8, tables\SurfSurf.tbd.
class SurfacePairMap : public SurfacePairTable {
public:
    GP(CSurfaceTable) types;    // 0x14
    S32 rowCount;               // 0x18: kinetic types, they are the first rows and columns
    S32 columnCount;            // 0x1C: all types
    GP(S32) toIndex;            // 0x20: type to row or column
    GP(S32) toType;             // 0x24

    SurfacePairMap() asm("SurfacePairMap__Construct");
    virtual ~SurfacePairMap();
    virtual void Clear();                                       // SurfacePairMap__Clear
    virtual int FindRow(const char* name);
    virtual int FindColumn(const char* name);
    virtual int GetPair(int row, int column);
    virtual int GetPairNames(int pair, const char** row, const char** column);
    int GetCompactPairIndex(int a, int b) asm("SurfacePairMap__GetCompactPairIndex");
    // The same inline: the number of the pair of two indices, -1 if neither is a row.
    int GetCompactPair(int a, int b) const
    {
        if (a > b) {
            int t = a;
            a = b;
            b = t;
        }
        if (a >= rowCount) return -1;
        return b + ((a * ((columnCount << 1) - a - 1)) >> 1);
    }
};
SIZE_CHECK(SurfacePairMap, 0x28);

// Table with a type list each for rows and columns; the wheel and the avatar table are such (vtables 0x803665F0, 0x8036A8A8).
class SurfaceTable : public SurfacePairTable {
public:
    GP(NameTable) rowTypes;     // 0x14
    GP(NameTable) columnTypes;  // 0x18
    S32 rowCount;               // 0x1C
    S32 columnCount;            // 0x20
};
SIZE_CHECK(SurfaceTable, 0x24);
OFFSET_CHECK(SurfaceTable, rowCount, 0x1C);

// Editor side of a surface record: a table of cells of type T with row and column names (descriptive name). Some slots
// are not declared with their arguments because no caller is known.
template <class T> class RecordTableBase {
public:
    // vtable pointer at 0x00
    virtual void GetCellOf(int row, int column, T* out) = 0;        // slot 0
    virtual void SetCellOf(int row, int column, const T* v) = 0;    // slot 1
    virtual int Save(const char* name);                             // slot 2
    virtual int Load(const char* name);                             // slot 3
    virtual int AddName(const char* name, int isRow);               // slot 4
    virtual int Apply(void* edit);                                  // slot 5
    virtual ~RecordTableBase();                                     // slot 6
    virtual T* GetCell(int row, int column);                        // slot 7
    virtual const char* GetTypeName() = 0;                          // slot 8
    virtual int GetVersion() = 0;                                   // slot 9
    virtual void Refresh();                                         // slot 10
    virtual void OnChanged();                                 // slot 11
    virtual void OnFirstChange() = 0;                             // slot 12
    virtual int Read(void* file, void* cell, int size, int version);    // slot 13, one cell of a file with this version
};
template <class T> class RecordTable : public RecordTableBase<T> {
public:
    GP(T) cells;                // 0x04
    S32 rowCount;               // 0x08
    S32 columnCount;            // 0x0C
    GP(GP(char)) rowNames;      // 0x10
    GP(GP(char)) columnNames;   // 0x14
    GP(char) path;              // 0x18
    S32 ready;                  // 0x1C
};

// Record of a pair table with cells of type T.
template <class T> class SurfaceRecordOf : public SurfaceRecord, public RecordTable<T> {
public:
    GP(T) properties;           // 0x2C: one for every pair
};

// What happens between two surfaces, tables\SurfSurf.tbd (field names original, record type "SurfSurf").
struct SurfacePair {
    S32 collisionType;
    F32 cor;                    // coefficient of restitution
    F32 cog;
};
SIZE_CHECK(SurfacePair, 0xC);

// Vtables 0x803795A0 and, for the table side, 0x80379520.
class SurfSurfRecord : public SurfaceRecordOf<SurfacePair> {
public:
    virtual ~SurfSurfRecord();                                  // 0x801B499C
    virtual void AllocateCells(int count);                      // SurfSurf__AllocateCells
    virtual int ReadProperty(const char* name, int pair);       // SurfSurf__ReadProperty
    virtual void WriteProperties(int pair);                     // SurfSurf__WriteProperties
    virtual void FreeCells();                                   // 0x801B4D40
    virtual void GetCellOf(int row, int column, SurfacePair* out);      // SurfSurf__GetPairProperties
    virtual void SetCellOf(int row, int column, const SurfacePair* v);  // SurfSurf__SetPairProperties
    virtual int Save(const char* name);                         // 0x801B507C
    virtual int AddName(const char* name, int isRow);           // 0x801B5074
    virtual const char* GetTypeName();                          // 0x801B5F1C, "SurfSurf"
    virtual int GetVersion();                                   // 0x801B5F28
    virtual void OnFirstChange();                             // 0x801B4FA8
};
SIZE_CHECK(SurfSurfRecord, 0x30);

// Particles of an impact, as the editor side of the table holds them (field name original).
struct CollPart {
    S32 effectID;
};

// Vtables 0x8038B2D8 and, for the table side, 0x8038B258. tables\SurfSurf.tbd, record type "CollPart".
class CollPartRecord : public SurfaceRecord, public RecordTable<CollPart> {
public:
    GP(U16) effectIDs;                      // 0x2C, one for every pair, 0xFFFF for none

    virtual ~CollPartRecord();
    virtual void AllocateCells(int count);
    virtual int ReadProperty(const char* name, int pair);
    virtual void WriteProperties(int pair);
    virtual void FreeCells();
    virtual void GetCellOf(int row, int column, CollPart* out);
    virtual void SetCellOf(int row, int column, const CollPart* v);
    virtual int Save(const char* name);
    virtual int AddName(const char* name, int isRow);
    virtual const char* GetTypeName();                          // 0x80307DEC, "CollPart"
    virtual int GetVersion();                                   // 0x80307DF8
    virtual void OnFirstChange();
};
SIZE_CHECK(CollPartRecord, 0x30);

// How an avatar moves on a surface, tables\AvaSurf.tbd (field names original, record type "AvaSurf").
struct AvatarSurface {
    F32 staticCOF;
    F32 dynamicCOF;             // 0x04
    F32 maxTurnRate;            // 0x08
    F32 turnTimeConstant;       // 0x0C
    F32 turnDampingFactor;      // 0x10
    F32 maxSpeed;               // 0x14
    F32 speedTimeConstant;      // 0x18
    F32 escapeVelocity;         // 0x1C
    F32 initialJumpThrust;      // 0x20
    S32 footEffectID;           // 0x24
    S32 fallEffectID;           // 0x28
};
SIZE_CHECK(AvatarSurface, 0x2C);

// Vtables 0x8036ADD0 and, for the table side, 0x8036AD50.
class AvatarSurfaceRecord : public SurfaceRecordOf<AvatarSurface> {
public:
    virtual ~AvatarSurfaceRecord();                             // AvatarSurfaceRecord__dtor
    virtual void AllocateCells(int count);                      // 0x80149E30
    virtual int ReadProperty(const char* name, int pair);       // 0x80149F3C
    virtual void WriteProperties(int pair);                     // 0x8014A410
    virtual void FreeCells();                                   // 0x8014A6CC
    virtual void GetCellOf(int row, int column, AvatarSurface* out);        // 0x8014A714
    virtual void SetCellOf(int row, int column, const AvatarSurface* v);    // AvaSurf__SetPairProperties
    virtual int Save(const char* name);                         // AvaSurf__Save
    virtual int AddName(const char* name, int isRow);           // AvaSurf__AddName
    virtual const char* GetTypeName();                          // AvaSurf__GetTypeName, "AvaSurf"
    virtual int GetVersion();                                   // AvaSurf__GetVersion
    virtual void OnFirstChange();                             // 0x8014A710
};
SIZE_CHECK(AvatarSurfaceRecord, 0x30);

extern "C" {
extern GP(CSurfaceTable) gSurfaces;             // the types of the level
extern GP(SurfacePairMap) gSurfaceMaterials;    // the pairs of these types
extern SurfSurfRecord gSurfSurfRecord;             // its SurfSurf record
extern GP(AvatarSurfaceRecord) gAvatarSurfaces;    // how the avatar moves on each pair of avatar and level surface
extern CollPartRecord gCollPartRecord;             // its CollPart record
}

#endif
