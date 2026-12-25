// A wheel of the catapult: its emitters, the probe for the ground, the load of the suspension and the frame of the contact.
#define OWNS_800E84FC
#include "game/functions.h"
#include "game/effect.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/vehicle.h"
#include "game/world.h"

// Wheel::state without the bits of the tyre force model.
enum {
    kWheelLoaded = 4,       // the hit point follows the ground
    kWheelInAir = 8         // the tyre carries nothing; with kWheelLoaded the ground is in reach
};

extern "C" {
int SpawnParticles(const char* name, const Vec3f* pos, const Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int IsEmitting(U32 emitter) asm("Emitter__IsActive");
int StartEmitter(U32 emitter) asm("Emitter__Activate");
int StopEmitter(U32 emitter) asm("Emitter__Deactivate");
int KillEmitter(U32 emitter) asm("ParticleEmitter__Kill");
WheelSurface* FindFriction(WheelSurfaceRecord* record, int tread, int surface) asm("WheelSurfaceRecord__Find");
}

static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }
// CQuery::Ignore with the first two stores in the other order, which this file needs.
static inline void Ignore(CQuery& query, CActor* actor)
{
    query.FreeIgnored();
    if (query.ownShape) {
        query.selectShape = 0;
        query.ignoreActor = actor;
    }
    if (!actor) {
        query.ignored = 0;
        query.ownsIgnored = 0;
    } else {
        query.ignored = CQuery::MakeIgnoreList(gCollisionInner, actor, 0);
        MarkPool* pool = gCollisionInner;
        query.ownsIgnored = 1;
        query.mark.Set(pool);
    }
}

