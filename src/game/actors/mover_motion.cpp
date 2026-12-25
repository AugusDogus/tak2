// CMover: one step of its motion, keeping it on the ground, contact with other actors, and its seat for a rider.
#define OWNS_801E5030
#include "game/functions.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/model.h"
#include "game/query.h"
#include "game/script.h"

// A bone that the game turns by itself. Here it is the one that a rider sits on.
struct ControlSurface {
    GP(Bone) bone;
    Mtx44 rest;                     // 0x04
};
SIZE_CHECK(ControlSurface, 0x44);

// Values of CProtagonist::pushHint.
#define kHintImpotent lbl_8040706C      // 1: does not push others
#define kHintJuggernaut lbl_80407070    // 2: is not pushed by others
// Result flags of Protagonist_v31.
#define kContactIgnored lbl_80407084    // 0
#define kContactMoved lbl_80407088      // 1: the position changed
#define kContactTurned lbl_8040708C     // 2: the rotation changed
#define kContactSlowed lbl_80407098     // 2: the velocity changed

// ts_Actor::scriptFlags, tells the scripts that the mover stands on the ground.
enum { kScriptOnGround = 0x10000000 };

extern "C" {
extern const S32 lbl_8040706C, lbl_80407070, lbl_80407084, lbl_80407088, lbl_8040708C, lbl_80407098;
extern S32 lbl_80405708;                // EVENT_TO_ACTORS
extern S32 lbl_804056E8;                // event 0x2002D: ran straight into a wall
extern Vec3f lbl_803D6148;              // up
extern char CStageEntity__vtable[], CQuery__vtable[];
extern char lbl_80384B70[];             // vtable of CQueryLine
extern char lbl_80344E50[];             // vtable of PooledListChunk
extern char lbl_80344EA0[];             // vtable of PooledObject
extern char lbl_803736A8[];             // vtable of ObbObbPair

Vec3f GetBonePosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
int GetPlaneAlong(Contact* contact, const Vec3f* axis, Vec3f* point, Vec3f* normal) asm("Contact__GetPlaneEx");

Vec3f CMover__AvoidWalls(CMover* self, float dt);
int CMover__RespondToSurface(CMover* self, Vec3f* point, Vec3f* normal);
}

// ObbObbPair with an inline destructor, for a test on the stack.
struct LocalPair {
    GP(void) pool;
    S32 links[3];
    GP(char) vtable;
    S32 kind;
    GP(ObbShape) a;
    GP(ObbShape) b;
    LocalPair(void* p, char* v, const int& k, ObbShape* x, ObbShape* y) { pool = p; kind = k; vtable = v; a = x; b = y; }
    ~LocalPair() { vtable = lbl_80344EA0; }
};
struct LocalObbPair : LocalPair {
    U32 done;
    char results[0x154];
    Vec3f points[48];
    char result[0x28];
    LocalObbPair(ObbShape* x, ObbShape* y) : LocalPair(0, lbl_803736A8, kPairObbObb, x, y) { done = 0; }
};
SIZE_CHECK(LocalObbPair, 0x3E0);

// CQueryLine once more, for the feelers of CMover__AvoidWalls, which need the constructors to store in this order.
struct FeelerRay : CollisionShape {
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(CollisionPair) hit;
    S32 active;

