// How a CMover finds its way: probes for walls, pits and water, fleeing between two paths, the way back to its path, and buoyancy.
#define OWNS_801F3434
#include "game/functions.h"
#include "math/geom.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/query.h"
#include "game/script.h"
#include "game/water.h"

extern "C" {
extern F32 lbl_80406F70;            // pi / 2
extern const F32 lbl_8037CCC8[8];   // 0, 10, 30, 60, 90, 120, 150, 180: degrees to both sides that CMover__AdjustHeadingToAvoidObstacles tries
extern char lbl_80344EA0[];         // vtable of PooledObject
extern char lbl_80344E50[];         // vtable of PooledListChunk
}

// Result of Water__CastSegment (water surfaces) and Water__CastSegmentPools (water pools).
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    GP(WaterMesh) mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

static inline U32 TypeOf(CStageEntity* e) { return e->type.value; }
static inline bool IsKind(CStageEntity* e, TypeId* id) { return (TypeOf(e) & id->mask) == id->value; }
static inline TriangleHit* BestHit(RayMeshPair* p)
{
    if (!p->best.triangle) return 0;
    return &p->best;
}

// RayHit::Fill with other inline levels, which the loops of the two heading functions need.
struct ProbeHit : RayHit {
    bool Read(RayShape& ray, PooledListChunk* list)
    {
        if (!list) { actor = 0; return false; }
        U32 mode = ray.flags & kRayModeMask;
        if (mode == kRayAny) {
            bool any = true;
            actor = 0;
            if (!ray.hit) any = false;
            return any;
        }
        if (mode == kRayAll) {
            actor = 0;
            return true;
        }
        if (!ray.hit) { actor = 0; return false; }
        contact = FindContact(list, ray);
        entity = contact->b;
        t = ray.t;
        pair = ray.hit;
        CollisionPair* p = pair;
        switch (p->kind) {
        case kPairRayMesh: {
            TriangleHit* h = BestHit((RayMeshPair*)p);
            actor = 0;
            pos = h->pos;
            normal = h->triangle->Normal();
            material = h->triangle->material;
            surface = h->triangle->surface;
            if (h->triangle->HasColor()) {
                hasColor = 1;
                color = h->triangle->Color();
                shade = h->triangle->Shade();
            } else {
                ZeroVec(Color());
                shade = 0.0f;
                hasColor = 0;
            }
            break;
        }
        case kPairRayObb:
            pos = ((RayObbPair*)p)->pos;
            normal = ((RayObbPair*)p)->normal;
            if (IsKind(entity, kClass_40000000)) {
                StaticBox* s = (StaticBox*)(ObbShape*)((RayObbPair*)p)->box;
                actor = 0;
                material = s->material;
                surface = s->surface;
            } else if (IsKind(entity, kClass_Protagonist)) {
                actor = (CActor*)(CStageEntity*)entity;
                material = -1;
                ActorInterface* a = (ActorInterface*)(CollisionInterface*)actor->collision;
                if (!a) surface = 0xff;
                else surface = a->ActorInterface_v11(pos, -Self(Normal()), -1);
            } else {
                actor = 0;
                material = -1;
                surface = 0xff;
            }
            break;
        case kPairRayAabb:
            pos = ((RayAabbPair*)p)->pos;
            normal = ((RayAabbPair*)p)->normal;
            actor = 0;
            material = -1;
            surface = 0xff;
            break;
        }
        return true;
    }
};

// PooledListChunk with its vtable pointer as a member: the pool is stored before the last vtable pointer, unlike in that class.
struct ProbeListBase {
    MarkPool* pool;
    S32 prev, self, end;
    void* vtable;
    ProbeListBase(MarkPool* p) { vtable = lbl_80344EA0; pool = p; }
};
struct ProbeList : ProbeListBase {
    GP(Contact) items;
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    ProbeList(MarkPool* p) : ProbeListBase(p) { vtable = lbl_80344E50; items = 0; }
    static ProbeList* New(MarkPool* p)
    {
        if (p) return new (p) ProbeList(p);
        return new ProbeList(p);
    }
};
SIZE_CHECK(ProbeList, 0x18);