extern "C" {
// Destructor.
void Wheel__dtor(Wheel* self, int flags)
{
    if (self->track) delete self->track;
    if (self->dust) KillEmitter(self->dust);
    if (self->unk_234) KillEmitter(self->unk_234);
    if (self->unk_238) KillEmitter(self->unk_238);
    if (flags & 1) operator delete(self);
}

// Drops the references to an actor that goes away.
void Wheel__ForgetActor(Wheel* self, CActor* actor)
{
    if (actor == self->hitActor) {
        self->hitGround = 0;
        self->hitActor = 0;
        self->hitPart = -1;
    }
    if (actor == self->groundActor) {
        self->ground = 0;
        self->groundActor = 0;
    }
}

// The three functions with a name create an emitter at the contact point with the velocity of the body; name 0: none. The catapult
// passes 0 to the first, "CatWheelDust" to the second (used on dirt) and "EMITTER_WHEEL_ON_GRASS" to the third (grass, snow, ice).
void fn_800EA434(Wheel* self, const char* name)
{
    self->dust = name ? SpawnParticles(name, &self->hitPos, &self->body->vel, 0, 0, 0, 0, 0, -1) : 0;
}

void Wheel__CreateDustEmitter(Wheel* self, const char* name)
{
    self->unk_234 = name ? SpawnParticles(name, &self->hitPos, &self->body->vel, 0, 0, 0, 0, 0, -1) : 0;
}

void Wheel__StartDust(Wheel* self)
{
    if (self->unk_234 && !IsEmitting(self->unk_234)) StartEmitter(self->unk_234);
}

void Wheel__StopDust(Wheel* self)
{
    if (self->unk_234 && IsEmitting(self->unk_234)) StopEmitter(self->unk_234);
}

void Wheel__CreateGrassEmitter(Wheel* self, const char* name)
{
    self->unk_238 = name ? SpawnParticles(name, &self->hitPos, &self->body->vel, 0, 0, 0, 0, 0, -1) : 0;
}

void Wheel__StartGrass(Wheel* self)
{
    if (self->unk_238 && !IsEmitting(self->unk_238)) StartEmitter(self->unk_238);
}

void Wheel__StopGrass(Wheel* self)
{
    if (self->unk_238 && IsEmitting(self->unk_238)) StopEmitter(self->unk_238);
}

// Casts the suspension axis from its top to its lowest point and keeps the nearest hit, or that lowest point. Returns whether
// something was hit; pickups do not count.
int Wheel__ProbeGround(Wheel* self)
{
    self->worldMount = self->body->pos + self->mount * self->body->rot;
    self->worldMountRot = self->mountRot * self->body->rot;
    Vec3f axis;
    axis = self->worldMountRot.Up();
    gCollision->pool.Rewind();
    CQueryLine query;
    query.GetRay().Set(self->worldMount, -axis);
    query.GetRay().t0 = -self->travelTop;
    query.GetRay().t1 = -self->travelBottom;
    query.GetRay().SetMode(kRayNearest);
    query.GetRay().SetSides(kRayHitFront);
    Ignore(query, self->body);
    RayHit hit;
    if (Cast(query, hit)) {
        self->length = Dot(axis, hit.pos - self->worldMount);
        self->localPos = self->body->rot * (hit.pos - self->body->pos);
        self->localNormal = self->body->rot * hit.normal;
        self->hitNormal = hit.normal;
        self->hitPos = hit.pos;
        CActor* actor = (CActor*)(CStageEntity*)hit.entity;
        if (IsType(actor, kClass_Protagonist)) {
            if (IsType(actor, kClass_Pickup)) {
                self->length = self->travelBottom;
                self->localNormal = self->mountRot.Up();
                self->localPos = self->localNormal * self->travelBottom + self->mount;
                self->hitPos = self->localPos * self->body->rot + self->body->pos;
                self->hitNormal = self->localNormal * self->body->rot;
                self->hitGround = 0;
                self->hitActor = 0;
                self->hitPart = -1;
                return 0;
            }
            self->hitActor = actor;
            self->hitGround = (ActorInterface*)(CollisionInterface*)actor->collision;
            actor->deathEvents |= 0x20000;
        } else {
            self->hitActor = 0;
            self->hitGround = gWorldObj410;
        }
        return 1;
    }
    self->length = self->travelBottom;
    self->localNormal = self->mountRot.Up();
    self->localPos = self->localNormal * self->travelBottom + self->mount;
    self->hitPos = self->localPos * self->body->rot + self->body->pos;
    self->hitNormal = self->localNormal * self->body->rot;
    self->hitGround = 0;
    self->hitActor = 0;
    self->hitPart = -1;
    return 0;
}

// Computes the load of the suspension from the last hit, chooses the state and looks up the friction. A tyre that was in the air or
// comes onto other ground takes hold at the hit point; else the grip point moves with the ground.
void Wheel__UpdateLoad(Wheel* self)
{
    if (self->hitGround) {
        if ((self->state & kWheelInAir) || self->ground != self->hitGround) {
            self->ground = self->hitGround;
            self->groundActor = self->hitActor;
            self->grip = self->hitPos;
            self->gripLocal = self->ground->ActorInterface_v06(self->grip);
        } else {
            self->grip = self->ground->ActorInterface_v07(self->gripLocal);
        }
        self->hitVel = self->ground->ActorInterface_v08(self->hitPos);
        CRigidBody* body = self->body;
        Vec3f slip = body->vel + Cross(body->angVel * body->rot, self->hitPos - body->pos) - self->hitVel;
        Vec3f axis;
        axis = self->worldMountRot.Up();
        float cosSq = Dot(axis, self->hitNormal);
        cosSq = cosSq * cosSq;
        SetY(self->stiffness, self->stiffnessProduct / sqrtf(self->stiffnessSqDiff * cosSq + self->suspStiffnessSq));
        SetY(self->damping, self->dampingProduct / sqrtf(self->dampingSqDiff * cosSq + self->suspDampingSq));
        self->load = Dot(self->hitNormal, self->hitPos - self->worldMount - axis * self->springRest) * Y(self->stiffness) -
                     Dot(self->hitNormal, slip) * Y(self->damping);
        self->gripLoad = Dot(self->hitNormal, self->grip - self->hitPos) * Y(self->stiffness) + self->load;
        if (self->gripLoad > 0.0f && self->load > 0.0f) {
            WheelSurface* friction = FindFriction(lbl_804050DC, self->tread,
                                                  self->ground->ActorInterface_v11(self->hitPos, -self->hitNormal, self->hitPart));
            if (friction) {
                self->friction.latStaticCOF = friction->latStaticCOF;
                self->friction.latDynamicCOF = friction->latDynamicCOF;
                self->friction.longStaticCOF = friction->longStaticCOF;
                self->friction.longDynamicCOF = friction->longDynamicCOF;
                self->friction.rollDamping = friction->rollDamping;
            }
            self->state = kWheelLoaded;
        } else {
            self->state = kWheelLoaded | kWheelInAir;
        }
    } else {
        self->state = kWheelInAir;
    }
    if (self->state & kWheelInAir) {
        self->spinning = 1;
        self->gripLoad = 0.0f;
        self->load = 0.0f;
        self->torque = 0.0f;
        self->spinDamping = self->internalDamping;
    } else {
        self->spinning = 0;
    }
    ZeroVec(self->force);
}

// Moves the mount and the hit point with the body. With the spring loaded the length changes so that the hit point stays in the
// plane of the ground.
void Wheel__UpdatePosition(Wheel* self)
{
    self->worldMount = self->body->pos + self->mount * self->body->rot;
    self->worldMountRot = self->mountRot * self->body->rot;
    if (self->state & kWheelLoaded) {
        Vec3f axis;
        axis = self->worldMountRot.Up();
        self->length = Dot(self->hitPos - self->worldMount, self->hitNormal) / Dot(axis, self->hitNormal);
    }
    Vec3f axis;
    axis = self->mountRot.Up();
    self->localPos = axis * self->length + self->mount;
    self->hitPos = self->localPos * self->body->rot + self->body->pos;
    if (self->ground) self->hitVel = self->ground->ActorInterface_v08(self->hitPos);
    else ZeroVec(self->hitVel);
}

// Computes the contact frame, and in it the slip, the offsets of grip and spring, and the stiffness and damping across and along.
void Wheel__UpdateContactFrame(Wheel* self)
{
    Vec3f normal = self->worldMountRot * self->hitNormal;
    Vec3f forward(0.0f, -normal.Ref().z, normal.Ref().y);
    NormFast(forward);
    self->contactRot.SetCols(Cross(normal, forward), normal, forward);
    CRigidBody* body = self->body;
    Vec3f& slip = self->slipVel;
    slip = self->mountRot * (body->rot * (body->vel - self->hitVel) + Cross(body->angVel, self->localPos)) * self->contactRot;
    self->rollSpeed = slip.z / self->radius;
    self->gripOffset = self->worldMountRot * (self->grip - self->hitPos) * self->contactRot;
    self->springOffset.Set(0.0f, self->length - self->springRest, 0.0f);
    self->springOffset = self->springOffset * self->contactRot;
    Vec3f& stiffness = self->stiffness;
    stiffness.x = self->stiffnessProduct / sqrtf(self->stiffnessSqDiff * self->contactRot.m[3] * self->contactRot.m[3] + self->suspStiffnessSq);
    stiffness.z = self->stiffnessProduct / sqrtf(self->stiffnessSqDiff * self->contactRot.m[5] * self->contactRot.m[5] + self->suspStiffnessSq);
    Vec3f& damping = self->damping;
    damping.x = self->dampingProduct / sqrtf(self->dampingSqDiff * self->contactRot.m[3] * self->contactRot.m[3] + self->suspDampingSq);
    damping.z = self->dampingProduct / sqrtf(self->dampingSqDiff * self->contactRot.m[5] * self->contactRot.m[5] + self->suspDampingSq);
}
}
