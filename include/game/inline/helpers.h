#ifndef GAME_INLINE_HELPERS_H
#define GAME_INLINE_HELPERS_H
// Small helpers that several files of the unit "game" use.
#include "game/functions.h"
#include "game/engine.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"
#include "game/avatar.h"
#include "game/level.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/missile.h"
#include "game/pickups.h"
#include "game/script.h"
#ifndef UNIT_COPIES       // the unit game includes it in its place
#include "game/devices.h"
#endif
#include "game/model.h"
#include "game/query.h"
#include "game/weapons.h"
#include "game/events.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/camera.h"
#include "game/avatar_modes.h"
#include "game/simple.h"
#include "game/text.h"

// MemoryCardMenu with the argument of slot 111, which the implementation ignores.
struct CardErrorMenu : MenuItem {
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void ShowFormatError(int error);      // slot 111
};

static inline int Level() { return gWorld->setup->level; }
// Whether the manager is about to delete the actor.
static inline int IsDead(CActor* actor)
{
    int dead = 0;
    if (actor->dying && actor->holdCount <= 0) dead = 1;
    return dead;
}

static inline int IsDead(const CActor* actor)
{
    int dead = 0;
    if (actor->dying && actor->holdCount <= 0) dead = 1;
    return dead;
}

static inline const Vec3f& Velocity(const CActor* actor) { return actor->vel; }
static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }
// Data of event 0xD1: up to five enemies closer than range to position put themselves into found.
struct GatherTargets {
    Vec3f position;
    F32 range;
    GP(CActor) ignore;          // 0x10
    GP(CActor) found[5];        // 0x14
};

static inline Vec3f Center(const CSimple* actor) { return actor->obbCenter; }
static inline int FindActor(const RingRef<CActor>& actors, CActor* actor)
{
    if (!actors.r) return -1;
    unsigned n = actors.r->count;
    for (unsigned i = 0; i < n; i++)
        if (actors.r->At(i) == actor) return i;
    return -1;
}

static inline void FreeActors(RingRef<CActor>& actors)
{
    actors.Clear();
    actors.r->Free();
}

static inline float Heading(const Vec3f& from, const Vec3f& to) { return Atan2(to.x - from.x, to.z - from.z); }
static inline Vec3f& At(Vec3f* v, int i) { return v[i]; }
template <class T> static inline ObbShape* BoxOf(T* actor) { return (ObbShape*)actor->GetBox(); }
static inline void SwitchCamera(CCameraMgr* mgr, int type) { if (mgr->stack.SetCurrent(type)) mgr->BlendFromHere(); }
// Bounds of an instance on the ground plane.
struct InstanceRect : RectXZ {
    InstanceRect(const Instance* instance)
    {
        minX = instance->box.lo.x;
        minZ = instance->box.lo.z;
        maxX = instance->box.hi.x;
        maxZ = instance->box.hi.z;
    }
};

static inline void SubY(Vec3f& v, float d) { v.y -= d; }
enum { kNoSurface = 0xFF, kNoBone = 0xFF };
static inline RayShape& Self(RayShape& ray) { return ray; }
static inline float Deg(float rad) { return rad * kRadToDeg; }
static inline bool Same(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline TriangleHit* BestHit(RayMeshPair* p) { if (!p->best.triangle) return 0; return &p->best; }
static inline Vec3f Opposite(const Vec3f& v) { return -v; }
static inline int IAbs(int x) { return (int)__builtin_fabs(x); }
// Destroys a member without a virtual call.
static inline void Destroy(MenuItem& item) { item.MenuItem::~MenuItem(); }

static inline void Destroy(TextItem& item) { item.TextItem::~TextItem(); }
#endif
