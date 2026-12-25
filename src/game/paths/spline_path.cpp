// Path along the straight segments between its knots: places and directions by distance, and the nearest place to a point.
#define OWNS_8026BA3C
#include "game/functions.h"
#include "math/geom.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"

// Colours of the debug lines and points
enum DebugColor { kDebugRed = 0, kDebugGreen = 1, kDebugCyan = 3 };

extern "C" {
// Bounds of the knots of all paths created so far, and the square around them. Nothing else in the game reads these.
extern F32 lbl_804057B8;        // highest x
extern F32 lbl_804057BC;        // lowest x
extern F32 lbl_804057C0;        // highest z
extern F32 lbl_804057C4;        // lowest z
extern F32 lbl_804057C8;        // end of the longer side
extern F32 lbl_804057CC;        // start of the longer side
extern Vec3f lbl_803D5768;      // moves the middle of the shorter side to that of the longer one

int Path__IsClosed(Path* self);
void Path__SetMeasureHeight(Path* self, int measureHeight);
float Path__DistanceSquared(Path* self, const Vec3f* a, const Vec3f* b);
float Path__DistanceSquaredToSegment(Path* self, const Vec3f* p, const Vec3f* a, const Vec3f* b, F32* along);
float SplinePath__WrapDistance(SplinePath* self, float distance);
int SplinePath__FindSegment(SplinePath* self, float distance);
int SplinePath__FindNearestControlPoint(SplinePath* self, Vec3f p);
int SplinePath__FindNearestControlPointInRange(SplinePath* self, Vec3f p, int axis, float limit);
void SplinePath__BuildSegments(SplinePath* self);
}

static inline int Round(float f) { return (int)(f + 0.5f); }

SplinePath::SplinePath(const char* name, Vec3f* from, int count, int step, int forceOpen) : Path(name)
{
    if (!forceOpen) {
        const Vec3f& last = from[count - 1];
        int x0 = Round(from->x), y0 = Round(from->y), z0 = Round(from->z);
        int x1 = Round(last.x), y1 = Round(last.y), z1 = Round(last.z);
        if (x0 == x1 && y0 == y1 && z0 == z1) flags |= kPathClosed;
        else flags &= ~kPathClosed;
    } else {
        flags &= ~kPathClosed;
    }
    segmentCount = (count - 1) / step;
    if (Path__IsClosed(this)) pointCount = segmentCount;
    else pointCount = segmentCount + 1;
    points = new Vec3f[pointCount];
    flags |= kPathOwnsPoints;
    int i;
    for (i = 0; i < pointCount; i++) points[i] = from[i * step];
    segments = new PathSegment[segmentCount];
    flags |= kPathOwnsSegments;
    SplinePath__BuildSegments(this);
    heightAboveGround = 1e38f;
    unk_02C = 1e38f;
    cachedPoint.Set(0.0f, 0.0f, 0.0f);
    cachedDistanceSquared = 0.0f;
    cachedDistance = 0.0f;
    cachedPrevSegment = 0;
    cachedNextSegment = 0;
    cachedSegment = 0;
    cachedSegmentT = 0.0f;

    Vec3f min = points[0];
    Vec3f max = points[1];
    for (i = 1; i < pointCount; i++) {
        const Vec3f& p = points[i];
        Vec3f& lo = min;
        if (X(p) < X(min)) lo.x = p.x;
        else if (X(p) > X(max)) max.x = p.x;
        if (Y(p) < Y(min)) lo.y = p.y;
        else if (Y(p) > Y(max)) max.y = p.y;
        if (Z(p) < Z(min)) lo.z = p.z;
        else if (Z(p) > Z(max)) max.z = p.z;
    }
    if (X(min) < lbl_804057BC) lbl_804057BC = X(min);
    if (X(max) > lbl_804057B8) lbl_804057B8 = X(max);
    if (Z(min) < lbl_804057C4) lbl_804057C4 = Z(min);
    if (Z(max) > lbl_804057C0) lbl_804057C0 = Z(max);
    if (lbl_804057B8 - lbl_804057BC > lbl_804057C0 - lbl_804057C4) {
        lbl_803D5768.x = 0.0f;
        lbl_804057CC = lbl_804057BC;
        lbl_804057C8 = lbl_804057B8;
        lbl_803D5768.z = (lbl_804057B8 + lbl_804057BC) * 0.5f - (lbl_804057C0 + lbl_804057C4) * 0.5f;
    } else {
        lbl_803D5768.z = 0.0f;
        lbl_804057CC = lbl_804057C4;
        lbl_804057C8 = lbl_804057C0;
        lbl_803D5768.x = (lbl_804057C0 + lbl_804057C4) * 0.5f - (lbl_804057B8 + lbl_804057BC) * 0.5f;
    }
}