    static U32 Mix(U32 f, U32 bits, U32 mask) { return (f & ~mask) | (bits & mask); }
    FeelerRay()
    {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        active = 0;
        t0 = 0.0f;
        t1 = 1.0f;
        flags = Mix(Mix(Mix(0, kRayHitBoth, kRaySideMask), kRaySegment, kRayRangeMask), kRayAll, kRayModeMask);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void SetSides(U32 k) { flags = (flags & ~kRaySideMask) | (k & kRaySideMask); }
    void SetMode(U32 k) { flags = (flags & ~kRayModeMask) | (k & kRayModeMask); }
    int KeepsHit() const { U32 k = flags & kRayModeMask; return k == kRayNearest || k == kRayFarthest; }
    // Normal of the surface that was hit; 0 if the ray does not keep its hit.
    int GetNormal(Vec3f& out) const
    {
        if (!KeepsHit()) return 0;
        const CollisionPair* p = hit;
        switch (p->kind) {
        case kPairRayMesh: out = ((const RayMeshPair*)p)->Best()->triangle->Normal(); break;
        case kPairRayObb: out = ((const RayObbPair*)p)->normal; break;
        case kPairRayAabb: out = ((const RayAabbPair*)p)->normal; break;
        default: return 0;
        }
        return 1;
    }
};
struct FeelerType {
    S32 value, mask, childMask, childShift;
    FeelerType& operator=(const FeelerType& o)
    {
        value = o.value;
        mask = o.mask;
        int shift = o.childShift;
        childMask = o.childMask;
        childShift = shift;
        return *this;
    }
};
struct FeelerEntity {
    FeelerType type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;
    GP(char) vtable;
    FeelerEntity(const FeelerType& id)
    {
        vtable = CStageEntity__vtable;
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        ignoreActor = 0;
        selectShape = 1;
        shape = 0;
    }
};
struct FeelerQueryHead : FeelerEntity {
    FeelerQueryHead(const FeelerType& id) : FeelerEntity(id) { vtable = CQuery__vtable; }
};
struct FeelerQuery : FeelerQueryHead {
    S32 ownShape;
    SingleShapeInterface single;
    GP(IgnoreList) ignored;
    S32 ownsIgnored;
    PoolMark mark;
    FeelerQuery(const FeelerType& id) : FeelerQueryHead(id)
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
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
};
struct FeelerLine : FeelerQuery {
    FeelerLine(const FeelerType& id) : FeelerQuery(id) { vtable = lbl_80384B70; }
};
struct Feeler : FeelerLine {
    FeelerRay ray;
    Feeler(const FeelerType& id = *(const FeelerType*)kClass_64000000) : FeelerLine(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
    }
    float T() const { return ray.t; }
    float Length() const { return ray.dir.Length(); }
    int GetNormal(Vec3f& out) const { return ray.GetNormal(out); }
    ~Feeler() { CastQuery__dtor_a(this, 0); }
};
SIZE_CHECK(Feeler, 0x90);
struct FeelerResult {
    GP(MarkPool) pool;
    S32 links[3];
    GP(char) vtable;
    GP(Contact) items;
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    FeelerResult(MarkPool* p) { pool = p; vtable = lbl_80344E50; items = 0; }
};
static inline FeelerResult* NewFeelerResult(MarkPool* p)
{
    if (p) return new (p) FeelerResult(p);
    return new FeelerResult(p);
}
// CCollisionMgr::Find
static inline FeelerResult* Find(CCollisionMgr* world, Feeler* query)
{
    MarkPool* p = &world->pool;
    FeelerResult* n = NewFeelerResult(p);
    if (!n) return 0;
    CCollisionMgr__Cast(world, n, p, query);
    if (!n->items) {
        PoolDelete((PooledListChunk*)n);
        n = 0;
    }
    return n;
}

static inline int HasLayer(const Flags& layers, const Flags& layer)
{
    int r = 1;
    if (!(layers.v & layer.v)) r = 0;
    return r;
}

// Casts a query and says if it hit something; with a RayHit, also what.
static inline int Cast(CQueryLine& query)
{
    PooledListChunk* list = gCollision->Find(&query);
    int hit = 1;
    if (!list) hit = 0;
    return hit;
}
static inline int Cast(CQueryXZ& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

static inline int IsStillXZ(const Vec3f& v, float limit = 0.001f) { return Abs(v.x) < limit && Abs(v.z) < limit; }

static inline void SetOnGround(CMover* self, int on)
{
    self->onGround = on;
    if (on) self->ts->scriptFlags |= kScriptOnGround;
    else self->ts->scriptFlags &= ~kScriptOnGround;
}

static inline void SetHeight(CMover* self, float y)
{
    SetY(self->CActor::pos, y);
    self->UpdateObbCenter();
}

// Acceleration that keeps the mover out of walls. Three feelers (middle, left, right) go along the next step; the deepest
// hit pushes back along its normal.
extern "C" Vec3f CMover__AvoidWalls(CMover* self, float dt)
{
    Vec3f step = self->oldVel * dt;
    float reach = self->box.radius;
    Vec3f accel(0.0f, 0.0f, 0.0f);
    if (!IsStillXZ(step) && reach > 0.0f) {
        float height = Y(self->obbCenterLocal) + self->box.box.lo.y;
        float k = reach * (1.0f / sqrtf(step.x * step.x + Z(step) * Z(step)));
        float sideX = k * step.x;
        float sideZ = k * Z(step);
        Feeler feelers[3];

        feelers[0].includeMask = kLayerC0000000;
        FeelerRay& middle = feelers[0].ray;
        Vec3f& start = middle.Start();
        const Vec3f& from = self->oldPos;
        middle.SetMode(kRayNearest);
        start.Set(from.x, from.y + height, from.z);
        middle.Dir().Set(sideX + step.x, 0.0f, sideZ + Z(step));
        middle.SetSides(kRayHitFront);

        feelers[1].includeMask = kLayerC0000000;
        FeelerRay& left = feelers[1].ray;
        left.SetMode(kRayNearest);
        left.Start().Set(from.x + sideZ, start.y, from.z - sideX);
        left.Dir() = step;
        left.SetSides(kRayHitFront);

        feelers[2].includeMask = kLayerC0000000;
        FeelerRay& right = feelers[2].ray;
        right.SetMode(kRayNearest);
        right.Start().Set(from.x - sideZ, start.y, from.z + sideX);
        right.Dir() = step;
        right.SetSides(kRayHitFront);

        gCollision->pool.Rewind();
        float deepest = 0.0f;
        int hit = -1;
        for (int i = 0; i < 3; i++) {
            if (Find(gCollision, &feelers[i])) {
                float t = feelers[i].T();
                float depth = (1.0f - t) * feelers[i].Length();
                if (depth > deepest) {
                    deepest = depth;
                    hit = i;
                }
            }
        }
        if (hit >= 0) {
            Vec3f normal;
            feelers[hit].GetNormal(normal);
            float into = Dot(step, normal);
            if (into < 0.0f) {
                Vec3f push = normal * -into;
                accel.x += push.x / (dt * dt);
                accel.z += push.z / (dt * dt);
            }
        }
    }
    return accel;
}

// Moves for one step: along the ballistic path, or with the velocity after adding up the accelerations.
void CMover::Protagonist_v26(F32 dt)
{
    if (!envActive) return;
    Vec3f accel;
    ZeroVec(accel);
    if (keepAwayFromWall) accel += CMover__AvoidWalls(this, dt);
    SetY(accel, gravity);
    float buoyancy = CMover__UpdateBuoyancy(this);
    if (buoyancy > 0.0f) AddY(accel, buoyancy);
    if (percentSubmerged > 0.0f && Y(oldVel) < 2.0f) accel += oldVel * -3.0f;      // drag in the water
    CSimple__AdvanceTransform(this, dt);
    BallisticPath* path = &ballistic;
    if (path->active) {
        if (limitBallisticRange) CMover__CheckBallisticRange(this);
        MathUtil__AdvanceBallisticPath(path, &this->CActor::pos, &vel, 0.0f, dt);
    } else if (!attachment) {
        if (frictionEnabled && onGround) {
            float k = -friction;
            AddX(accel, k * oldVel.x);
            AddZ(accel, k * oldVel.z);
        }
        int moves = 0;
        if (!Simple_v54() && !carrier) moves = 1;
        if (moves) vel = oldVel + accel * dt;
        CFloater__UpdateMovement(this, dt);
    }
    UpdateObbCenter();
}

// End of a step: advances the time of the ballistic path. Where it ends, the mover is pushed out of others.
void CMover::Protagonist_v27(F32 dt)
{
    if (envActive) {
        CSimple::Protagonist_v27(dt);
        BallisticPath* path = &ballistic;
        if (ballistic.active) {
            MathUtil__AdvanceBallisticPathTime((char*)path, dt);
            int active = ballistic.active;
            if (!active) {
                CMover__PushOutOfOthers(this);
                oldBallistic = active;
                CSimple__UpdateCollisionMask(this);
            }
        }
    }
}

// Gets onto a mount. The two do not collide, and the mover hears of the removal of the mount.
extern "C" void CMover__Mount(CMover* self, CMover* mount)
{
    self->mount = mount;
    mount->rider = self;
    CProtagonist__AttachTo(self, self->mount);
    ActorInterface* body = (ActorInterface*)(CollisionInterface*)self->mount->collision;
    self->ignoreInterface = body;
    if (body) {
        self->ignoreActor = body->ActorInterface_v05();
        CActor* ignored = self->ignoreInterface->ActorInterface_v05();
        int events = lbl_80405708;
        self->ignoredActor = ignored;
        if (events) ignored->deathEvents |= events;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}

// Gets off the mount.
extern "C" void CMover__Dismount(CMover* self)
{
    if (self->mount) {
        self->mount->rider = 0;
        self->mount = 0;
        CProtagonist__AttachTo(self, 0);
        self->ignoreInterface = 0;
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}

// Mover__SetSeatOffset
extern "C" void CMover__SetSeatOffset(CMover* self, Vec3f* offset) { self->seatOffset = *offset; }

// A rider takes its place and its velocity from the mount.
void CMover::Actor_v12()
{
    if (mount) {
        mount->Mover_v59(&this->CActor::pos);
        mount->Mover_v60(&rot);
        UpdateObbCenter();
        vel = mount->vel;
        angVel = mount->angVel;
        Actor_v20();
    }
    CSimple::Actor_v12();
}

// After the movement: finds the ground below the mover, puts it there and tells the actor that it stands on. In place of
// that a mover with an attachment follows it.
void CMover::Actor_v16()
{
    if (!envActive) return;
    if (mount) {
        CSimple::Actor_v16();
        return;
    }
    int wasOnGround = onGround;
    if (followingPath) {
        SetOnGround(this, dropOnGround);
        vel.y = 0.0f;
    } else {
        int noGround = 0;
        if (Simple_v54() || CMover__GetIgnoreGroundCol(this) || carrier) noGround = 1;
        ObbShape* body;
        if (noGround) {
            SetOnGround(this, 0);
            CActor::pos.y = oldPos.y;
        } else if ((body = attachment) != 0) {
            Mtx44 frame;
            frame.Set(*body->rot, *body->pos);
            CActor::pos = attachmentPos * frame;
            SetOnGround(this, 1);
        } else {
            // The ray starts in the middle of the box, higher if the mover falls fast.
            float height = (box.box.lo.y + box.box.hi.y) * 0.5f + Y(obbCenterLocal);
            if (Protagonist_v41()->y < gravity * 0.1f) height -= Protagonist_v41()->y * gTime.dt;
            gCollision->pool.Rewind();
            CQueryXZ query;
            query.SetIgnored((IgnoreList*)CCollisionMgr__MakeIgnoreList(this, ignoreSupport, 0), 0);
            query.excludeMask = kLayer02000000;
            query.Above(CActor::pos, height);
            RayHit hit;
            int found = Cast(query, hit);
            if (found && hit.normal.y < 0.17f) found = 0;       // too steep
            if (ballistic.active && vel.y > 0.0f) found = 0;
            if (!found) {
                SetOnGround(this, 0);
                groundY = -100000.0f;
            } else {
                float y = hit.pos.y;
                if (onGround && y == groundY && !(vel.y > 0.0f) && Y(CActor::pos) > groundY) {
                    SetHeight(this, oldPos.y);
                } else if (Y(CActor::pos) - 0.049999997f <= y) {
                    groundY = y;
                    if (Y(CActor::pos) < y && !(hit.actor && HasLayer(hit.actor->category, kLayer04000000))) SetHeight(this, hit.pos.y);
                    if (!(vel.y > 0.0f)) {
                        if (!onGround) {
                            SetOnGround(this, 1);
                            if (!touched) CSimple__SendTouchEvents(this, &hit.pos, &hit.normal, hit.surface, hit.actor);
                        }
                    } else {
                        SetOnGround(this, 0);
                    }
                } else {
                    groundY = y;
                    SetOnGround(this, 0);
                }
            }
            if (!onGround && noCliffFalls && Y(CActor::pos) - groundY > stepUpHeight) {
                CActor::pos = oldPos;
                SetOnGround(this, wasOnGround);
            }
            if (positionLocked) {
                CActor::pos = oldPos;
                SetOnGround(this, wasOnGround);
            }
            if (onGround) {
                vel.y = 0.0f;
                if (found) {
                    int surface = hit.surface;
                    if (surface != groundSurface) {
                        groundSurface = surface;
                        friction = CMover__GetSurfaceFriction(this, surfaceType, surface);
                    }
                }
            }
            CProtagonist* under = (CProtagonist*)CProtagonist__GetParent(this);
            if (under) {
                // Still on it? The boxes are compared with this one lowered to the feet.
                float centerY = Y(obbCenter);
                SetY(obbCenter, Y(CActor::pos));
                LocalObbPair pair(&box, under->Shape());
                int touching = ObbObbPair__Test(&pair);
                SetY(obbCenter, centerY);
                if (touching != 1) {
                    if (IsType(under, kClass_Simple)) ((CSimple*)under)->ProtagonistOff(this);
                    CProtagonist__AttachTo(this, 0);
                }
            } else if (found && onGround && hit.actor) {
                CProtagonist__AttachTo(this, hit.actor);
                if (IsType(hit.actor, kClass_Simple)) ((CSimple*)(CActor*)hit.actor)->ProtagonistOn(this);
            }
        }
    }
    CSimple::Actor_v16();
}

// Contact with a surface at a point. A mover that moves into the surface loses that part of its velocity. If the surface is a
// steep wall it also turns away by 180 degrees per second. One that faces the wall within 0.44 rad does not turn, but the
// touch is counted for Protagonist_v33.
extern "C" int CMover__RespondToSurface(CMover* self, Vec3f* point, Vec3f* normal)
{
    int result = kContactIgnored;
    if (Dot(self->vel, *normal) < 0.0f) {
        Vec3f back;
        back = *normal * -Dot(self->vel, *normal);
        self->vel += back;
        result |= kContactSlowed;
        Vec3f dir = *point - self->CActor::pos;
        dir.Normalize();
        gCollision->pool.Rewind();
        CQueryLine query;
        query.includeMask = kLayerC0000000;
        Vec3f end = *point + dir;
        query.GetRay().SetMode(kRayAny);
        query.GetRay().SetSegment(self->Pos(), end);
        query.GetRay().Start().y = self->Pos().y + 0.5f;
        query.GetRay().Dir().y = 0.0f;
        if (Cast(query) && normal->y < 0.8f) {
            float wallYaw = Yaw(*normal);
            float turn = WrapPi(Self(self->angles).y - wallYaw);
            if (turn > 2.7f || turn < -2.7f) {
                self->landingEventPending++;
            } else {
                float speed;
                if (turn > 0.0f) speed = Rad(-180.0f);
                else speed = Rad(180.0f);
                Self(self->angles).y = self->oldAngles.y + speed * gTime.dt;
                self->rot.SetEulerSteps(self->angles);
                result |= kContactTurned;
            }
        }
    }
    return result;
}

// pushHint as it counts against other. Actors in kLayer04000000 (avatars) can only push it if playerDisplace is set.
int CMover::Protagonist_v29(CActor* other)
{
    int impotent = kHintImpotent;
    int hint = pushHint;
    if (hint & impotent) return hint;
    if (!allowDisplace) return hint | kHintJuggernaut;
    if (HasLayer(other->category, kLayer04000000)) {
        if (!playerDisplace) return hint | kHintJuggernaut;
        return (hint & ~kHintJuggernaut) | impotent;
    }
    if (followingPath) return hint | kHintJuggernaut;
    return hint;
}

// Resolves the contact for this side: moves out of the other actor if it has to give way, and slides along the surface.
int CMover::Protagonist_v31(CActor* other, Contact* contact, int arg)
{
    int yields = 1;
    int hit = 0;
    int isProtagonist = 0;
    int result = kContactIgnored;
    pushedHint = kHintJuggernaut;
    if (IsType(other, kClass_Protagonist)) {
        CMover* o = (CMover*)other;     // a mover only where the type is tested
        isProtagonist = 1;
        if (allowDisplace == 0) yields = 0;
        else if (pushHint & kHintJuggernaut) yields = 0;
        else if (o->Protagonist_v29(this) & kHintImpotent) yields = 0;
        else if (HasLayer(o->category, kLayer04000000) && playerDisplace == 0) yields = 0;
        else if (IsType(o, kClass_Mover) && o->onGround == 0) yields = 0;
        if (o->pushHint & kHintJuggernaut) yields = 1;
        if (IsType(o, kClass_Protagonist)) pushedHint = o->pushHint;
        if (IsType(o, kClass_Mover) && o->pushedHint == kHintJuggernaut) pushedHint = o->pushedHint;
    }
    if (followingPath || noDisplace) yields = 0;
    Vec3f point;
    Vec3f normal;
    F32 back;
    F32 front;
    int found;
    if (planeFitAlwaysVertical) found = GetPlaneAlong(contact, &lbl_803D6148, &point, &normal);
    else found = Contact__GetPlane(contact, &point, &normal);
    if (found) {
        Contact__GetDepths(contact, &point, &normal, &back, &front);
        if (contact->b == this) Negate(normal);
        hit = 1;
    }
    if (yields && hit) {
        Vec3f push = normal * (back + front + 0.04f);
        CActor::pos += push;
        obbCenter += push;
        result |= kContactMoved;
        CollisionVolumeSet* set = Protagonist_v36();
        if (set) {
            for (unsigned i = 0; i < (unsigned)set->count; i++) {
                CollisionVolume* volume = &set->volumes[i];
                volume->box.ownPos += push;
            }
        }
        if (isProtagonist && push.y > 0.0f) SetOnGround(this, 0);
    }
    if (yields && hit) result |= CMover__RespondToSurface(this, &point, &normal);
    return result;
}

// Touched another actor: ends the ballistic flight. If CMover__RespondToSurface found a wall straight ahead in this step, the mover sends
// itself the event for that.
void CMover::Protagonist_v33(CActor* other, Contact* contact)
{
    if (landingEventPending) {
        int event = lbl_804056E8;
        if (event) ((EventHandler&)*this).HandleEvent(event, 0, 0);
        landingEventPending = 0;
    }
    CSimple::Protagonist_v33(other, contact);
    if (ballistic.active) {
        ballistic.active = 0;
        ZeroVec(vel);
    }
}

// What it collides with now, bits as for CSimple::Simple_v55: 2 in a ballistic flight, 5 when stationary, else all three;
// nothing while it is carried or not active.
int CMover::Simple_v55()
{
    int bits = collisionParticipating;
    if (bits == -1) {
        if (envActive) {
            if (ballistic.active) return 2;
            int carried = 1;
            if (carrier == 0) carried = 0;
            if (!carried) {
                if (Simple_v54()) return 5;
                return 7;
            }
        }
        return 0;
    }
    return bits;
}

// Position of the seat: the rider bone and seatOffset, which turns with the seat.
void CMover::Mover_v59(Vec3f* out)
{
    Vec3f seat = GetBonePosition(this, riderBone->bone->b.id);
    Mtx33 m;
    Mover_v60(&m);
    seat = seat + seatOffset * m;
    *out = seat;
}

// Rotation of the seat in the world.
void CMover::Mover_v60(Mtx33* out)
{
    Mat33 m;
    CActor__GetBoneParentRotation(this, riderBone->bone->b.id, &m);
    out->Assign(m * rot);
}

static inline float StickX(InputDevice* device)
{
    if (device->axesOn) return device->axes[PADAXIS_STICK_X];
    return 0.0f;
}

// A point 1 in front of the mover, to the side by the stick or the direction buttons.
Vec3f CMover::Mover_v61(F32 scale)
{
    InputDevice* device = gInput->GetPlayerDevice(pad);
    Vec3f d(-StickX(device) * scale, 0.0f, 1.0f);
    if (device->IsDown(PADKEY_LEFT)) d.x = scale;
    if (device->IsDown(PADKEY_RIGHT)) d.x = -scale;
    const Vec3f& at = Pos();
    const Mtx33& frame = Rot();
    Vec3f r;
    r = d * frame + at;
    return r;
}

// Stick of the controller, forward and back.
F32 CMover::Mover_v62()
{
    InputDevice* device = gInput->GetPlayerDevice(pad);
    float y;
    if (device->axesOn) y = device->axes[PADAXIS_STICK_Y];
    else y = 0.0f;
    return y;
}