// As CCollisionMgr::Find.
static inline PooledListChunk* Find(CCollisionMgr* mgr, CStageEntity* query)
{
    MarkPool* p = &mgr->pool;
    PooledListChunk* n = (PooledListChunk*)ProbeList::New(p);
    if (!n) return 0;
    mgr->Cast(n, p, query);
    if (!n->items) {
        PoolDelete(n);
        n = 0;
    }
    return n;
}

// Casts the query without releasing earlier results; false if nothing was hit.
static inline bool Cast(CQueryLine& q, ProbeHit& hit) { return hit.Read(q.GetRay(), Find(gCollision, &q)); }

static inline float Zero() { return 0.0f; }
static inline bool NearZero(float x) { return __builtin_fabsf(x) < 1e-7f; }

static inline ObbShape* BoxOf(ActorInterface& i) { return (ObbShape*)i.ActorInterface_v14(); }

// Turns a heading by growing steps to both sides until a probe of length `len` hits nothing and has ground without water at most
// `drop` below its end. Returns the heading unchanged if there is none.
extern "C" float CMover__AdjustHeadingToAvoidObstacles(CMover* self, float yaw, float len, float drop)
{
    Vec3f from, ahead;
    gCollision->pool.Rewind();
    ProbeHit hit;
    CQueryLine q;
    q.GetRay().SetMode(kRayNearest);
    q.Ignore(self);
    q.excludeMask = kLayer02000000;
    from.Set(X(self->Pos()), Y(self->Pos()) + Y(self->obbCenterLocal) - BoxOf(*self)->box.hi.y * 0.5f, self->Pos().z);
    ahead.Set(0.0f, 0.0f, len);
    for (int i = 0; i < 8; i++) {
        float turn = lbl_8037CCC8[i];
        int sides = NearZero(turn) || NearZero(turn - 180.0f) ? 1 : 2;
        while (sides--) {
            float angle = Rad(turn) + yaw;
            Mat33 rot;
            Vec3f d;
            Segment s;
            rot.SetRotY(angle);
            d = ahead * rot;
            s.Set(from, from + d);
            q.GetRay().SetSegment(s.a, s.b);
            bool blocked = Cast(q, hit);
            if (!blocked) {
                s.Set(from + d, from + d);
                s.b.y -= drop;
                q.GetRay().SetSegment(s.a, s.b);
                blocked = !Cast(q, hit);
                if (!blocked) {
                    WaterHit water;
                    if (Water__CastSegment(gWater, &s, &water, 0) || Water__CastSegmentPools(gSplashes, &s, &water.pos, 0) != -1) {
                        if (hit.pos.y < water.pos.y) blocked = true;
                    }
                    if (!blocked) return angle;
                }
            }
            turn = -turn;
        }
    }
    return yaw;
}

// Probes n directions around the mover, 36 if n is not in 1 to 36: a direction is free when a horizontal segment of length `len` hits
// nothing and has ground without water at most `drop` below its end. Returns the free angle that is nearest to the present heading
// and to the middle of its run of free directions, or the heading if no direction or every direction is free.
extern "C" float CMover__FindBestEscapeAngle(CMover* self, int n, float len, float drop)
{
    int runs = 0;
    if (n < 1 || n > 36) n = 36;
    Vec3f from;
    Vec3f ahead;
    S32 blocked[36];
    S32 start[36];
    S32 count[36];
    ProbeHit hit;
    CQueryLine q;
    q.GetRay().SetMode(kRayNearest);
    q.Ignore(self);
    q.excludeMask = kLayer02000000;
    const Vec3f& p = self->CActor::pos;
    from.Set(X(p), Y(p) + Y(self->obbCenterLocal) - BoxOf(*self)->box.hi.y * 0.5f, Z(p));
    float groundY = Zero();     // set here only for the order of the constants
    ahead.Set(0.0f, 0.0f, len);
    int i;
    for (i = 0; i < n; i++) {
        Mat33 rot;
        rot.SetRotY((float)i * (6.2831855f / (float)n));
        Vec3f d;
        Segment s;
        d = ahead * rot;
        s.Set(from, from + d);
        q.GetRay().SetSegment(s.a, s.b);
        gCollision->pool.Rewind();
        blocked[i] = Cast(q, hit);
        if (!blocked[i]) {
            s.Set(from + d, from + d);
            s.b.y -= drop;
            q.GetRay().SetSegment(s.a, s.b);
            blocked[i] = !Cast(q, hit);
            if (!blocked[i]) {
                WaterHit water;
                if (Water__CastSegment(gWater, &s, &water, 0) || Water__CastSegmentPools(gSplashes, &s, &water.pos, 0) != -1) {
                    groundY = hit.pos.y;
                    if (groundY < water.pos.y) blocked[i] = 1;
                }
            }
        }
    }
    int first = 0;
    while (first < n && !blocked[first]) first++;
    if (first >= n) return self->angles.y;
    // Runs of free directions, counted from a blocked one.
    int open = 0;
    for (i = 0; i < n + 1; i++) {
        if (blocked[(first + i) % n]) {
            if (open) {
                runs++;
                open = 0;
            }
        } else {
            if (!open) {
                start[runs] = first + i;
                count[runs] = 0;
                open = 1;
            }
            count[runs]++;
        }
    }
    if (!runs) return self->angles.y;
    float best = 100000.0f;
    float angle = 0.0f;
    for (i = 0; i < runs; i++) {
        float mid = (float)(start[i] + (count[i] - 1) / 2) * (6.2831855f / (float)n);
        for (int j = 0; j < count[i]; j++) {
            float a = (float)(start[i] + j) * (6.2831855f / (float)n);
            float turn = Abs(WrapPi(a - Y(self->angles)));
            float score = turn * 1.2f + Abs(WrapPi(a - mid));
            if (score < best) {
                angle = a;
                best = score;
            }
        }
    }
    return angle;
}