SplinePath::~SplinePath()
{
    if (flags & kPathOwnsPoints) {
        if (points) delete[] points;
    }
    if (flags & kPathOwnsSegments) {
        if (segments) delete[] segments;
    }
}

// Distance along the path of the knot at which a segment starts.
extern "C" float SplinePath__GetSegmentStart(SplinePath* self, int segment) { return self->segments[segment].start; }

Vec3f SplinePath::EvaluateAtDistance(float distance)
{
    Profiler__Start(lbl_804057B0);
    if (cachedDistance != distance) {
        int i = SplinePath__FindSegment(this, distance);
        cachedDistance = distance;
        cachedSegment = i;
        Vec3f point;
        point = *segments[i].from + segments[i].dir * (distance - segments[i].start);
        cachedPoint = point;
    }
    Profiler__Stop(lbl_804057B0);
    return cachedPoint;
}

Vec3f SplinePath::GetTangentAtDistance(float distance)
{
    Profiler__Start(lbl_804057B0);
    distance = SplinePath__WrapDistance(this, distance);
    if (cachedDistance != distance) {
        int i = SplinePath__FindSegment(this, distance);
        cachedDistance = distance;
        cachedSegment = i;
    }
    Profiler__Stop(lbl_804057B0);
    return segments[cachedSegment].dir;
}

// The last test should be for z: a point that is only too far along +z passes.
#define IN_BOONIES(p) \
    ((p).x < -1000000.0f || (p).x > 1000000.0f || (p).y < -1000000.0f || (p).y > 1000000.0f || (p).z < -1000000.0f || (p).y > 1000000.0f)

float SplinePath::GetNearestDistance(Vec3f p)
{
    if (IN_BOONIES(p)) {
        DebugPrintf("WARNING: Bike in boonies (%5g, %5g, %5g), warping to (%5g, %5g, %5g)\n", p.x, p.y, p.z, points->x, points->y, points->z);
        p = *points;
    }
    Profiler__Start(lbl_804057B0);
    Vec3f& last = cachedPoint;
    if (last.x != p.x || last.y != p.y || last.z != p.z) {
        int next = SplinePath__FindNearestControlPoint(this, p);
        int knot = next;
        int prev;
        if (Path__IsClosed(this)) {
            if (next == 0) prev = segmentCount - 1;
            else prev = next - 1;
        } else if (next == 0) {
            prev = 0;
        } else if (next == segmentCount) {
            next = next - 1;
            prev = knot - 1;
        } else {
            prev = next - 1;
        }
        F32 prevT, nextT;
        Vec3f* prevFrom = segments[prev].from;
        Vec3f* prevTo = segments[prev].to;
        Vec3f* nextFrom = segments[next].from;
        Vec3f* nextTo = segments[next].to;
        float prevDistance = Path__DistanceSquaredToSegment(this, &p, prevFrom, prevTo, &prevT);
        float nextDistance = Path__DistanceSquaredToSegment(this, &p, nextFrom, nextTo, &nextT);
        float distance, t;
        int nearest;
        if (prevDistance < nextDistance) {
            distance = prevDistance;
            t = prevT;
            nearest = prev;
        } else {
            distance = nextDistance;
            t = nextT;
            nearest = next;
        }
        t = Min(1.0f, t);
        t = Max(0.0f, t);
        cachedPoint = p;
        cachedDistanceSquared = distance;
        distance = t * Segment(nearest).length + Segment(nearest).start;
        cachedSegmentT = t;
        cachedDistance = distance;
        cachedPrevSegment = prev;
        cachedNextSegment = next;
    }
    Profiler__Stop(lbl_804057B0);
    return cachedDistance;
}

