// FloatingBody, the physics of an actor on a river: finding the surface, gravity, buoyancy, flow, and contacts.
#define OWNS_800DA920
#include "game/functions.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/floating_body.h"
#include "game/level.h"
#include "game/query.h"
#include "game/world.h"
#include "math/geom.h"
#include "math/quat.h"

enum {
    kNoSurface = 0xFF,          // RayHit::surface: nothing was hit
    kRayModeNearest = 0x10      // the value of kRayNearest
};

// Results of FloatingBody::Touch, the flags of CProtagonist::Protagonist_v31.
extern "C" {
extern const S32 lbl_80407090;  // 4: not handled here, push the actor out as usual
extern const S32 lbl_80407098;  // 2: handled

void FloatingBody__Reset(FloatingBody* self);
void FloatingBody__EnableRiverLayers(FloatingBody* self);
void FloatingBody__RestoreLayers(FloatingBody* self);
void FloatingBody__SetSurfaceFrame(FloatingBody* self, Vec3f* up, Vec3f* forward);
RayHit* FloatingBody__FindSurface(FloatingBody* self);
void FloatingBody__Bounce(FloatingBody* self, Vec3f* point, Vec3f* normal, float depth);
}

FloatingBody::FloatingBody(CActor* a, AvatarFloatTuning* t) : tuning(t), actor(a) { FloatingBody__Reset(this); }

extern "C" {
// Resets the state.
void FloatingBody__Reset(FloatingBody* self)
{
    self->surface.SetIdentity();
    self->inWater = 1;
    self->riding = 0;
    self->submersion = 1.0f;
    self->weight = 1.0f;
    self->surfaceHitTime = 0.0f;
    self->torque.Zero();
    self->force.Zero();
    self->noSurface = 0;
}

// Before a search for the surface: switches from collision layer 0 to the layer of the tuning. hovering adds layer 3.
void FloatingBody__EnableRiverLayers(FloatingBody* self)
{
    if (self->tuning->CollisionLayer) {
        CCollisionMgr__SetLayer(gCollision, 0, 0);
        CCollisionMgr__SetLayer(gCollision, self->tuning->CollisionLayer, 1);
    }
    if (self->hovering) CCollisionMgr__SetLayer(gCollision, 3, 1);
}

// After the search: switches the layers back.
void FloatingBody__RestoreLayers(FloatingBody* self)
{
    if (self->hovering) CCollisionMgr__SetLayer(gCollision, 3, 0);
    if (self->tuning->CollisionLayer) {
        CCollisionMgr__SetLayer(gCollision, 0, 1);
        CCollisionMgr__SetLayer(gCollision, self->tuning->CollisionLayer, 0);
    }
}
}

static inline RayShape& Self(RayShape& ray) { return ray; }
static inline int Cast(CQueryLine& line, RayHit& hit) { return hit.Fill(line.GetRay(), gCollision->Find(&line)); }
static inline int CastSelf(CQueryLine& line, RayHit& hit) { return hit.Fill(Self(line.GetRay()), gCollision->Find(&line)); }

// Casts a line against the layers of the river; 0 if it hits nothing.
extern "C" int FloatingBody__CastLine(FloatingBody* self, RayHit* hit, CQueryLine* line)
{
    FloatingBody__EnableRiverLayers(self);
    int found = CastSelf(*line, *hit);
    FloatingBody__RestoreLayers(self);
    return found;
}

// Start of a step: takes over the place and the velocity of the actor.
void FloatingBody::Start()
{
    position = actor->pos;
    matrix.Set(actor->rot);
    velocity = actor->vel;
    airTime = 0.0f;
    lastSubmersion = submersion;
}

static inline int IsLevel(const GameSetup* setup, int level) { return setup->level == level; }
static inline int IsHard(const AvatarFloatTuning* tuning)
{
    int hard = 1;
    if (tuning->HardSurface == 0) hard = 0;
    return hard;
}
static inline void SetRotation(Mtx33& rot, Mtx44 m) { rot.Set(m); }

