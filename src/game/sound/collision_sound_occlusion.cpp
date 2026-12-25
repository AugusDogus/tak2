// The occlusion of sounds: a ray from the sound to the ear that collects every surface of the level between them. Also the
// construction of the global objects of this part of the game: the occlusion, a list that nothing uses, and the clock gTime.
#define OWNS_801C0580
#include "game/functions.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/sound.h"

inline void* operator new(unsigned, void* at) { return at; }

// Node of lbl_803D4A40, never created.
struct UnusedNode {
    char unk_00[0x3C];
    GP(UnusedNode) next;
    GP(UnusedNode) prev;
};

extern "C" {
extern char lbl_8037A2E0[];             // vtable of RayMeshPair
extern char lbl_8037A2F8[];             // vtable of CollisionSoundOcclusion
extern char lbl_80344EA0[];             // vtable of PooledObject
extern List<UnusedNode> lbl_803D4A40;

void Clock__Reset(Clock* clock);

// Constructor of CollisionSoundOcclusion.
CollisionSoundOcclusion* CollisionSoundOcclusion__ctor(CollisionSoundOcclusion* self)
{
    SoundOcclusion__Construct((char*)self);
    self->hits = 0;
    OFF(void*, self, 0x800) = lbl_8037A2F8;
    return self;
}
}

CollisionSoundOcclusion::~CollisionSoundOcclusion() {}

// RayShape, whose constructor sets the members in another order.
struct OcclusionRay : CollisionShape {
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(CollisionPair) hit;
    S32 active;

    OcclusionRay()
    {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        active = 0;
        t1 = 1.0f;
        U32 f = 0;
        f = RayShape::Mix(f, kRayHitBoth, kRaySideMask);
        f = RayShape::Mix(f, kRaySegment, kRayRangeMask);
        f = RayShape::Mix(f, kRayAll, kRayModeMask);
        flags = f;
    }
    void SetSegment(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    void SetSides(U32 k) { flags = (flags & ~kRaySideMask) | (k & kRaySideMask); }
    void SetMode(U32 k) { flags = (flags & ~kRayModeMask) | (k & kRayModeMask); }
};
SIZE_CHECK(OcclusionRay, sizeof(RayShape));

static inline RayMeshPair* NewPair(MarkPool* pool, RayShape* ray, MeshShape* mesh)
{
    if (pool) return new (pool) RayMeshPair(pool, ray, mesh);
    return new RayMeshPair(pool, ray, mesh);
}

// Finds the faces between the two points that are turned to `from`. Next returns them one by one. 0 if there are none.
int CollisionSoundOcclusion::Begin(const Vec3f* from, const Vec3f* to)
{
    OcclusionRay ray;
    ray.SetSegment(*from, *to);
    ray.SetSides(kRayHitFront);
    ray.SetMode(kRayAll);
    CCollisionMgr* world = gCollision;
    world->pool.Rewind();
    hits = NewPair(&world->pool, (RayShape*)&ray, (MeshShape*)(void*)world->terrain.shape);
    if (!hits) return 0;
    cursor = 0;
    return ((RayMeshPair*)(void*)hits)->Test();
}

// The place and the type of the next surface; 0 at the end.
int CollisionSoundOcclusion::Next(Vec3f* pos, unsigned char* surface)
{
    RayMeshPair* pair = (RayMeshPair*)(void*)hits;
    if (!pair) return 0;
    int i = cursor++;
    PooledArray<TriangleHit>* all = pair->hits;
    TriangleHit* hit;
    if (!all || i < 0 || i >= all->count) hit = 0;
    else hit = &all->data[i];
    if (!hit) return 0;
    *pos = hit->pos;
    *surface = hit->triangle->surface;
    return 1;
}

void CollisionSoundOcclusion::End() { hits = 0; }

// Sets how much the new and the old value count in Clock::smoothDt; the two weights add up to `sum`.
static inline void SetSmoothing(Clock& clock, float weight, float sum)
{
    clock.smoothNew = weight;
    clock.smoothOld = sum - weight;
}

// LineToTerrain with the constructors of its members, and with plain words where the cells have vectors. The loop over the cells is
// written with a goto because the compiler does not see a loop in the one that it makes for an array of objects.
struct EmptyCell {
    S32 count;
    S32 triangles;
    S32 children[8];
    S32 cube[4];

    void ClearChildren() { for (int i = 0; i < 8; i++) children[i] = 0; }
};
struct EmptyPath {
    EmptyCell cells[32];
    S32 top;

    EmptyPath()
    {
        int i = 31;
        do {
            S32 none = 0;
            EmptyCell* cell = cells;
        next:
            cell->count = none;
            cell->ClearChildren();
            cell++;
            i--;
            if (i != -1) goto next;
        } while (0);
        top = 0;
    }
};
struct EmptyLineToTerrain {
    char unk_00[0x70];
    EmptyPath path;
    TriangleCells found;
};
SIZE_CHECK(EmptyLineToTerrain, sizeof(LineToTerrain));

extern "C" {
void Sound__ConstructOrDestroyStatics(int construct, unsigned priority)
{
    if (priority == 0xFFFF) {
        if (construct) {
            new (&lbl_803D4A40) List<UnusedNode>;
            CollisionSoundOcclusion__ctor(&lbl_803D4A50);
            gTime.maxDelta = 100;
            SetSmoothing(gTime, 0.95f, 1.0f);
            Clock__Reset(&gTime);
            return;
        }
        lbl_803D4A50.CollisionSoundOcclusion::~CollisionSoundOcclusion();
        lbl_803D4A40.~List();
    }
}

// Starts the clock at 0, with a first frame of 17 ms.
void Clock__Reset(Clock* clock)
{
    unsigned step = 17;
    clock->frame = 0;
    clock->last = 0;
    clock->stepMs = step;
    clock->prevMs = 0;
    clock->ms = 0;
    clock->dt = (float)clock->stepMs * 0.001f;
    clock->prevTime = 0.0f;
    clock->time = 0.0f;
    clock->smoothDt = clock->dt;
    clock->prevSmoothTime = 0.0f;
    clock->smoothTime = 0.0f;
    clock->mode = Clock::kNormal;
}

// Constructor of LineToTerrain.
LineToTerrain* LineToTerrain__ctor(LineToTerrain* self)
{
    new (self) EmptyLineToTerrain;
    return self;
}

// Destructor of RayMeshPair. It is not written as ~RayMeshPair because an inline ~PooledObject, which it needs, would leave a second
// copy of that destructor in this file. If the pair is the kept hit of its ray, the ray gets back the hit and the limit from before.
void RayMeshPair__dtor(RayMeshPair* self, int flags)
{
    OFF(void*, self, 0x10) = lbl_8037A2E0;
    if (self->best.triangle) {
        RayShape* ray = self->ray;
        CollisionPair* prevHit = self->prevHit;
        float prevLimit = self->prevLimit;
        if (ray->active && self == ray->hit) {
            ray->hit = prevHit;
            ray->SetLimit(prevLimit);
        }
    }
    if (self->hits) PoolDelete(self->hits);
    TriangleCells& found = self->walk.walk.found;
    if (found.pool && found.lock) found.pool->Unlock(found.lock);
    found.lock = 0;
    OFF(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) delete (char*)self;
}

void Sound__ConstructStatics() { Sound__ConstructOrDestroyStatics(1, 0xFFFF); }
void Sound__DestroyStatics() { Sound__ConstructOrDestroyStatics(0, 0xFFFF); }
}
