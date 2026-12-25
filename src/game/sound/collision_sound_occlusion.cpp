// The occlusion of sounds: a ray from the sound to the ear that collects every surface of the level between them. Also the
// global objects of this part of the game: the occlusion, a list that nothing uses, and the clock gTime.
#include "game/functions.h"
#include "game/collision.h"
#include "game/inline/octree.h"
#include "game/engine.h"
#include "game/query.h"
#include "game/sound.h"
#include "game/terrain_walk.h"

// ---- The clock ----

// The members of the clock and of the pair stand before the functions that they call, so these are not inlined into them.
inline Clock::Clock()
{
    maxDelta = 100;
    smoothNew = 0.95f;
    smoothOld = 1.0f - smoothNew;
    Reset();
}

// Starts at 0, with a first frame of 17 ms.
inline void Clock::Reset()
{
    unsigned step = 17;
    frame = 0;
    last = 0;
    stepMs = step;
    prevMs = 0;
    ms = 0;
    dt = (float)stepMs * 0.001f;
    prevTime = 0.0f;
    time = 0.0f;
    smoothDt = dt;
    prevSmoothTime = 0.0f;
    smoothTime = 0.0f;
    mode = kNormal;
}

// ---- The test of a ray against the level ----

inline LineToTerrain::LineToTerrain() {}

inline CollisionPair::~CollisionPair() {}

// If the pair is the kept hit of its ray, the ray gets back the hit and the limit from before.
inline RayMeshPair::~RayMeshPair()
{
    if (best.triangle) RayObbPair::Unlink(ray, this, prevHit, prevLimit);
    if (hits) PoolDelete(hits);
    walk.parts.walk.found.Release();
}

// ---- The global objects ----

// Node of a list that is never filled.
struct UnusedNode {
    char unk_00[0x3C];
    GP(UnusedNode) next;
    GP(UnusedNode) prev;
};

static List<UnusedNode> gUnusedList;
CollisionSoundOcclusion gSoundOcclusion;
Clock gTime;

// ---- CollisionSoundOcclusion ----

CollisionSoundOcclusion::CollisionSoundOcclusion() { pair = 0; }

CollisionSoundOcclusion::~CollisionSoundOcclusion() {}

static inline RayMeshPair* NewPair(MarkPool* pool, RayShape* ray, MeshShape* mesh)
{
    if (pool) return new (pool) RayMeshPair(pool, ray, mesh);
    return new RayMeshPair(pool, ray, mesh);
}

// Finds the faces between the two points that are turned to `from`. Next returns them one by one. 0 if there are none.
int CollisionSoundOcclusion::Begin(const Vec3f* from, const Vec3f* to)
{
    RayShape ray;
    ray.SetSegment(*from, *to);
    ray.SetSides(kRayHitFront);
    ray.SetMode(kRayAll);
    CCollisionMgr* world = gCollision;
    world->pool.Rewind();
    pair = NewPair(&world->pool, &ray, (MeshShape*)world->terrain.shape);
    if (!pair) return 0;
    cursor = 0;
    return pair->Test();
}

// The place and the type of the next surface; 0 at the end.
int CollisionSoundOcclusion::Next(Vec3f* pos, unsigned char* surface)
{
    RayMeshPair* pair = this->pair;
    if (!pair) return 0;
    int i = cursor++;
    PooledArray<TriangleHit>* hits = pair->hits;
    TriangleHit* hit;
    if (!hits || i < 0 || i >= hits->count) hit = 0;
    else hit = &hits->data[i];
    if (!hit) return 0;
    *pos = hit->pos;
    *surface = hit->triangle->surface;
    return 1;
}

void CollisionSoundOcclusion::End() { pair = 0; }