// One step of the movement. Gravity, the flow and the member force change the velocity. The angular velocity changes by a
// torque that turns the actor upright on the surface, one that turns its z axis against the flow, and the member torque.
// The height above the surface gives the submersion for the next step. The color of the surface is the direction of the
// flow, its shade the speed.
void FloatingBody::Step(float dt)
{
    if (gCameraMgr->stack.CurrentId() == kPathCam) return;
    if (IsLevel(gWorld->setup, LEVEL_D_KRASHKOURSE) || IsLevel(gWorld->setup, LEVEL_D_KUALIFIER)) {
        if (!CWorld__IsAnyPlayerControlled(gWorld)) return;
    }
    if (Abs(dt) < 1e-7f) return;
    RayHit* hit = FloatingBody__FindSurface(this);
    Vec3f flowDir, forward, normal, point, flowForce;
    float flowSpeed;
    if (hit->surface != kNoSurface) {
        flowDir = hit->color;
        flowSpeed = hit->shade;
        normal = hit->normal;
        point = hit->pos;
        Vec3f flow = hit->color * (hit->shade - 1.0f);
        flowForce = flow - velocity;
        flowForce *= lastSubmersion * tuning->FlowForceScale;
        forward = flowDir;
        forward.Normalize();
        FloatingBody__SetSurfaceFrame(this, &normal, &forward);
    } else {
        normal.Set(0.0f, 1.0f, 0.0f);
        flowDir.Set(0.0f, 0.0f, 0.0f);
        flowSpeed = 0.0f;
        if (IsHard(tuning)) point.Set(X(position), Y(position), Z(position));
        else point.Set(position.x, kFloatMin, position.z);
        flowForce.x = 0.0f; flowForce.y = 0.0f; flowForce.z = 0.0f;
        forward.x = 0.0f; forward.y = 0.0f; forward.z = 0.0f;
        surface.SetIdentity();
    }

    Vec3f gravity(0.0f, -tuning->GravityStrength, 0.0f);
    if (inWater && !riding && hit->surface != kNoSurface) gravity = normal * -tuning->GravityStrength;
    gravity *= Min(1.0f - submersion, 1.0f);
    gravity *= weight;
    Vec3f drag = flowForce;
    Vec3f total = gravity + drag;
    total += surface.Transform(force);
    Vec3f acceleration = total * tuning->InverseAvatarMass;
    Vec3f change = acceleration * dt;
    actor->vel += change;
    actor->pos += actor->vel * dt;
    Vec3f& pos = actor->pos;
    pos += flowDir * flowSpeed * dt * lastSubmersion;

    Vec3f back = -flowDir;
    SetY(back, 0.0f);
    back.Normalize();
    Vec3f ownForward = matrix.Fwd();
    Vec3f ownUp = matrix.Up();
    Vec3f upTorque = Cross(ownUp, normal) * tuning->UpTorqueScale;
    Vec3f forwardTorque = Cross(ownForward, back) * tuning->ForwardTorqueScale;
    Vec3f sum = upTorque + forwardTorque + surface.Transform(torque);
    sum *= lastSubmersion;
    Vec3f spin = matrix.Transform(actor->angVel);
    spin *= tuning->AngularDampening;
    spin += sum * (1.0f / tuning->AngularInertia) * dt;
    Vec3f turn = spin * dt;
    float angle = turn.Length();
    if (!(Abs(angle) < 1e-7f)) {
        PORT_TEMP(Vec3f, axis)(turn * (1.0f / angle));
        PORT_TEMP0(Quat, q);
        Quat__FromAxisAngle(&axis, &q, angle);
        PORT_TEMP0(Mtx44, rotation);
        Quat__ToMatrix(&q, &rotation);
        Mtx33& rot = actor->rot;
        SetRotation(rot, matrix * rotation);
    }
    actor->angVel = matrix.ToLocal(spin);

    Vec3f ownLocal = surface.ToLocal(actor->pos);
    Vec3f pointLocal = surface.ToLocal(point);
    float height = ownLocal.y - pointLocal.y;
    if (!IsHard(tuning)) {
        float top = tuning->AvatarHeight;
        float above = tuning->AvatarWaterLineHeight + (height - tuning->WaterDepth);
        if (above < -0.0f) {
            float span = top - tuning->AvatarWaterLineHeight;
            submersion = (span - (span + above)) / span + 1.0f;
        } else
            submersion = (tuning->AvatarWaterLineHeight - above) / tuning->AvatarWaterLineHeight;
        if (submersion < 0.0f) submersion = 0.0f;
    } else {
        if (Y(actor->pos) - point.y > tuning->AvatarWaterLineHeight && height > tuning->AvatarWaterLineHeight) submersion = 0.0f;
        else {
            submersion = 1.0f;
            actor->pos.y = point.y;
        }
    }
    actor->Actor_v17();
}

// Sets the frame of the surface.
extern "C" void FloatingBody__SetSurfaceFrame(FloatingBody* self, Vec3f* up, Vec3f* forward)
{
    self->surface.SetIdentity();
    self->surface.SetRight(Cross(*up, *forward));
    self->surface.SetUp(*up);
    self->surface.SetFwd(*forward);
}