// Is there no ground up to 1 below its feet at the distance dist in the direction dir? Clears dir->y.
int CMover::Mover_v63(Vec3f* dir, F32 dist)
{
    dir->y = 0.0f;
    gCollision->pool.Rewind();
    CQueryLine q;
    q.GetRay().SetMode(kRayAny);
    q.excludeMask = kLayer02000000;
    q.GetRay().Start() = CActor::pos + *dir * dist;
    q.GetRay().Start().y += 1.0f;
    q.GetRay().Dir().Set(0.0f, -2.0f, 0.0f);
    return gCollision->Find(&q) == 0;
}

// Is there a wall within dist in the direction dir? Clears dir->y.
int CMover::Mover_v64(Vec3f* dir, F32 dist)
{
    dir->y = 0.0f;
    CQueryLine q;
    q.GetRay().SetMode(kRayAny);
    q.includeMask = kLayerC0000000;
    q.GetRay().Start() = CActor::pos;
    q.GetRay().Start().y += 0.1f;
    q.GetRay().Dir() = *dir;
    q.GetRay().t1 = dist;
    return CastQuery(&q) != 0;
}

// The squared distance of p from one side is larger than widthSq.
static inline int Outside(const Vec3f& p, const Vec3f& a, const Vec3f& b, float widthSq)
{
    return LenSq(p - a) > widthSq || LenSq(p - b) > widthSq;
}
static inline int Between(const Vec3f& p, const Vec3f& a, const Vec3f& b, float widthSq)
{
    return LenSq(p - a) < widthSq && LenSq(p - b) < widthSq;
}