// Unlike GetNearestDistance this does not limit the result to the ends of the segment.
float SplinePath::GetNearestDistanceInRange(Vec3f p, float limit, int axis)
{
    if (IN_BOONIES(p)) {
        DebugPrintf("WARNING: Bike in boonies (%5g, %5g, %5g), warping to (%5g, %5g, %5g)\n", p.x, p.y, p.z, points[0].x, points[0].y,
                    points[0].z);
        p = points[0];
    }
    Profiler__Start(lbl_804057B0);
    Vec3f& last = cachedPoint;
    if (last.x != p.x || last.y != p.y || last.z != p.z) {
        int next = SplinePath__FindNearestControlPointInRange(this, p, axis, limit);
        int knot = next;
        int prev;
        if (Path__IsClosed(this)) {
            if (next == 0) prev = segmentCount - 1;
            else prev = next - 1;
        } else {
            if (next == 0) prev = 0;
            else if (next == segmentCount) {
                next--;
                prev = knot - 1;
            } else prev = next - 1;
        }
        F32 prevT;
        F32 nextT;
        Vec3f* prevFrom = segments[prev].from;
        Vec3f* prevTo = segments[prev].to;
        Vec3f* nextFrom = segments[next].from;
        Vec3f* nextTo = segments[next].to;
        float prevDistance = Path__DistanceSquaredToSegment(this, &p, prevFrom, prevTo, &prevT);
        float nextDistance = Path__DistanceSquaredToSegment(this, &p, nextFrom, nextTo, &nextT);
        float distance, t;
        int nearest;
        if (prevDistance < nextDistance) {
            distance = prevDistance;
            t = prevT;
            nearest = prev;
        } else {
            distance = nextDistance;
            t = nextT;
            nearest = next;
        }
        cachedPoint = p;
        cachedDistanceSquared = distance;
        PathSegment* segment = segments + nearest;
        distance = t * segment->length + segment->start;
        cachedDistance = distance;
        cachedSegmentT = t;
        cachedPrevSegment = prev;
        cachedNextSegment = next;
    }
    Profiler__Stop(lbl_804057B0);
    return cachedDistance;
}

static inline int Equal(const Vec3f& a, const Vec3f& b)
{
    int equal = 0;
    if (a.x == b.x && a.y == b.y) equal = a.z == b.z;
    return equal;
}

float SplinePath::GetDistanceAtPoint(Vec3f p)
{
    if (!Equal(cachedPoint, p)) GetNearestDistance(p);
    return cachedDistanceSquared;
}

void SplinePath::GetSegmentBounds(S32* first, S32* next, float distance)
{
    int i = SplinePath__FindSegment(this, distance);
    *first = i;
    if (i < pointCount - 1) *next = i + 1;
    else *next = i;
}

// Downward ray of SplinePath__GetHeightAboveGround: CQueryXZ, RayShape and CCollisionMgr::Find with the vtable pointers as plain members. The classes of
// game/query.h give other code in that loop.
extern "C" {
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
}
static inline void SetVec(Vec3f& v, float x, float y, float z) { v.Set(x, y, z); }
struct GroundRay : CollisionShape {
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    CollisionPair* hit;
    S32 active;

