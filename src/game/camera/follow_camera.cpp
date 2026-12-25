// The camera behind the player: setup, the update that writes the view matrix, its heading and place, and the breadcrumbs
// of the player's way, which it follows when something hides the player.
#define OWNS_800F48C8
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/simple.h"

// FollowCamera::flags
enum FollowCameraFlags {
    kFollowPathHidden = 0x20,           // no free line from the focus to the place at the end of a detour
    kFollowPushed = 0x40,               // moved out of a wall
    kFollowTurned = 0x200,              // turned by the stick
    kFollowHoldHeading = 0x8000,        // do not swing around the target
    kFollowGoalHidden = 0x20000,        // no free line from the target to the wanted place
    kFollowEyeHidden = 0x40000,         // nor to the place after the move of this step
    kFollowDetour = 0x80000,            // goes to a breadcrumb
    kFollowDetourDone = 0x100000,       // stays there until the target moves on
    kFollowGrounded = 0x200000,
    kFollowClose = 0x400000,            // near the target, uses a fixed height
    kFollowUseTargetHeading = 0x800000,
    kFollowRecenter = 0x1000000,        // swings behind the target fast
    kFollowRecenterLatched = 0x4000000  // until it is there
};

// FollowCamera::mode
enum { kFollowChase = 1, kFollowFreeLook = 2, kFollowKeepFreeEye = 4 };

// FollowCamera::moveState
enum { kTargetStands = 4, kTargetMoves = 8 };

enum { kNumCrumbs = 40 };

extern "C" {
extern char lbl_80344E50[];             // vtable of PooledListChunk
extern F32 lbl_80406F8C;                // 180 / pi
extern char FollowCamera__vtable[];
ObbShape* ObbShape_Construct(ObbShape* self, Mtx33* rotation, Vec3f* position, const Vec3f* half) asm("OrientedBox__Construct");

int Camera__TryComputeHeadingBetweenXZPoints(Vec3f* from, float x, float z, F32* heading);
void FollowCamera__CheckHolding(FollowCamera* self, int mode, AvatarModeMount* mount, S32* holding);
void FollowCamera__ComputeHeading(FollowCamera* self, Vec3f* focus, float targetHeading, F32* heading, float dt);
void FollowCamera__ComputeGoal(FollowCamera* self, float distance, float heading, float height, Vec3f* focus, Vec3f* goal, float dt, int plain);
void FollowCamera__DropCrumb(FollowCamera* self, Vec3f* pos);
Vec3f* FollowCamera__GetNewestCrumb(FollowCamera* self, S32* index);
Vec3f* FollowCamera__GetCrumbBefore(FollowCamera* self, S32* index, S32* before);
int FollowCamera__FindDetourCrumb(FollowCamera* self, Vec3f* from, Vec3f* to, Vec3f* out, S32* index);
}

