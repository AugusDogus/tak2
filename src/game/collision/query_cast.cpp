// Casts of a query into the collision world, the segment tests of the terrain octree, and the lists of ignored actors.
#include "game/functions.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/query.h"

enum { kProfileCollision = 4 };

// The argument list of CCollisionMgr__MakeIgnoreList and CQuery__MakeIgnoreList. The game was built with an older va_arg than that of
// newlib/stdarg.h (src/libc/vfiprintf_va.h has it): the counters are signed.
typedef struct __va_list_tag {
    S8 gpr;                         // number of general registers that are used up, 8 at most
    S8 fpr;
    GP(char) overflow_arg_area;     // arguments on the stack
    GP(char) reg_save_area;         // r3 to r10
} va_list[1];
#define va_start(args, last) (__builtin_next_arg(last), *(args) = *(__va_list_tag*)__builtin_saveregs())
// Only for types of one word.
#define va_arg(args, T) __extension__ (*({ \
    register T* p; \
    if ((args)->gpr + 1u <= 8) { \
        p = (T*)&((S32*)(args)->reg_save_area)[(int)(args)->gpr]; \
        (args)->gpr += 1u; \
    } else if ((args)->gpr < 8) { \
        (args)->gpr = 8; \
        p = (T*)(args)->overflow_arg_area; \
        (args)->overflow_arg_area += sizeof(T); \
    } else { \
        p = (T*)(args)->overflow_arg_area; \
        (args)->overflow_arg_area += sizeof(T); \
    } \
    p; }))

static inline bool IsQuery(const CStageEntity* entity) { return ((entity->type.value & kClass_Query->mask) ^ kClass_Query->value) == 0; }

// The layout of StageVolume in types without constructors, which CCollisionMgr__Cast needs.
struct QueryVolume {
    struct Rect { F32 minX, minZ, maxX, maxZ; };
    struct Point { F32 x, y, z; };
    S32 kind;
    Rect rect;                  // 0x04
    Point start, delta;         // 0x14, segment
    Point lo, hi;               // 0x2C, box

    // Makes the rectangle of a segment or a box: its extent on the ground plane.
    void SetRect()
    {
        switch (kind) {
        case StageVolume::kSegment: {
            Rect& r = rect;
            const Point& p = start;
            const Point& d = delta;
            if (d.x >= 0.0f) { r.minX = p.x; r.maxX = p.x + d.x; }
            else { r.minX = p.x + d.x; r.maxX = p.x; }
            if (d.z >= 0.0f) { r.minZ = p.z; r.maxZ = p.z + d.z; }
            else { r.minZ = p.z + d.z; r.maxZ = p.z; }
            break;
        }
        case StageVolume::kBox:
            Rect__SetFromAabbXZ((RectXZ*)(void*)&rect, (const Aabb*)(void*)&lo);
            break;
        }
    }
    QueryVolume* Flat() { SetRect(); return this; }
};
SIZE_CHECK(QueryVolume, sizeof(StageVolume));

typedef Array<GP(CStageEntity)> EntityArray;
static inline int Count(const EntityArray& a) { return a.count; }
static inline GP(CStageEntity)& At(const EntityArray& a, int i) { return a.data[i]; }
static inline void FindInRect(GP(SpatialTree)& root, GP(GP(CStageEntity))& found, RectXZ* rect, S32& count)
{
    SpatialTree* tree = root;
    tree->results.Clear();
    tree->Collect(&tree->results, rect);
    count = Count(tree->results);
    found = count ? &At(tree->results, 0) : 0;
}
// The actors whose rectangle overlaps that of the volume; the result is their number.
static inline int FindEntities(GP(SpatialTree)& root, GP(GP(CStageEntity))& found, QueryVolume& volume)
{
    S32 count;
    FindInRect(root, found, (RectXZ*)(void*)&volume.Flat()->rect, count);
    return count;
}

static inline bool HitsAnyLayer(const Flags& mask) { return (mask.v & kLayer1FBFFFFF.v) != 0; }