// Runs away from `from` without leaving the corridor between its path and the mate of that path (boundPaths, set by
// PathFollower__SetupBoundingMatePaths). Several results are not used.
extern "C" void CMover__FleeActor_InsidePaths(CMover* self, CMover* from, float speed)
{
    Vec3f pos = self->CActor::pos;
    Vec3f sideDir, sidePt, otherDir, otherPt, next, a, b;
    float heading = self->angles.y;
    int inside = 1;
    float turnSpeed = 3.14f;
    if (!self->boundPaths[0]) {
        CMover__MoveForward(self, 0.0f);
        return;
    }
    Path* side;     // the nearer border
    Path* other;
    if (((Path*)self->boundPaths[0])->GetDistanceAtPoint(pos) < ((Path*)self->boundPaths[1])->GetDistanceAtPoint(pos)) {
        side = (Path*)self->boundPaths[0];
        other = (Path*)self->boundPaths[1];
    } else {
        side = (Path*)self->boundPaths[1];
        other = (Path*)self->boundPaths[0];
    }
    float t = side->GetNearestDistance(pos);
    side->GetDistanceAtPoint(pos);
    sidePt = side->EvaluateAtDistance(t);
    sideDir = side->GetTangentAtDistance(t);
    float yaw = Atan2(pos.x - sidePt.x, pos.Ref().z - sidePt.z);
    t = other->GetNearestDistance(sidePt);
    other->GetDistanceAtPoint(sidePt);
    otherPt = other->EvaluateAtDistance(t);
    otherDir = other->GetTangentAtDistance(t);
    float widthSq = LenSq(sidePt - otherPt);
    int outside;
    if (LenSq(pos - sidePt) > widthSq || LenSq(pos - otherPt) > widthSq) outside = 1;
    else outside = 0;
    yaw = Atan2(pos.x - from->CActor::pos.x, pos.Ref().z - from->CActor::pos.z);
    self->followingPath = 0;
    next = self->rot.Fwd();
    next.Normalize();
    next = pos + next * speed * gTime.dt;
    a = side->EvaluateAtDistance(side->GetNearestDistance(next));
    b = other->EvaluateAtDistance(other->GetNearestDistance(next));
    float nextWidthSq = LenSq(a - b);
    next.y = pos.Ref().y;
    a.y = pos.Ref().y;
    b.y = pos.Ref().y;
    if (!outside) {
        if (Outside(next, a, b, nextWidthSq)) {
            turnSpeed = lbl_80406F6C;
            inside = 0;
        }
    }
    if (widthSq < 5.0f || !inside || outside) {
        // Heads for a point between the borders, 2 ahead.
        Vec3f unused, target;   // the first one only takes its stack slot
        Vec3f fwd = self->rot.Fwd();
        Vec3f p;
        fwd.Normalize();
        p = pos + fwd * 2.0f;
        t = side->GetNearestDistance(p);
        sideDir = side->GetTangentAtDistance(t);
        sidePt = side->EvaluateAtDistance(t);
        otherPt = other->EvaluateAtDistance(other->GetNearestDistance(sidePt));
        if (!inside) target = sidePt - (sidePt - otherPt) * 0.1f;
        else target = sidePt - (sidePt - otherPt) * 0.5f;
        yaw = Atan2(target.x - pos.x, target.z - pos.Ref().z);
        if (widthSq < 5.0f && inside) {
            if (Abs(WrapPi(heading - yaw)) > lbl_80406F70) {
                p = pos + fwd * 1.5f;
                t = side->GetNearestDistance(p);
                sideDir = side->GetTangentAtDistance(t);
                sidePt = side->EvaluateAtDistance(t);
                otherPt = other->EvaluateAtDistance(other->GetNearestDistance(sidePt));
                target = sidePt - (sidePt - otherPt) * 0.5f;
                yaw = Atan2(target.x - pos.x, target.z - pos.Ref().z);
                WrapPi(heading - yaw);
            }
        }
    } else {
        // Near a border it runs at most along it, not towards it.
        Vec3f fwd = self->rot.Fwd();
        fwd.Normalize();
        fwd = pos + fwd * 0.25f;
        t = side->GetNearestDistance(fwd);
        sideDir = side->GetTangentAtDistance(t);
        sidePt = side->EvaluateAtDistance(t);
        if (side->GetDistanceAtPoint(sidePt) < 4.0f) {
            float away = Atan2(pos.x - sidePt.x, pos.Ref().z - sidePt.z);
            Vec3f d = pos - sidePt;
            d.Normalize();
            float diff = WrapPi(yaw - away);
            if (Abs(diff) > lbl_80406F70) {
                float over = Abs(diff) - lbl_80406F70;
                if (diff > 0.0f) yaw -= over;
                else yaw += over;
            }
        }
    }
    if (outside || !inside) {
        CSimple__RotateToYAngleRotVel(self, yaw, turnSpeed, 0.0f, 0.0f);
    } else {
        Mat33 m;
        m.SetIdentity();
        m.SetRotY(yaw);
        m = m * self->Rot();
        next = Unit(m.Fwd());
        next = pos + next * speed * gTime.dt * 2.0f;
        a = side->EvaluateAtDistance(side->GetNearestDistance(next));
        b = other->EvaluateAtDistance(other->GetNearestDistance(next));
        nextWidthSq = LenSq(a - b);
        if (Between(next, a, b, nextWidthSq)) CSimple__RotateToYAngleRotVel(self, yaw, turnSpeed, 0.0f, 0.0f);
    }
    if (!inside) CMover__MoveForward(self, 0.0f);
    else CMover__MoveForward(self, speed);
}