static inline float Deg(float rad) { return rad * lbl_80406F8C; }
static inline bool operator==(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline float Len(const Vec3f& v) { return sqrtf((v * v).Ref().Ref().Sum()); }

// The index goes through this inline for the right register.
static inline AvatarMode*& ModeAt(GP(AvatarMode)* modes, int mode) { return modes[mode]; }

static inline TriangleHit* BestHit(RayMeshPair* p) { if (!p->best.triangle) return 0; return &p->best; }
static inline Vec3f Opposite(const Vec3f& v) { return -v; }
static inline U32 ClassOf(CStageEntity* e) { return e->type.value; }
static inline bool IsKind(CStageEntity* e, TypeId* id) { return (ClassOf(e) & id->mask) == id->value; }
static inline bool IsOf(CStageEntity* e, TypeId* id) { return id->Is(e->type.value); }

// RayHit with its own Fill: the loops of FollowCamera__FindDetourCrumb need the small differences to RayHit::Fill.
struct SightHit : RayHit {
    int Fill(RayShape& ray, PooledListChunk* list)
    {
        if (!list) { actor = 0; return 0; }
        U32 mode = ray.flags & kRayModeMask;
        if (mode == kRayAny) {
            int any = 1;
            actor = 0;
            if (!ray.hit) any = 0;
            return any;
        }
        if (mode == kRayAll) {
            actor = 0;
            return 1;
        }
        if (!ray.hit) { actor = 0; return 0; }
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
                Color().Set(0.0f, 0.0f, 0.0f);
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
            } else if (IsOf(entity, kClass_Protagonist)) {
                actor = (CActor*)(CStageEntity*)entity;
                material = -1;
                ActorInterface* a = (ActorInterface*)(CollisionInterface*)actor->collision;
                if (!a) surface = 0xff;
                else surface = a->ActorInterface_v11(pos, Opposite(Normal()), -1);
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
        return 1;
    }
};

// Result of a cast. PooledListChunk without its base class: the constructor of the base stores another vtable first, and
// with that store the loops of FollowCamera__FindDetourCrumb come out different.
struct CastResult {
    MarkPool* pool;
    S32 prev, self, end;
    void* vtable;           // 0x10
    void* contacts;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    CastResult(MarkPool* p) { vtable = lbl_80344E50; pool = p; contacts = 0; }
};
static inline PooledListChunk* NewResult(MarkPool* p)
{
    if (p) return (PooledListChunk*)new (p) CastResult(p);
    return (PooledListChunk*)new CastResult(p);
}
// CCollisionMgr::Find with it.
static inline PooledListChunk* Find(CCollisionMgr* world, CStageEntity* query)
{
    MarkPool* p = &world->pool;
    PooledListChunk* n = NewResult(p);
    if (!n) return 0;
    world->Cast(n, p, query);
    if (!n->items) {
        PoolDelete(n);
        n = 0;
    }
    return n;
}

// Casts the line and reads what it hit; 0 if that is nothing.
static inline int Cast(CQueryLine& line, SightHit& hit)
{
    gCollision->pool.Rewind();
    return hit.Fill(line.GetRay(), Find(gCollision, &line));
}

// Rotation about y, then x, then z. Mtx44::SetEulerYXZ does the same but does not inline the products.
static inline void SetEuler(Mtx44& m, const Vec3f& angles)
{
    Mtx44 tx;
    Mtx44& x = tx;
    Mtx44 y;
    Mtx44 z;
    Mtx44 t;
    x.SetRotX(angles.x);
    y.SetRotY(angles.y);
    z.SetRotZ(angles.z);
    t.Mul(x, z);
    m.Mul(y, t);
}

// Heading of the view from eye to focus in degrees.
static inline void ViewHeading(Vec3f* eye, const Vec3f& focus, F32* heading)
{
    Camera__TryComputeHeadingBetweenXZPoints(eye, focus.x, Z(focus), heading);
}

// Makes the box symmetric around its origin, large enough for the bounds.
static inline void FitBox(ObbShape& box, const Aabb* bounds)
{
    if (bounds) {
        {
            float y = __builtin_fabsf(bounds->lo.y);
            Vec3f lo(__builtin_fabsf(bounds->lo.x), y, __builtin_fabsf(bounds->lo.z));
            Vec3f hi = Abs(bounds->hi);
            box.box.hi = Max(lo, hi);
            box.box.lo = -box.box.hi;
        }
        box.radius = box.box.hi.Length();
    }
}

// Constructor. Not a member: written as one it does not come out right (one more register).
extern "C" FollowCamera* FollowCamera__ctor(FollowCamera* self)
{
    self->next = 0;
    self->prev = 0;
    self->id = 0;
    OFF(void*, self, 0xC) = FollowCamera__vtable;
    ObbShape_Construct(&self->box, &self->boxRot, &self->boxCentre, 0);
    Aabb* bounds = &self->boxBounds;
    self->target = 0;
    self->unk_018.Zero();
    self->angles.Zero();
    self->eye.Set(0.0f, 2.0f, -2.0f);
    self->moveState = kTargetMoves | 1;
    self->crumbCursor = -1;
    self->unk_0C4 = 0.0f;
    self->turn = 0.0f;
    self->flags = 0;
    self->crumbSerial = 0;
    self->focus.Zero();
    self->offset.Zero();
    self->heading = 0.0f;
    self->pitch = 0.0f;
    self->lift = 0.0f;
    self->lastFocus.Zero();
    self->anchor.Zero();
    self->acceleration = 16.0f;
    self->maxSpeed = 20.0f;
    self->radius = 0.45f;
    self->unk_134 = -10000.0f;
    float base = -3.25f;
    float nearer = base + 0.7f;
    float farther = base + -0.3f;
    float half = 0.5f;
    self->distance = base;
    self->farDistance = farther;
    self->measuredDistance = base;
    self->Distance = base;
    self->lastDistance = farther;
    self->defaultDistance = base;
    self->nearDistance = nearer;
    self->FocalHeight = 0.75f;
    self->anchorYaw = 0.0f;
    self->speed = 0.0f;
    self->unk_190 = 0;
    self->blockedTime = 0.0f;
    self->targetSpeed = 0.0f;
    self->contactState = 0;
    self->holding = 0;
    self->FollowHeight = half;
    self->height = 0.5f;
    self->distanceEasing = 0;
    self->unk_0C8 = 0.5f;
    self->defaultHeight = 0.5f;
    self->defaultFocalHeight = 0.75f;
    self->pitchStep = 0;
    self->targetGrip.Zero();
    self->targetCentre.Zero();
    self->mode = kFollowChase;
    self->freeDistance = 5.0f;
    self->heightLocked = 0;
    self->focalHeightLocked = 0;
    self->distanceLocked = 0;
    self->heightSaved = 0;
    self->focalHeightSaved = 0;
    self->distanceSaved = 0;
    self->freeEye.Zero();
    self->freeAngles.Zero();
    self->noCollide = -1;
    memset(lbl_803C60B0, 0, sizeof(lbl_803C60B0));
    self->boxRot.SetIdentity();
    self->boxHalf.Set(0.5f, 0.5f, 0.5f);
    bounds->lo = -self->boxHalf;
    bounds->hi = self->boxHalf;
    FitBox(self->box, bounds);
    self->reach = sqrtf(self->distance * self->distance + self->height * self->height);
    if (!(self->reach >= 3.5f)) self->reach = 3.5f;
    return self;
}

// Adds a step to the time that is done; the last step is cut to end exactly with the frame.
static inline void Advance(float& done, float& step, const float& frame)
{
    if (!(done + step <= frame)) {
        step = frame - done;
        done = frame;
    } else {
        done += step;
    }
}

// Moves the camera and writes the view matrix. The frame is split into steps of 1/30 s when the camera is far from its place.
void FollowCamera::ComputeMatrix(Mtx44* out)
{
    Vec3f newFocus;
    Vec3f up;
    Vec3f unused1, unused2, unused3, unused4;   // the original has room for them
    Vec3f newEye;
    Vec3f goal;
    Vec3f push;
    Vec3f vel;
    Vec3f crumbAt;
    F32 yaw;
    S32 crumbIndex;
    F32 newYaw;
    if (!target) return;
    if (!gInput->HasDevice(target->playerIndex)) return;
    InputDevice* pad = gInput->GetPlayerDevice(target->playerIndex);
    target->isOnGround->Get(&grounded);
    if (target->mode == AVATAR_MODE_LEDGE) grounded = 1;
    if (grounded) flags |= kFollowGrounded;
    float maxStep = 1.0f / 30.0f;
    float frame = gTime.dt;
    up.Set(0.0f, 1.0f, 0.0f);
    FollowCamera__ComputeFocus(this, &newFocus, frame, 0);
    if (target->mode == AVATAR_MODE_ZIPLINE) AddY(newFocus, 1.5f);
    float startHeading = Deg(WrapPiN(target->yaw));
    FollowCamera__ComputeHeading(this, &newFocus, startHeading, &yaw, frame);
    yaw = Deg(WrapPiN(Rad(yaw)));
    FollowCamera__ComputeGoal(this, distance, yaw, height, &newFocus, &goal, frame, 1);
    FollowCamera__MoveToGoal(this, &goal, &newFocus, frame, 1.0f);
    Vec3f d;
    d = goal - eye;
    float step;
    if (!(radius * 0.25f * radius >= LenSq(d)) && !(frame <= maxStep)) step = maxStep;
    else step = frame;
    float done = 0.0f;
    targetSpeed = Len(target->vel);
    do {
        Advance(done, step, frame);
        if (grounded) ridePos = target->CActor::pos;
        lastDistance = measuredDistance;
        float targetHeading = Deg(WrapPiN(target->yaw));
        int moving = 0;
        FollowCamera__ComputeFocus(this, &newFocus, step, 0);
        FollowCamera__LimitFocusStep(this, &newFocus, step);
        vel = target->vel;
        Vec3f__ZeroSmallComponents(&vel);
        if (vel.x != 0.0f || vel.z != 0.0f || vel.y != 0.0f) moving = 1;
        if (mode & kFollowChase) {
            FollowCamera__DropCrumb(this, &newFocus);
            FollowCamera__ComputeHeading(this, &newFocus, targetHeading, &yaw, step);
            yaw = Deg(WrapPiN(Rad(yaw)));
            if (distanceEasing) {
                float most = distanceRate * step;
                float left = distance - easedDistance;
                if (!(left <= most)) easedDistance += most;
                else if (!(left >= -most)) easedDistance -= most;
                else {
                    easedDistance = distance;
                    distanceEasing = 0;
                }
                FollowCamera__ComputeGoal(this, easedDistance, yaw, height, &newFocus, &goal, step, 0);
            } else {
                FollowCamera__ComputeGoal(this, distance, yaw, height, &newFocus, &goal, step, 0);
            }
            Vec3f body = target->CActor::pos;
            Vec3f moved;
            body.y += FocalHeight;
            FollowCamera__TestView(this, &body, &goal, step, kFollowGoalHidden);
            if ((flags & (kFollowGoalHidden | kFollowDetour | kFollowDetourDone)) || ((flags & kFollowClose) && !(targetSpeed >= 2.0f)))
                FollowCamera__MoveToGoal(this, &goal, &newFocus, step, 0.55f);
            else if (flags & kFollowPushed)
                FollowCamera__MoveToGoal(this, &goal, &newFocus, step, 0.75f);
            else
                FollowCamera__MoveToGoal(this, &goal, &newFocus, step, 1.0f);
            if (!(flags & kFollowDetour) || moving) FollowCamera__TestView(this, &body, &goal, step, kFollowEyeHidden);
            if (flags & kFollowDetourDone) {
                moved = newFocus - anchor;
                float dist = Len(moved);
                float turned = Deg(WrapPiN(Rad(targetHeading - anchorYaw)));
                if (!(flags & (kFollowGoalHidden | kFollowEyeHidden))) {
                    if ((!(dist <= 0.2f) && lastDistance < distance) || !(__builtin_fabsf(turned) <= 5.0f)) flags &= ~kFollowDetourDone;
                }
            }
            if ((flags & kFollowPushed) && !(__builtin_fabsf(measuredDistance) <= reach + 2.5f)) blockedTime = 4.5f;
            // Blocked for a third of a second: take the way of the target. After 3.5 seconds jump to it.
            if (!(blockedTime <= 0.33f) && !(flags & kFollowTurned) && turn == 0.0f) {
                if (!(blockedTime >= 3.5f) && FollowCamera__FindDetourCrumb(this, &body, &eye, &crumbAt, &crumbIndex) == 1) {
                    flags |= kFollowDetour;
                    anchor = newFocus;
                    anchorYaw = targetHeading;
                    flags &= ~kFollowRecenterLatched;
                    if (crumbIndex != crumb) blockedTime = 1.0f;
                    crumb = crumbIndex;
                    if (crumbAt == crumbRaw) {
                        crumbAt = crumbPos;
                    } else {
                        crumbPos = crumbAt;
                        crumbRaw = crumbPos;
                    }
                    goal = crumbAt;
                    ViewHeading(&goal, newFocus, &yaw);
                    crumbYaw = yaw;
                    angles.SetY(yaw);
                    FollowCamera__SlowDown(this, 1);
                    float atLeast = targetSpeed;
                    if (!(atLeast >= 2.0f)) atLeast = 2.0f;
                    FollowCamera__RaiseSpeed(this, atLeast * 1.1f);
                    FollowCamera__MoveToGoal(this, &goal, &newFocus, step, 1.0f);
                    FollowCamera__MeasureDistance((char*)this, &newFocus, &goal, step);
                    Vec3f left;
                    left = goal - crumbAt;
                    if (!(Len(left) >= 0.1f)) {
                        flags &= ~kFollowDetour;
                        flags |= kFollowDetourDone;
                        ZeroVec(crumbRaw);
                        FollowCamera__TestView(this, &newFocus, &goal, step, kFollowPathHidden);
                        if (!(flags & kFollowPathHidden)) blockedTime = 0.0f;
                    }
                } else if (!(blockedTime <= 3.5f)) {
                    FollowCamera__FindFreeView(this, &newFocus, &goal);
                    eye = goal;
                    blockedTime = 0.0f;
                    flags &= ~(kFollowDetour | kFollowDetourDone);
                    F32 a = angles.Y();
                    ViewHeading(&goal, newFocus, &a);
                    angles.SetY(a);
                    yaw = a;
                }
            } else if (!(blockedTime <= 3.5f)) {
                FollowCamera__FindFreeView(this, &newFocus, &goal);
                eye = goal;
                blockedTime = 0.0f;
                F32 a = angles.Y();
                ViewHeading(&goal, newFocus, &a);
                angles.SetY(a);
                yaw = a;
                flags &= ~(kFollowDetour | kFollowDetourDone);
            } else if (flags & kFollowTurned) {
                flags &= ~(kFollowDetour | kFollowDetourDone);
            } else if (flags & (kFollowDetour | kFollowDetourDone)) {
                if (flags & (kFollowGoalHidden | kFollowEyeHidden | kFollowDetourDone)) {
                    goal = eye;
                    yaw = angles.Y();
                    FollowCamera__MeasureDistance((char*)this, &newFocus, &eye, step);
                    if (!(measuredDistance >= distance) && (flags & kFollowDetourDone)) flags &= ~kFollowDetourDone;
                } else if (flags & kFollowDetour) {
                    flags |= kFollowDetourDone;
                    flags &= ~kFollowDetour;
                }
            } else {
                if (flags & kFollowDetour) flags |= kFollowDetourDone;
                flags &= ~kFollowDetour;
            }
            if (FollowCamera__FindPushOut(this, &goal, radius, 5.0f, &push) == 1) {
                goal += push;
                if (flags & kFollowDetour) crumbPos += push;
                if (contactState) FollowCamera__EaseDistance(this, step, 1, &goal, &newFocus);
                FollowCamera__SlowDown(this, 1);
                FollowCamera__RaiseSpeed(this, 4.0f);
                FollowCamera__MoveToGoal(this, &goal, &newFocus, step, 1.0f);
                newEye = goal;
                ViewHeading(&newEye, newFocus, &newYaw);
                turn = 0.0f;
                flags |= kFollowPushed;
                flags &= ~kFollowRecenterLatched;
            } else {
                newEye = goal;
                newYaw = yaw;
                flags &= ~0xC;
                flags &= ~kFollowPushed;
            }
            lastDistance = measuredDistance;
            eye = newEye;
            if (flags & kFollowTurned) {
                F32 a = angles.Y();
                ViewHeading(&newEye, newFocus, &a);
                angles.SetY(a);
            } else {
                angles.SetY(newYaw);
            }
            turn = 0.0f;
            if (!(flags & kFollowDetour)) FollowCamera__MeasureDistance((char*)this, &newFocus, &newEye, step);
        }
        if (mode & kFollowFreeLook) {
            Vec3f stick;
            Vec3f arm;
            Mtx44 rot;
            stick.y = pad->GetAxis(PADAXIS_STICK_X);
            stick.x = pad->GetAxis(PADAXIS_STICK_Y);
            SetZ(stick, 0.0f);
            stick *= 0.08f;
            freeDistance += -pad->GetAxis(PADAXIS_C_Y) * 0.2f;
            arm.x = 0.0f;
            arm.y = 0.0f;
            arm.z = -freeDistance;
            freeAngles += stick;
            SetEuler(rot, freeAngles);
            arm = rot.Transform(arm);
            newEye = newFocus + arm;
            freeEye = newEye;
            if (!(frame - done >= step)) step = frame - done;
        }
        if (mode & kFollowKeepFreeEye) newEye = freeEye;
        Camera__TryComputeHeadingBetweenXZPoints(&newEye, newFocus.x, Z(newFocus), &heading);
        focus = newFocus;
    } while (done < frame);
    AddY(newFocus, lift);
    if (newEye.x == newFocus.x && newEye.z == Z(newFocus)) {
        newEye.x += 0.001f;
        newEye.z += 0.001f;
    }
    // The shaken position is not used, but the call keeps the time of the shake.
    Vec3f shaken = CCameraMgr__UpdateShake((char*)(CCameraMgr*)gCameraMgr, &newEye);
    Mtx44__LookAt(&newEye, &newFocus, &up, out);
}

// Turns the camera by rate * dt degrees around the target; a rate of 0 ends the turn. The second argument is not used.
extern "C" void FollowCamera__Turn(FollowCamera* self, Vec3f*, float rate, float dt)
{
    if (rate != 0.0f) {
        self->turn += rate * dt;
        self->flags |= kFollowTurned;
        self->flags &= ~kFollowRecenterLatched;
    } else {
        self->turn = 0.0f;
        self->flags &= ~kFollowTurned;
    }
    self->turn = Deg(WrapPiN(Rad(self->turn)));
}

// Called for action 18 of the controls while the follow camera is current.
extern "C" void fn_800F6478(FollowCamera*) {}

// Heading in degrees, -180 to 180, of the way from a point to (x, z). Returns 0 and leaves *heading alone if they are the same.
extern "C" int Camera__TryComputeHeadingBetweenXZPoints(Vec3f* from, float x, float z, F32* heading)
{
    if (from->x == x && from->z == z) return 0;
    float a = Atan2(from->x - x, from->z - z);
    a = a + lbl_80406F68;
    *heading = Deg(WrapPiN(a));
    return 1;
}

// Sets *holding if the target sits on a mount that the camera follows gently: a rhino, a boar or an actor of type 15, or if
// AvatarModeMount::unk_540 is set. Leaves it alone otherwise.
extern "C" void FollowCamera__CheckHolding(FollowCamera*, int mode, AvatarModeMount* mount, S32* holding)
{
    if (mode != AVATAR_MODE_MOUNT) return;
    if (AvatarModeMount__IsMover(mount)) {
        int type = ((CSimple*)CAvatar__GetMount((char*)mount))->actorType;
        if (type != ACTOR_RHINO && type != ACTOR_BOAR && type != 15) return;
    } else if (!AvatarModeMount__IsCatapult((char*)mount)) {
        return;
    }
    *holding = 1;
}

// Computes the new heading of the camera in degrees: it turns toward the heading of the target at a rate that depends on the size
// of the turn and on what the target does. While the target stands, the heading stays until it has moved away.
extern "C" void FollowCamera__ComputeHeading(FollowCamera* self, Vec3f* focus, float targetHeading, F32* heading, float dt)
{
    U32 oldFlags = self->flags;
    self->flags = oldFlags & ~kFollowHoldHeading;
    self->holding = 0;
    if (oldFlags & kFollowUseTargetHeading) {
        *heading = targetHeading;
        return;
    }
    int mode = self->target->mode;
    FollowCamera__CheckHolding(self, mode, (AvatarModeMount*)ModeAt(self->target->modes, mode), &self->holding);
    F32 yaw;
    Vec3f vel;
    vel = self->target->vel;
    Vec3f& v = vel;
    Vec3f__ZeroSmallComponents(&v);
    float speed = vel.Length();
    if (!(self->flags & kFollowRecenter)) {
        if ((self->moveState & kTargetMoves) && mode != AVATAR_MODE_MOUNT && mode != AVATAR_MODE_ROPE && mode != AVATAR_MODE_ZIPLINE
            && mode != AVATAR_MODE_LEDGE && mode != AVATAR_MODE_INTERACT) {
            // The second half cannot be true: the rope mode was ruled out above.
            if ((vel.x == 0.0f && v.z == 0.0f && __builtin_fabsf(v.y) < 0.3f && self->grounded)
                || (mode == AVATAR_MODE_ROPE && ((AvatarModeRope*)self->target->CurrentMode())->unk_60 == 6)) {
                self->lastFocus = self->target->CActor::pos;
                self->moveState &= ~kTargetMoves;
                self->moveState |= kTargetStands;
                *heading = self->angles.y;
                return;
            }
        } else if (self->moveState & kTargetStands) {
            Vec3f pos = self->target->CActor::pos;
            Vec3f d;
            if (self->turn != 0.0f) {
                FollowCamera__FaceTarget(self);
                self->turn = 0.0f;
            }
            d = pos - self->lastFocus;
            if (d.x * d.x + d.z * d.z > 0.1f * 0.1f || __builtin_fabsf(d.y) > 2.25f || mode == AVATAR_MODE_LEDGE
                || mode == AVATAR_MODE_MOUNT || mode == AVATAR_MODE_ROPE || mode == AVATAR_MODE_INTERACT || mode == AVATAR_MODE_ZIPLINE) {
                self->moveState |= kTargetMoves;
                self->moveState &= ~kTargetStands;
                *heading = self->angles.y;
                return;
            }
            *heading = self->angles.y;
            return;
        }
    }
    if (mode == AVATAR_MODE_MOUNT) {
        if (!self->holding) targetHeading = Deg(self->target->yaw);
    } else if (mode == AVATAR_MODE_ZIPLINE) {
        targetHeading += 15.0f;
    }
    Camera__TryComputeHeadingBetweenXZPoints(&self->eye, focus->x, focus->z, &yaw);
    float turn = yaw - targetHeading;
    turn = Deg(WrapPiN(Rad(turn)));
    float size = __builtin_fabsf(turn);
    // Never true: the size is at most 180.
    if (!(size < 220.0f) && !(self->flags & kFollowTurned)) {
        FollowCamera__RaiseSpeed(self, 29.0f);
        if (!self->contactState) self->flags |= kFollowHoldHeading;
    } else if (size < 2.0f && (self->flags & kFollowRecenterLatched)) {
        self->flags &= ~(kFollowRecenter | kFollowRecenterLatched);
    }
    // Degrees per second, less for turns below `slow` degrees.
    float slow, top;
    if (self->holding) {
        slow = 30.0f;
        top = 75.0f;
    } else {
        slow = 190.0f;
        top = 2.0f;
    }
    float rate, k;
    if ((mode != AVATAR_MODE_MOUNT || self->holding) && mode != AVATAR_MODE_ROPE && mode != AVATAR_MODE_ZIPLINE) {
        if (speed > 10.0f || size < slow || (self->flags & (kFollowRecenter | kFollowTurned))) {
            if (!(self->flags & kFollowRecenter)) {
                if (size < slow) {
                    k = size / slow;
                    rate = top * k;
                    if (rate > top) rate = top;
                } else {
                    rate = top;
                }
            } else {
                rate = 140.0f;
            }
        } else if (self->flags & kFollowHoldHeading) {
            rate = 0.0f;
        } else {
            rate = top;
        }
    } else {
        if (self->flags & kFollowTurned) {
            rate = 0.0f;
        } else if ((size < 90.0f || (self->flags & kFollowRecenter)) && mode != AVATAR_MODE_ROPE && mode != AVATAR_MODE_ZIPLINE) {
            if (mode != AVATAR_MODE_ROPE) {
                k = size * (1.0f / 90.0f);
                if (!(k >= 0.2f)) k = 0.2f;
            } else {
                k = 2.0f;
            }
            rate = top * k * k;
            if (rate > 160.0f) rate = 160.0f;
        } else if (self->flags & (kFollowPushed | kFollowDetour | kFollowDetourDone)) {
            rate = 45.0f;
        } else {
            rate = 160.0f;
        }
    }
    if (rate != 0.0f) {
        float step = rate * dt;
        if (size > step) {
            if (turn > 0.0f) *heading = yaw - step;
            else *heading = yaw + step;
        } else {
            *heading = targetHeading;
        }
    } else {
        self->turn = 0.0f;
        *heading = self->angles.y;
    }
}

// Computes the place of the camera: `distance` (negative) behind the focus and `height` above it, or 0.8 above it when the camera
// is near. Unless `plain` is set, FollowCamera__ApplyStick adds the turn by the stick.
extern "C" void FollowCamera__ComputeGoal(FollowCamera* self, float distance, float heading, float height, Vec3f* focus, Vec3f* goal, float dt, int plain)
{
    Vec3f arm, turn, d;
    Mtx44 rot;
    float h;
    d = self->eye - *focus;
    if (!(LenSq(d) >= self->distance * self->distance * 0.7f)
        && !(self->flags & (kFollowRecenter | kFollowDetour | kFollowDetourDone | kFollowTurned))) {
        self->flags |= kFollowClose;
        h = 0.8f;
    } else {
        self->flags &= ~kFollowClose;
        h = height;
    }
    Vec3f& offset = self->offset;
    arm.Set(0.0f, h, distance);
    turn.Set(0.0f, Rad(heading + self->turn), 0.0f);
    SetEuler(rot, turn);
    *goal = rot.Transform(arm);
    *goal += *focus;
    float y = focus->y;
    // Both branches are the same in the original.
    if (plain) y = y + h + offset.y; else y = y + h + offset.y;
    goal->y = y;
    if (!plain) {
        FollowCamera__ApplyStick(self, focus, dt, goal);
        goal->x += self->offset.x;
        goal->z += offset.z;
    }
}

// Drops a breadcrumb at pos if it is at least 0.25 away from the last one.
extern "C" void FollowCamera__DropCrumb(FollowCamera* self, Vec3f* pos)
{
    if (self->crumbCursor == -1) {
        lbl_803C60B0[0].pos = *pos;
        lbl_803C60B0[0].used = 1;
        lbl_803C60B0[0].serial = self->crumbSerial;
        self->crumbCursor = 1;
        self->crumbSerial++;
        return;
    }
    int last = self->crumbCursor - 1;
    if (last < 0) last = kNumCrumbs - 1;
    Vec3f d = *pos;
    d = d - lbl_803C60B0[last].pos;
    if (LenSq(d) < 0.25f * 0.25f) return;
    lbl_803C60B0[self->crumbCursor].pos = *pos;
    lbl_803C60B0[self->crumbCursor].used = 1;
    lbl_803C60B0[self->crumbCursor].serial = self->crumbSerial;
    self->crumbSerial++;
    self->crumbCursor = (self->crumbCursor + 1) % kNumCrumbs;
}

// The newest breadcrumb and its index. Without one the index is -1 and the result the first place of the table.
extern "C" Vec3f* FollowCamera__GetNewestCrumb(FollowCamera* self, S32* index)
{
    *index = self->crumbCursor - 1;
    if (*index < 0) *index = kNumCrumbs - 1;
    if (!lbl_803C60B0[*index].used) {
        *index = -1;
        return &lbl_803C60B0[0].pos;
    }
    return &lbl_803C60B0[*index].pos;
}

// The breadcrumb before *index and its index. If *index is the oldest one, *before is -1 and the result is that of *index.
extern "C" Vec3f* FollowCamera__GetCrumbBefore(FollowCamera* self, S32* index, S32* before)
{
    *before = *index - 1;
    if (*before < 0) *before = kNumCrumbs - 1;
    if (*index == self->crumbCursor || !lbl_803C60B0[*before].used) {
        *before = -1;
        return &lbl_803C60B0[*index].pos;
    }
    return &lbl_803C60B0[*before].pos;
}

// Finds a breadcrumb for a detour of the camera from `to` to the target at `from`. Goes back from the newest one to the last that can
// be seen from `from`, at most 1.8 units away and not farther than the camera or its distance. If there is no free line from it to
// `to`, the first older one that has such a line is taken. Returns 1 and the place and index, 0 if there is none; then *out can be set
// all the same. During a detour it returns at once before it would go back beyond the breadcrumb in use.
extern "C" int FollowCamera__FindDetourCrumb(FollowCamera* self, Vec3f* from, Vec3f* to, Vec3f* out, S32* index)
{
    Vec3f first, pos, d, toEye;
    CQueryLine query;
    SightHit hit;
    Vec3f place;
    gCollision->pool.Rewind();
    query.Ignore(self->target);
    query.GetRay().SetMode(kRayNearest);
    S32 current, before;
    first = *FollowCamera__GetNewestCrumb(self, &current);
    if (current >= 0) {
        int blocked;
        toEye = self->eye - *from;
        int n = 0;
        while (n < kNumCrumbs - 1) {
            pos = *FollowCamera__GetCrumbBefore(self, &current, &before);
            if (before < 0) break;
            query.GetRay().SetSegment(*from, pos);
            blocked = Cast(query, hit);
            if (blocked && FollowCamera__IgnoresHit(self, hit.actor, &hit) == 1) blocked = 0;
            if (blocked) break;
            d = pos - *from;
            float distSq = LenSq(d);
            if (self->flags & kFollowDetour) {
                if (lbl_803C60B0[before].serial < lbl_803C60B0[self->crumb].serial) {
                    *out = lbl_803C60B0[current].pos;
                    *index = current;
                    return 1;
                }
            }
            if (distSq > 1.8f * 1.8f) break;
            if (distSq > LenSq(toEye)) break;
            if (distSq > self->distance * self->distance) break;
            current = before;
            n++;
        }
        place = lbl_803C60B0[current].pos;
        *out = place;
        *index = current;
        query.GetRay().SetSegment(place, *to);
        blocked = Cast(query, hit);
        if (blocked && FollowCamera__IgnoresHit(self, hit.actor, &hit) == 1) blocked = 0;
        if (!blocked) return 1;
        if (n >= kNumCrumbs - 1) return 0;
        do {
            pos = *FollowCamera__GetCrumbBefore(self, &current, &before);
            if (before < 0) break;
            query.GetRay().SetSegment(pos, *to);
            blocked = Cast(query, hit);
            if (blocked && FollowCamera__IgnoresHit(self, hit.actor, &hit) == 1) blocked = 0;
            if (!blocked) {
                *out = pos;
                *index = before;
                return 1;
            }
            current = before;
            n++;
        } while (n < kNumCrumbs - 1);
    }
    return 0;
}