static inline void SetLine(RayShape& ray, const Vec3f& from, const Vec3f& to) { ray.Start() = from; ray.Dir() = to - from; }
static inline Vec3f& Pos(RayHit& hit) { return hit.pos; }
// Does not copy the entity and the contact.
static inline void CopyHit(RayHit& to, const RayHit& from)
{
    to.actor = from.actor;
    to.pos = from.pos;
    to.normal = from.normal;
    to.material = from.material;
    to.surface = from.surface;
    to.t = from.t;
    to.pair = from.pair;
    to.hasColor = from.hasColor;
    to.shade = from.shade;
    to.color = from.color;
}
static inline const RayHit& Nearer(const RayHit& a, const RayHit& b)
{
    if (a.surface == kNoSurface) return b;
    if (b.surface == kNoSurface) return a;
    if (a.t < b.t) return a;
    return b;
}

// Looks for the surface up to 16 units above and below the actor: along its own y axis, or along the world's if the
// surface is hard. Actors do not count. Returns surfaceHit with the nearer hit.
extern "C" RayHit* FloatingBody__FindSurface(FloatingBody* self)
{
    self->surfaceHitTime = gTime.time;
    Vec3f pos = self->actor->pos;
    gCollision->pool.Rewind();
    Vec3f offset(0.0f, 16.0f, 0.0f);
    if (!IsHard(self->tuning)) offset = offset * self->actor->rot;
    CQueryLine up;
    CQueryLine down;
    SetLine(up.ray, pos, pos + offset);
    SetLine(down.ray, pos, pos - offset);
    up.includeMask = kLayer80000000;
    down.includeMask = kLayer80000000;
    up.GetRay().SetMode(kRayModeNearest);
    down.GetRay().SetMode(kRayModeNearest);
    RayHit above;
    RayHit below;
    Pos(above).y = -10000.0f;
    above.surface = kNoSurface;
    Pos(below).y = -10000.0f;
    below.surface = kNoSurface;
    gCollision->pool.Rewind();
    int foundAbove = 0, foundBelow = 0;     // not read, but the code comes out right only with them
    if (!self->noSurface) {
        FloatingBody__EnableRiverLayers(self);
        foundAbove = Cast(up, above);
        foundBelow = Cast(down, below);
        FloatingBody__RestoreLayers(self);
    }
    if (above.actor) above.surface = kNoSurface;
    if (below.actor) below.surface = kNoSurface;
    CopyHit(self->surfaceHit, Nearer(above, below));
    return &self->surfaceHit;
}

// The actor touches something. Returns result flags for CProtagonist::Protagonist_v31.
int FloatingBody::Touch(CStageEntity* other, Contact* contact, int skip)
{
    if (skip) return lbl_80407090;
    PORT_TEMP0(Vec3f, point);
    PORT_TEMP0(Vec3f, normal);
    if (IsType(other, kClass_Simple)) {
        point = ((CActor*)other)->pos;
        normal = actor->pos - point;
        normal.Normalize();
    } else {
        if (!Contact__GetPlane(contact, &point, &normal)) return lbl_80407090;
    }
    PORT_TEMP0(F32, a);
    PORT_TEMP0(F32, b);
    Contact__GetDepths(contact, &point, &normal, &a, &b);
    FloatingBody__Bounce(this, &point, &normal, a - b);
    return lbl_80407098;
}

// Bounces off a plane: takes the part along the normal out of the velocity, gives back some of the lost speed
// (MomentumMaintainWeight), and moves the actor and its collision volumes out by the depth and 5 percent more, at least 0.001
// and at most 0.1 units.
extern "C" void FloatingBody__Bounce(FloatingBody* self, Vec3f* point, Vec3f* normal, float depth)
{
    float dot = Dot(*normal, self->actor->vel);
    Vec3f along = *normal * dot;
    float before = self->actor->vel.Length();
    self->actor->vel -= *normal * dot;
    Vec3f vel = self->actor->vel;
    float speed = (vel.Length() - before) * self->tuning->MomentumMaintainWeight + before;
    vel.Normalize();
    self->actor->vel = vel * speed;
    depth += Max(Min(depth * 0.05f, 0.1f), 0.001f);
    Vec3f push = *normal * depth;
    self->actor->pos += push;
    self->actor->Actor_v17();
    CollisionVolumeSet* volumes = ((CProtagonist*)(CActor*)self->actor)->Protagonist_v36();
    if (volumes) {
        for (U32 i = 0; i < (U32)volumes->count; i++) *volumes->volumes[i].box.pos += push;
    }
}
