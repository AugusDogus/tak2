// A wheel of the catapult: its emitters, the probe for the ground, the load of the suspension and the frame of the contact.
#include "game/functions.h"
#include "game/effect.h"
#include "game/events.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/vehicle.h"
#include "game/wheel_surfaces.h"
#include "game/world.h"
#include "game/inline/helpers.h"

extern "C" {
int SpawnParticles_Wheel(const char* name, const Vec3f* pos, const Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int StartEmitter(U32 emitter) asm("Emitter__Activate");
int StopEmitter(U32 emitter) asm("Emitter__Deactivate");
int KillEmitter(U32 emitter) asm("ParticleEmitter__Kill");
}

#ifdef WHOLE_UNIT
// Nothing uses it; it may stand in one of the files before this one.
extern "C" const S32 lbl_80406460;
const S32 lbl_80406460 = -1;

// Bits of Wheel::state (kWheelInAir). Code in front of these definitions reads the variable.
extern "C" const U8 kWheelSlidingMask, kWheelMask_2, kWheelLoadedMask, kWheelNoSlipMask;
const U8 kWheelSlidingMask = 1;
const U8 kWheelMask_2 = 2;
const U8 kWheelLoadedMask = 4;
const U8 kWheelInAirMask = 8;
const U8 kWheelNoSlipMask = 0x10;
#endif

Wheel::~Wheel()
{
    if (track) delete track;
    if (groundEmitter) KillEmitter(groundEmitter);
    if (dirtDust) KillEmitter(dirtDust);
    if (grassSpray) KillEmitter(grassSpray);
}

extern "C" {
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
void Wheel__CreateGroundEmitter(Wheel* self, const char* name)
{
    self->groundEmitter = name ? SpawnParticles_Wheel(name, &self->hitPos, &self->body->vel, 0, 0, 0, 0, 0, -1) : 0;
}

void Wheel__CreateDustEmitter(Wheel* self, const char* name)
{
    self->dirtDust = name ? SpawnParticles_Wheel(name, &self->hitPos, &self->body->vel, 0, 0, 0, 0, 0, -1) : 0;
}

void Wheel__StartDust(Wheel* self)
{
    if (self->dirtDust && !Emitter__IsActive(self->dirtDust)) StartEmitter(self->dirtDust);
}

void Wheel__StopDust(Wheel* self)
{
    if (self->dirtDust && Emitter__IsActive(self->dirtDust)) StopEmitter(self->dirtDust);
}

void Wheel__CreateGrassEmitter(Wheel* self, const char* name)
{
    self->grassSpray = name ? SpawnParticles_Wheel(name, &self->hitPos, &self->body->vel, 0, 0, 0, 0, 0, -1) : 0;
}

void Wheel__StartGrass(Wheel* self)
{
    if (self->grassSpray && !Emitter__IsActive(self->grassSpray)) StartEmitter(self->grassSpray);
}

void Wheel__StopGrass(Wheel* self)
{
    if (self->grassSpray && Emitter__IsActive(self->grassSpray)) StopEmitter(self->grassSpray);
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constant. The code is a guess.
float Wheel__Dropped(Wheel* self) { return (self->travelTop + self->travelBottom) * 0.5f; }
#endif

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
    query.Ignore(self->body);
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
            self->hitGround = actor->collision;
            actor->deathEvents |= EVENT_TO_ACTORS;
        } else {
            self->hitActor = 0;
            self->hitGround = gSurfaceMap;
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
            self->gripLocal = self->ground->WorldToLocalPoint(self->grip);
        } else {
            self->grip = self->ground->LocalToWorldPoint(self->gripLocal);
        }
        self->hitVel = self->ground->GetPointVelocity(self->hitPos);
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
            WheelSurface* friction = WheelSurfaceRecord__Find(gWheelFriction, self->tread,
                                                              self->ground->GetSurfaceType(self->hitPos, -self->hitNormal, self->hitPart));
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
    if (self->ground) self->hitVel = self->ground->GetPointVelocity(self->hitPos);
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