// Steers the mover back to its path, to a point ahead that is farther along the path the nearer the mover is. mode 1 always goes forward,
// mode 2 always backward, another one the way it faces. *back tells that it goes backward, *done that it is within 1 of the path.
extern "C" void CMover__ReturnToPath(CMover* self, float speed, int mode, S32* back, S32* done)
{
    Path* path = self->path;
    *back = 0;
    *done = 1;
    if (!path || self->followingPath) return;
    Vec3f target;
    Vec3f pos = self->CActor::pos;
    float t = path->GetNearestDistance(pos);
    Vec3f dir;
    float ahead = 3.0f - path->GetDistanceAtPoint(pos);
    if (ahead < 0.0f) ahead = 0.0f;
    dir = path->GetTangentAtDistance(t);
    float yaw = Yaw(dir);
    if (mode == 2 || (Abs(WrapPi(yaw - self->angles.y)) > lbl_80406F70 && mode != 1)) {
        target = path->EvaluateAtDistance(t - ahead);
        *back = 1;
    } else {
        target = path->EvaluateAtDistance(t + ahead);
        *back = 0;
    }
    if (path->GetDistanceAtPoint(pos) < 1.0f) {
        self->distance = t;
        *done = 1;
    } else {
        CSimple__RotateToYAngleRotVel(self, Atan2(target.x - pos.x, target.Ref().z - pos.z), 2.0f, 0.0f, 0.0f);
        CMover__MoveForward(self, speed);
        *done = 0;
    }
}

// Sets percentSubmerged from the water above or in the box of the model and returns the buoyancy, an acceleration upward. An actor
// that is fully under water counts as dry when there is something between it and the surface.
extern "C" float CMover__UpdateBuoyancy(CMover* self)
{
    WaterHit water;
    Vec3f top = self->CActor::pos;
    Vec3f bottom = top;
    bottom.y = self->ts->box.lo.y;
    top.y += 1000.0f;
    Segment s(bottom, top);
    if (Water__CastSegment(gWater, &s, &water, 0) || Water__CastSegmentPools(gSplashes, &s, &water.pos, 0) != -1) {
        if (Y(water.pos) < self->ts->box.hi.y)
            self->percentSubmerged = 1.0f - (self->ts->box.hi.y - Y(water.pos)) / (self->ts->box.hi.y - self->ts->box.lo.y);
        else
            self->percentSubmerged = 1.0f;
    } else
        self->percentSubmerged = 0.0f;
    if (self->percentSubmerged == 1.0f) {
        Vec3f up;
        ZeroVec(up);
        SetY(up, 1.0f);
        CQueryLine q;
        q.GetRay().SetMode(kRayNearest);
        q.includeMask = kLayerC0000000;
        q.GetRay().Start() = self->CActor::pos;
        q.GetRay().Start().y += 0.1f;
        q.GetRay().Dir() = up;
        q.GetRay().t1 = Y(water.pos) - q.GetRay().Start().y - 0.25f;
        if (CastQuery(&q)) self->percentSubmerged = 0.0f;
    }
    float lift = 0.0f;
    if (self->percentSubmerged > 0.0f) lift = -self->gravity * self->percentSubmerged / self->density;
    return lift;
}

// Creates the navigator on first use; returns whether there is one.
extern "C" int CMover__EnsureNavigator(CMover* self)
{
    if (!self->navigator) self->navigator = (MoverNavigator*)MoverNavigator__ctor((MoverNavigator*)Heap_New(sizeof(MoverNavigator)), self);
    int r = 1;
    if (!self->navigator) r = 0;
    return r;
}

// Friction between two surface types, from tables\SurfSurf.tbd.
extern "C" float CMover__GetSurfaceFriction(CMover* self, int surface, int ground)
{
    SurfacePair* pair = (SurfacePair*)SurfSurf__GetPairCell(&lbl_803D3C58, surface, ground);
    if (pair) return pair->cog * 2.0f;
    return 2.0f;
}

// Name of the surface that the mover stands on, 0 in the air.
extern "C" const char* CMover__GetGroundSurfaceName(CMover* self)
{
    const char* name;
    if (self->onGround) name = gSurfaces->GetEntryName(self->groundSurface);
    else name = 0;
    return name;
}