// Whether p is in the cube.
static inline int Contains(const OctreeCube* cube, const Vec3f* p)
{
    Vec3f a;
    Vec3f d;
    d.x = p->x - cube->center.x;
    d.y = p->y - cube->center.y;
    d.z = p->z - cube->center.z;
    a.x = Abs(d.x);
    a.y = Abs(d.y);
    a.z = Abs(d.z);
    int in = 0;
    if (!(a.x > cube->half) && !(a.y > cube->half)) in = a.z <= cube->half;
    return in;
}

static inline IgnoreList* NewIgnoreList(MarkPool* pool)
{
    if (pool) return new (pool) IgnoreList(pool);
    return new IgnoreList(5);
}

extern "C" {
// Tests the query against the actors near it, then against the static boxes and the terrain. Adds the contacts to the list.
void CCollisionMgr__Cast(CCollisionMgr* self, PooledListChunk* out, MarkPool* pool, CStageEntity* query)
{
    Profiler__Start(kProfileCollision);
    bool isQuery = false;
    if (IsQuery(query)) isQuery = true;
    if (isQuery) ((CQuery*)query)->Begin();
    int hitsActors = 0;
    if (HitsAnyLayer(query->includeMask) || HitsAnyLayer(query->includeLacking)) hitsActors = 1;
    QueryVolume volume;
    if (hitsActors && query->GetStageVolume((StageVolume*)&volume)) {
        GP(GP(CStageEntity)) found;
        int count = FindEntities(self->entities.tree, found, volume);
        for (int i = 0; i < count; i++) {
            Contact* contact = CStageEntity__TestContact(query, found[i], pool);
            if (contact) out->Add(contact, 1);
        }
    }
    Contact* contact = CStageEntity__TestContact(query, &self->statics, pool);
    if (contact) out->Add(contact, 1);
    contact = CStageEntity__TestContact(query, &self->terrain, pool);
    if (contact) out->Add(contact, 1);
    if (isQuery) ((CQuery*)query)->End();
    Profiler__Stop(kProfileCollision);
}

// The same with the actors of a list, from the node `first` on, in place of the actors near the query.
void CCollisionMgr__CastList(CCollisionMgr* self, PooledListChunk* out, MarkPool* pool, CStageEntity* query, ActorList* list, ActorListNode* first)
{
    Profiler__Start(kProfileCollision);
    bool isQuery = IsQuery(query);
    if (isQuery) ((CQuery*)query)->Begin();
    for (ActorListNode* node = first; node; node = list->Next(node)) {
        Contact* contact = CStageEntity__TestContact(query, node->actor, pool);
        if (contact) out->Add(contact, 1);
    }
    Contact* contact = CStageEntity__TestContact(query, &self->statics, pool);
    if (contact) out->Add(contact, 1);
    contact = CStageEntity__TestContact(query, &self->terrain, pool);
    if (contact) out->Add(contact, 1);
    if (isQuery) ((CQuery*)query)->End();
    Profiler__Stop(kProfileCollision);
}

// Not in retail, see collision_mgr.cpp: the place on the segment that is nearest to p, 0 to 1.
float Segment__Dropped1(const Segment* segment, const Vec3f* p)
{
    Vec3f d = segment->b - segment->a;
    float len = LenSq(d.Ref());
    if (len < 1e-7f) return 0.0f;
    float t = Dot((*p - segment->a).Ref(), d) / len;
    if (t < 0.0f) return 0.0f;
    if (t > 1.0f) return 1.0f;
    return t;
}
// Not in retail, see collision_mgr.cpp: the ray parameter of the plane through p with the normal n, 1 if the segment does not reach it.
float Segment__Dropped2(const Segment* segment, const Vec3f* n, const Vec3f* p)
{
    float t = 1.0f;
    float den = Dot(*n, (segment->b - segment->a).Ref());
    if (Abs(den) < 1e-7f) return t;
    float at = Dot(*n, (*p - segment->a).Ref()) / den;
    if (at >= 0.0f && at <= t) t = at;
    return t;
}

// Cuts the segment off at the faces of the cube, 0.01 inside of them; 0 if it misses the cube.
int OctreeCube__ClipSegment(const OctreeCube* cube, Vec3f* from, Vec3f* to)
{
    int fromInside = Contains(cube, from);
    int toInside = Contains(cube, to);
    Vec3f p;
    if (fromInside && toInside) return 1;
    if (!fromInside) {
        if (!OctreeCube__FindSegmentEntry(-0.01f, cube, from, to, &p)) return 0;
        *from = p;
    }
    if (!toInside) {
        if (!OctreeCube__FindSegmentExit(-0.01f, cube, from, to, &p)) return 0;
        *to = p;
    }
    return 1;
}

// The point where the segment enters the cube, which is grown by margin; 0 if it misses the cube.
int OctreeCube__FindSegmentEntry(float margin, const OctreeCube* cube, const Vec3f* from, const Vec3f* to, Vec3f* out)
{
    Vec3f d = *to - *from;
    float half = cube->half + margin;
    float faceX, faceY, faceZ;
    if (d.x > 0.0f) faceX = cube->center.x - half;
    else faceX = cube->center.x + half;
    if (Y(d) > 0.0f) faceY = cube->center.y - half;
    else faceY = cube->center.y + half;
    if (Z(d) > 0.0f) faceZ = cube->center.z - half;
    else faceZ = cube->center.z + half;
    float tx, ty, tz;
    if (Abs(d.x) < 1e-7f) tx = -kFloatMax;
    else tx = (faceX - from->x) / d.x;
    if (Abs(Y(d)) < 1e-7f) ty = -kFloatMax;
    else ty = (faceY - from->y) / Y(d);
    if (Abs(Z(d)) < 1e-7f) tz = -kFloatMax;
    else tz = (faceZ - from->z) / Z(d);
    // The last of the three planes that the segment reaches
    if (tx > ty) {
        if (tx > tz) {
            if (tx > 1.0f) return 0;
            *out = *from + d * tx;
            int hit = 0;
            if (!(Abs(out->y - cube->center.y) > cube->half)) hit = Abs(out->z - cube->center.z) <= cube->half;
            return hit;
        }
    } else if (ty > tz) {
        if (ty > 1.0f) return 0;
        *out = *from + d * ty;
        int hit = 0;
        if (!(Abs(out->x - cube->center.x) > cube->half)) hit = Abs(out->z - cube->center.z) <= cube->half;
        return hit;
    }
    if (tz > 1.0f) return 0;
    *out = *from + d * tz;
    int hit = 0;
    if (!(Abs(out->x - cube->center.x) > cube->half)) hit = Abs(out->y - cube->center.y) <= cube->half;
    return hit;
}

// The point where the segment leaves the cube, which is grown by margin; 0 if it misses the cube.
int OctreeCube__FindSegmentExit(float margin, const OctreeCube* cube, const Vec3f* from, const Vec3f* to, Vec3f* out)
{
    Vec3f d = *to - *from;
    float half = cube->half + margin;
    float faceX, faceY, faceZ;
    if (d.x > 0.0f) faceX = cube->center.x + half;
    else faceX = cube->center.x - half;
    if (Y(d) > 0.0f) faceY = cube->center.y + half;
    else faceY = cube->center.y - half;
    if (Z(d) > 0.0f) faceZ = cube->center.z + half;
    else faceZ = cube->center.z - half;
    float tx, ty, tz;
    if (Abs(d.x) < 1e-7f) tx = kFloatMax;
    else tx = (faceX - from->x) / d.x;
    if (Abs(Y(d)) < 1e-7f) ty = kFloatMax;
    else ty = (faceY - from->y) / Y(d);
    if (Abs(Z(d)) < 1e-7f) tz = kFloatMax;
    else tz = (faceZ - from->z) / Z(d);
    // The first of the three planes that the segment reaches
    if (tx < ty) {
        if (tx < tz) {
            if (tx < 0.0f) return 0;
            *out = *from + d * tx;
            int hit = 0;
            if (!(Abs(out->y - cube->center.y) > cube->half)) hit = Abs(out->z - cube->center.z) <= cube->half;
            return hit;
        }
    } else if (ty < tz) {
        if (ty < 0.0f) return 0;
        *out = *from + d * ty;
        int hit = 0;
        if (!(Abs(out->x - cube->center.x) > cube->half)) hit = Abs(out->z - cube->center.z) <= cube->half;
        return hit;
    }
    if (tz < 0.0f) return 0;
    *out = *from + d * tz;
    int hit = 0;
    if (!(Abs(out->x - cube->center.x) > cube->half)) hit = Abs(out->y - cube->center.y) <= cube->half;
    return hit;
}

// Not in retail, see collision_mgr.cpp: the face through which a segment enters the cube, numbered as in OctreeCube__FindExitFace.
int OctreeCube__Dropped1(const OctreeCube* cube, const Vec3f* from, const Vec3f* to)
{
    Vec3f d = *to - *from;
    int upX = d.x > 0.0f;
    int upY = Y(d) > 0.0f;
    int upZ = Z(d) > 0.0f;
    float tx = -kFloatMax, ty = -kFloatMax, tz = -kFloatMax;
    if (!(Abs(d.x) < 1e-7f)) tx = ((upX ? cube->center.x - cube->half : cube->center.x + cube->half) - from->x) / d.x;
    if (!(Abs(Y(d)) < 1e-7f)) ty = ((upY ? cube->center.y - cube->half : cube->center.y + cube->half) - from->y) / Y(d);
    if (!(Abs(Z(d)) < 1e-7f)) tz = ((upZ ? cube->center.z - cube->half : cube->center.z + cube->half) - from->z) / Z(d);
    if (tx > ty) {
        if (tx > tz) return upX ? 3 : 0;
    } else if (ty > tz) {
        return upY ? 4 : 1;
    }
    return upZ ? 5 : 2;
}

// The face through which a segment that starts in the cube leaves it: 0 to 2 for +x, +y, +z, 3 to 5 for -x, -y, -z.
int OctreeCube__FindExitFace(const OctreeCube* cube, const Vec3f* from, const Vec3f* to)
{
    Vec3f d = *to - *from;
    int upX = d.x > 0.0f;
    int upY = Y(d) > 0.0f;
    int upZ = Z(d) > 0.0f;
    float faceX, faceY, faceZ;
    if (upX) faceX = cube->center.x + cube->half;
    else faceX = cube->center.x - cube->half;
    if (upY) faceY = cube->center.y + cube->half;
    else faceY = cube->center.y - cube->half;
    if (upZ) faceZ = cube->center.z + cube->half;
    else faceZ = cube->center.z - cube->half;
    if (Abs(d.x) < 1e-7f) d.x = 0.0f;
    if (Abs(Y(d)) < 1e-7f) SetY(d, 0.0f);
    if (Abs(Z(d)) < 1e-7f) SetZ(d, 0.0f);
    float tx, ty, tz;
    if (d.x != 0.0f) tx = (faceX - from->x) / d.x;
    else tx = kFloatMax;
    if (Y(d) != 0.0f) ty = (faceY - from->y) / Y(d);
    else ty = kFloatMax;
    if (Z(d) != 0.0f) tz = (faceZ - from->z) / Z(d);
    else tz = kFloatMax;
    if (tx < ty) {
        if (tx < tz) {
            if (!upX) return 3;
            return 0;
        }
    } else if (ty < tz) {
        return upY ? 1 : 4;
    }
    return upZ ? 2 : 5;
}

// The actors up to the first 0 as a list in the pool of the collision world; 0 if there are none.
IgnoreList* CCollisionMgr__MakeIgnoreList(CActor* first, ...)
{
    va_list args;
    IgnoreList* list = NewIgnoreList(gCollisionPool);
    if (!list) return 0;
    list->count = 0;
    va_start(args, first);
    for (CActor* actor = first; actor; actor = va_arg(args, CActor*)) {
        GP(CActor)* slot = list->Alloc(1);
        if (!slot) break;
        *slot = actor;
    }
    if (list->count <= 0) {
        if (list) PoolDelete(list);     // the second test is in the original
        return 0;
    }
    return list;
}

// The same in the given pool, or on the heap if pool is 0.
IgnoreList* CQuery__MakeIgnoreList(MarkPool* pool, ...)
{
    va_list args;
    IgnoreList* list = NewIgnoreList(pool);
    if (!list) return 0;
    list->count = 0;
    va_start(args, pool);
    CActor* actor;
    while ((actor = va_arg(args, CActor*)) != 0) {
        GP(CActor)* slot = list->Alloc(1);
        if (!slot) break;
        *slot = actor;
    }
    if (list->count <= 0) {
        if (list) PoolDelete(list);     // the second test is in the original
        return 0;
    }
    return list;
}
}