    static U32 Mix(U32 f, U32 bits, U32 mask) { return (f & ~mask) | (bits & mask); }
    GroundRay()
    {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        active = 0;
        t0 = 0.0f;
        t1 = 1.0f;
        U32 f = 0;
        f = Mix(f, kRayHitBoth, kRaySideMask);
        f = Mix(f, kRaySegment, kRayRangeMask);
        f = Mix(f, kRayAll, kRayModeMask);
        flags = f;
    }
    void Init(U32 mode, float a, float b)
    {
        t0 = a;
        t1 = b;
        flags = (flags & ~kRaySideMask) | (kRayHitBoth & kRaySideMask);
        flags = (flags & ~kRayRangeMask) | (kRaySegment & kRayRangeMask);
        flags = (flags & ~kRayModeMask) | (mode & kRayModeMask);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct GroundQueryEntity {
    TypeId type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    CActor* ignoreActor;
    GroundRay* shape;
    char* vtable;

    GroundQueryEntity(const TypeId& id)
    {
        vtable = CStageEntity__vtable;
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
};
struct GroundQueryShape {
    char* vtable;
    GroundRay* shape;
    GroundQueryShape() { vtable = lbl_80344E68; shape = 0; }
    void SetShape(GroundRay* s) { shape = s; }
};
struct GroundQueryMark {
    PooledObject* node;
    PoolMark* prev;
    PoolMark* next;
    S32 top, last;
    GroundQueryMark() { node = 0; prev = 0; next = 0; top = 0; last = -1; }
};
struct GroundQueryHead : GroundQueryEntity {
    GroundQueryHead(const TypeId& id) : GroundQueryEntity(id) { vtable = CQuery__vtable; }
};
struct GroundQueryBase : GroundQueryHead {
    S32 ownShape;
    GroundQueryShape single;
    IgnoreList* ignored;
    S32 ownsIgnored;
    GroundQueryMark mark;

    GroundQueryBase(const TypeId& id) : GroundQueryHead(id)
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    void ApplyIgnored()
    {
        if (!ignored) {
            selectShape = 0;
            ignoreActor = 0;
        } else {
            int n = ignored->count;
            if (n > 1) {
                selectShape = 1;
            } else {
                selectShape = 0;
                if (n == 1) ignoreActor = ignored->data[0];
                else ignoreActor = 0;
            }
        }
    }
};
struct GroundQueryTyped : GroundQueryBase {
    GroundQueryTyped(const TypeId& id) : GroundQueryBase(id) { vtable = lbl_80384B20; }
};
struct GroundQuery : GroundQueryTyped {
    GroundRay ray;
    Vec3f end;          // point at ray.t

    void SetTop(float y)
    {
        ray.Start().y = y;
        SetVec(Self(ray.Dir()), 0.0f, -1.0f, 0.0f);
    }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    GroundQuery(const TypeId& id = kClass_68000000[0]) : GroundQueryTyped(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
        ray.Init(kRayNearest, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
};
SIZE_CHECK(GroundQuery, 0x9C);
struct GroundHits {
    MarkPool* pool;
    S32 prev, self, end;
    char* vtable;
    Contact* items;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    GroundHits(MarkPool* p) { pool = p; vtable = lbl_80344E50; items = 0; }
    GroundHits() { pool = 0; vtable = lbl_80344E50; items = 0; }
};
SIZE_CHECK(GroundHits, 0x18);
static inline GroundHits* NewHits(MarkPool* p)
{
    if (p) return new (p) GroundHits(p);
    return new GroundHits;
}
typedef void (*DestroyFunc)(void* object, int flags);
// PoolDelete, by the vtable: slot 0 is the destructor, with the flag 2 for a pool object and 3 for one on the heap.
static inline void DestroyHits(GroundHits* hits, int flags)
{
    OFF(DestroyFunc, hits->vtable, 0xC)((char*)hits + OFF(S16, hits->vtable, 8), flags);
}
static inline void DeleteHits(GroundHits* hits)
{
    if (hits->pool) {
        DestroyHits(hits, 2);
        hits->pool->Free((PooledObject*)hits);
    } else {
        DestroyHits(hits, 3);
    }
}
static inline GroundHits* FindGround(CCollisionMgr* world, GroundQuery* query)
{
    MarkPool* p = &world->pool;
    GroundHits* hits = NewHits(p);
    if (!hits) return 0;
    world->Cast((PooledListChunk*)hits, p, (CStageEntity*)query);
    if (!hits->items) {
        DeleteHits(hits);
        hits = 0;
    }
    return hits;
}

extern "C" {
// Mean height of the knots above the ground, measured once. The ray starts 1 above the knot, or at the default height of CQueryXZ if
// that hits nothing. A knot below the ground counts as 0, one without ground is left out.
float SplinePath__GetHeightAboveGround(SplinePath* self)
{
    if (self->heightAboveGround > 1e37f) {
        int misses = 0;
        float sum = 0.0f;
        for (int i = 0; i < self->pointCount; i++) {
            Vec3f* knot = &self->points[i];
            GroundQuery query;
            query.includeMask = kLayerC0000000;
            query.Above(*knot, 1.0f);
            gCollision->pool.Rewind();
            int hit = FindGround(gCollision, &query) != 0;
            if (!hit) {
                query.SetTop(lbl_80405900);
                hit = FindGround(gCollision, &query) != 0;
            }
            if (!hit) misses++;
            else if (query.end.y < knot->y) sum += knot->y - query.end.y;
            CQuery__dtor(&query, 2);
        }
        if (misses == self->pointCount) self->heightAboveGround = 0.0f;
        else self->heightAboveGround = sum / (float)(self->pointCount - misses);
    }
    return self->heightAboveGround;
}

// Brings a distance into the range of the path: around a closed path, else to the nearer end.
float SplinePath__WrapDistance(SplinePath* self, float distance)
{
    if (distance < -1000000.0f || distance > 1000000.0f) {
        DebugPrintf("WARNING: Bike in boonies (d = %g), warping back to (d = 0)\n", distance);
        distance = 0.0f;
    }
    if (self->segments[0].start != 0.0f) {      // a TrackPath
        float end = self->segments[self->segmentCount - 1].start + self->segments[self->segmentCount - 1].length;
        if (distance < self->segments[0].start) distance = self->segments[0].start;
        else if (distance > end) distance = end;
    } else if (Path__IsClosed(self)) {
        while (distance < 0.0f) distance += self->length;
        while (distance > self->length) distance -= self->length;
    } else {
        if (distance < 0.0f) distance = 0.0f;
        else if (distance > self->length) distance = self->length;
    }
    return distance;
}

// The segment at a distance: a guess from the mean length of the segments, then a search from there.
int SplinePath__FindSegment(SplinePath* self, float distance)
{
    distance = SplinePath__WrapDistance(self, distance);
    int i = (int)((distance - self->segments[0].start) * (float)(self->segmentCount - 1) / self->length);
    if (distance < self->segments[i].start) {
        while (i > 0 && distance < self->segments[i].start) i--;
    } else {
        while (i < self->segmentCount - 1 && distance > self->segments[i + 1].start) i++;
    }
    return i;
}

int SplinePath__FindNearestControlPoint(SplinePath* self, Vec3f p)
{
    int nearest = 0;
    float best = 1e38f;
    for (int i = 0; i < self->pointCount; i++) {
        float distance = Path__DistanceSquared(self, &self->points[i], &p);
        if (distance < best) {
            best = distance;
            nearest = i;
        }
    }
    return nearest;
}

// The nearest knot among those closer than limit on an axis (0 x, 1 y, 2 z), or among all if there is none.
// Leaves measureHeight switched on.
int SplinePath__FindNearestControlPointInRange(SplinePath* self, Vec3f p, int axis, float limit)
{
    int nearest = 0;
    float best = 1e38f;
    for (int i = 0; i < self->pointCount; i++) {
        float axisDistance;
        switch (axis) {
        case 0:
            axisDistance = Abs(self->points[i].x - p.x);
            break;
        case 1:
            axisDistance = Abs(self->points[i].y - p.y);
            break;
        case 2:
            axisDistance = Abs(self->points[i].z - p.z);
            break;
        }
        Path__SetMeasureHeight(self, 1);
        float distance = sqrtf(Path__DistanceSquared(self, &self->points[i], &p));
        if (distance < best && axisDistance < limit) {
            best = distance;
            nearest = i;
        }
    }
    if (best > 1e37f) nearest = SplinePath__FindNearestControlPoint(self, p);
    return nearest;
}

// Sets up the segments between the knots and the length of the path.
void SplinePath__BuildSegments(SplinePath* self)
{
    int i;
    if (Path__IsClosed(self)) {
        for (i = 0; i < self->segmentCount - 1; i++) {
            self->segments[i].from = &self->points[i];
            self->segments[i].to = &self->points[i + 1];
        }
        self->segments[self->segmentCount - 1].from = &self->points[self->pointCount - 1];
        self->segments[self->segmentCount - 1].to = &self->points[0];
    } else {
        for (i = 0; i < self->segmentCount; i++) {
            self->segments[i].from = &self->points[i];
            self->segments[i].to = &self->points[i + 1];
        }
    }
    self->length = 0.0f;
    for (i = 0; i < self->segmentCount; i++) {
        Vec3f dir = *self->segments[i].to - *self->segments[i].from;
        self->segments[i].length = dir.Length();
        self->length += self->segments[i].length;
        float length = self->segments[i].length;
        if (length != 0.0f) {
            length = 1.0f / length;
            dir *= length;
        }
        self->segments[i].dir = dir;
    }
    float start = 0.0f;
    for (i = 0; i < self->segmentCount; i++) {
        self->segments[i].start = start;
        start += self->segments[i].length;
    }
}
}

// Draws the segments in cyan, with a green point at the start and a red one at the end.
void SplinePath::DebugDraw()
{
    for (int i = 0; i < pointCount; i++) {
        Vec3f from = points[i];
        Vec3f to;
        if (i == pointCount - 1) {
            if (Path__IsClosed(this)) to = points[0];
            else to = from;
        } else {
            to = points[i + 1];
        }
        DebugDraw__Line_801BDA74(&from, &to, kDebugCyan);
        DebugDraw__Point_801BDB48(&from, kDebugCyan, 0.025f);
        if (i == 0) DebugDraw__Point_801BDB48(&from, kDebugGreen, 0.025f);
        if (i == pointCount - 1) DebugDraw__Point_801BDB48(&to, kDebugRed, 0.025f);
    }
}
