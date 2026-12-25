// CRigidBody: the integration of its motion, the contacts it resolves, and its save record. Also the gravity of the level.
#include "game/functions.h"
#include "game/rigid_body.h"
#include "game/world.h"

#define SOURCE_FILE "c:/dev/Avalanche/Tak2_Gamelib/physics/RigidBody.cpp"

F32 gGravityStrength = 9.81f;
Vec3f gGravityDirection(0.0f, -1.0f, 0.0f);
Vec3f gGravity(0.0f, -9.81f, 0.0f);

static inline void SetFrame(ObbShape& box, Mtx33* rot, Vec3f* pos)
{
    box.rot = rot;
    box.pos = pos;
}

// Dropped by the linker of the original, which kept its constants. The code is a guess after the constructor below.
CRigidBody::CRigidBody() : CProtagonist(kClass_RigidBody[0])
{
    mass = 1.0f;
    invMass = 1.0f;
    inertia.SetIdentity();
    invInertia.SetIdentity();
    centerOffset.Zero();
    axes.SetIdentity();
    force.Zero();
    torque.Zero();
    force2.Zero();
    torque2.Zero();
    boxOffset.Zero();
    boxAxes.SetIdentity();
    boxPos = pos;
    boxRot = rot;
    SetFrame(box, &boxRot, &boxPos);
    forceAdded = 0;
    collision = this;
}

CRigidBody::CRigidBody(const TypeId& id) : CProtagonist(id)
{
    mass = 1.0f;
    invMass = 1.0f;
    inertia.SetIdentity();
    invInertia.SetIdentity();
    centerOffset.Zero();
    axes.SetIdentity();
    force.Zero();
    torque.Zero();
    force2.Zero();
    torque2.Zero();
    boxOffset.Zero();
    boxAxes.SetIdentity();
    boxPos = pos;
    boxRot = rot;
    SetFrame(box, &boxRot, &boxPos);
    forceAdded = 0;
    collision = this;
}

void CRigidBody::BeginStep() { startState = state; }

// Infinity or NaN.
static inline bool IsBad(float f) { return (*(int*)&f & 0x7F800000) == 0x7F800000; }
static inline bool IsBad(const Vec3f& v) { return IsBad(v.x) || IsBad(v.y) || IsBad(v.z); }
static inline bool IsBad(const Mtx33& a)
{
    return IsBad(a.m[0]) || IsBad(a.m[1]) || IsBad(a.m[2]) || IsBad(a.m[3]) || IsBad(a.m[4]) || IsBad(a.m[5])
        || IsBad(a.m[6]) || IsBad(a.m[7]) || IsBad(a.m[8]);
}

// Moves the body by dt from its start state, with the velocities at the middle of the step. The rotation follows Euler's
// equations in the frame of the principal axes. A result that is infinite or not a number is replaced, and the angular velocity is
// limited to 50 radians per second.
void CRigidBody::Move(F32 dt)
{
    float half = dt * 0.5f;
    Vec3f change, mid;
    change = (force + force2) * startState.orient * (half * invMass);
    mid = change + startState.vel;
    state.vel = change + mid;
    if (IsBad(state.vel)) {
        ZeroVec(state.vel);
        DebugPrintf("WARNING - %s(%d): CG Velocity is NaN\n", SOURCE_FILE, 115);
    }
    state.center = startState.center + mid * dt;
    if (IsBad(state.center)) {
        ZeroVec(state.center);
        DebugPrintf("WARNING - %s(%d): CG in World is NaN\n", SOURCE_FILE, 128);
    }

    mid.Set(-Y(startState.angVel) * Z(startState.angVel), X(startState.angVel) * Z(startState.angVel),
        X(startState.angVel) * Y(startState.angVel));
    change = (torque + torque2 - mid * inertia - Cross(startState.angVel, startState.angVel * inertia)) * invInertia;
    change = change * half;
    mid = change + startState.angVel;
    Vec3f angle = mid * dt;
    F32 sx, cx, sy, cy, sz, cz;
    Math__SinCos(this, angle.x, &sx, &cx);
    Math__SinCos(this, angle.y, &sy, &cy);
    Math__SinCos(this, angle.z, &sz, &cz);
    Mat33 turn;
    turn.m[0] = cy * cz - sx * sy * sz;
    turn.m[1] = cy * sz - sx * sy * cz;
    turn.m[2] = -cx * sy;
    turn.m[3] = -cx * sz;
    turn.m[4] = cx * cz;
    turn.m[5] = sx;
    turn.m[6] = sy * cz + sx * cy * sz;
    turn.m[7] = sy * sz - sx * cy * cz;
    turn.m[8] = cx * cy;
    state.orient = turn * startState.orient;
    if (IsBad(state.orient)) {
        state.orient.SetIdentity();
        DebugPrintf("WARNING - %s(%d): CG to World is NaN\n", SOURCE_FILE, 195);
    }

    mid = change + mid;
    state.angVel.Set(X(mid) * cy - Z(mid) * cx * sy, Z(mid) * sx + Y(mid), Z(mid) * cx * cy + X(mid) * sy);
    if (IsBad(state.angVel)) {
        ZeroVec(state.angVel);
        DebugPrintf("WARNING - %s(%d): Omega is NaN\n", SOURCE_FILE, 220);
    } else {
        float speedSq = LenSq(state.angVel);
        if (speedSq > 2500.0f) state.angVel = state.angVel * (50.0f / sqrtf(speedSq));
    }
    CRigidBody__ActorFromState(this);
    step = dt;
}

void CRigidBody::EndStep(F32 dt)
{
    force.Zero();
    torque.Zero();
    force2.Zero();
    torque2.Zero();
    forceAdded = 0;
    energyLoss = 0.0f;
}

// d = transposed axes of the body * b
static inline void SetInverseAxesTimes(Mtx33& d, const CRigidBody* self, const Mtx33& b)
{
    d.m[0] = self->axes.m[0] * b.m[0] + self->axes.m[3] * b.m[3] + self->axes.m[6] * b.m[6];
    d.m[1] = self->axes.m[0] * b.m[1] + self->axes.m[3] * b.m[4] + self->axes.m[6] * b.m[7];
    d.m[2] = self->axes.m[0] * b.m[2] + self->axes.m[3] * b.m[5] + self->axes.m[6] * b.m[8];
    d.m[3] = self->axes.m[1] * b.m[0] + self->axes.m[4] * b.m[3] + self->axes.m[7] * b.m[6];
    d.m[4] = self->axes.m[1] * b.m[1] + self->axes.m[4] * b.m[4] + self->axes.m[7] * b.m[7];
    d.m[5] = self->axes.m[1] * b.m[2] + self->axes.m[4] * b.m[5] + self->axes.m[7] * b.m[8];
    d.m[6] = self->axes.m[2] * b.m[0] + self->axes.m[5] * b.m[3] + self->axes.m[8] * b.m[6];
    d.m[7] = self->axes.m[2] * b.m[1] + self->axes.m[5] * b.m[4] + self->axes.m[8] * b.m[7];
    d.m[8] = self->axes.m[2] * b.m[2] + self->axes.m[5] * b.m[5] + self->axes.m[8] * b.m[8];
}

// Makes the orientation a rotation again after the movement.
void CRigidBody::PostUpdate()
{
    Matrix3__Orthonormalize(&state.orient);
    SetInverseAxesTimes(rot, this, state.orient);
    CActor::PostUpdate();
}

// The state and the frame of the box from the place and the velocities of the actor: the reverse of CRigidBody__ActorFromState.
void CRigidBody::OnMoved()
{
    state.center = pos + centerOffset * rot;
    state.orient = axes * rot;
    state.vel = vel + Cross(angVel, centerOffset) * rot;
    state.angVel = axes * angVel;
    boxPos = pos + boxOffset * rot;
    boxRot = boxAxes * rot;
}

// The place and the velocities of the actor and the frame of the box from the state.
extern "C" void CRigidBody__ActorFromState(CRigidBody* self)
{
    SetInverseAxesTimes(self->rot, self, self->state.orient);
    self->pos = self->state.center - self->centerOffset * self->rot;
    self->angVel = self->state.angVel * self->axes;
    self->vel = self->state.vel - Cross(self->angVel, self->centerOffset) * self->rot;
    self->boxPos = self->pos + self->boxOffset * self->rot;
    self->boxRot = self->boxAxes * self->rot;
}

// World to object space.
Vec3f CRigidBody::WorldToLocalPoint(const Vec3f& point) { return rot * (point - pos); }

// Object to world space.
Vec3f CRigidBody::LocalToWorldPoint(const Vec3f& point) { return pos + point * rot; }

// Velocity of the body at a world point.
Vec3f CRigidBody::GetPointVelocity(const Vec3f& point)
{
    return state.vel + Cross(state.center - point, state.angVel * state.orient);
}

// Directions: world to object space, and back.
Vec3f CRigidBody::WorldToLocalDir(const Vec3f& dir) { return rot * dir; }
Vec3f CRigidBody::LocalToWorldDir(const Vec3f& dir) { return dir * rot; }

// Contact of two rigid bodies: moves them apart along the normal and changes the velocities of both.
int CRigidBody::ResolveContactForBoth(CActor* other, Contact* contact, U32* mine, U32* theirs)
{
    if (!IsType(other, kClass_RigidBody)) return 0;
    Vec3f point;
    Vec3f normal;
    if (!Contact__GetPlane(contact, &point, &normal)) {
        *theirs = *mine = kContactIgnored;
        return 1;
    }
    float back;
    float front;
    Contact__GetDepths(contact, &point, &normal, &back, &front);
    CRigidBody* a = (CRigidBody*)(CStageEntity*)contact->a;
    CRigidBody* b = (CRigidBody*)(CStageEntity*)contact->b;
    a->Translate(normal * back);
    b->Translate(normal * -front);
    a->ApplyEnergyLoss();
    b->ApplyEnergyLoss();
    RigidBodyInterface& first = *a;
    RigidBodyInterface__CollideBodies(&first, b, point, normal);
    *theirs = *mine = kContactMoved;
    return 1;
}

// Makes a surface type of the level geometry the current one, under a new part number. 0xFF is not below 0, so the default
// type is never used here.
static inline void NextPart(SurfaceMap* map)
{
    if (map->last <= 0x7FFFFFFE) map->last = map->last + 1;
    else {
        map->last = 0;
        map->ordered = 0;
    }
    if (map->first <= 0x7FFFFFFE) map->first = map->first + 1;
    else {
        map->first = 0;
        map->ordered = 1;
    }
    map->newestPart = map->last;
}
static inline void SetCurrentSurface(SurfaceMap* map, int surface)
{
    NextPart(map);
    if (surface >= 0) map->table[map->newestPart & 63] = surface;
    else map->table[map->newestPart & 63] = map->defaultSurface;
    map->SetCurrentPart(map->GetNewestPart());
}

static inline TerrainTriangle* TouchedTriangle(const MeshFaces& touching, int i)
{
    if (!touching.faces || i >= touching.faces->count) return 0;
    return touching.faces->data[i].triangle;
}

// IsType with a loop of one pass: CRigidBody::ResolveContact has other registers without it.
static inline int IsClass(const CStageEntity* entity, U32 value, U32 mask)
{
    do {
        return (entity->type.value & mask) == value;
    } while (0);
}

// Contact with a juggernaut or with the level: moves the body out of the other, which stays where it is, and changes its velocity.
// Contacts with other protagonists are ignored.
int CRigidBody::ResolveContact(CActor* other, Contact* contact, int otherMoved)
{
    ActorInterface* surface;
    if (IsType(other, kClass_Protagonist)) {
        int hint = ((CProtagonist*)other)->GetPushHint(this);
        if (hint & kHintImpotent) return kContactIgnored;
        if (!(hint & kHintJuggernaut)) return kContactIgnored;
        surface = other->collision;
    } else {
        surface = gSurfaceMap;
        CollisionPair* pair = contact->touches->pair;
        if (pair->kind == kPairObbMesh) {
            TerrainTriangle* triangle = TouchedTriangle(((ObbMeshPair*)pair)->touching, 0);
            if (triangle) SetCurrentSurface(gSurfaceMap, triangle->surface);
        } else if (pair->kind == kPairObbObb) {
            if (IsClass(other, kClass_Static[0].value, kClass_Static[0].mask))
                SetCurrentSurface(gSurfaceMap, ((StaticBox*)(ObbShape*)((ObbObbPair*)pair)->b)->surface);
        }
    }
    Vec3f point;
    Vec3f normal;
    if (!Contact__GetPlane(contact, &point, &normal)) return kContactIgnored;
    float back;
    float front;
    Contact__GetDepths(contact, &point, &normal, &back, &front);
    back += front;
    if (this == contact->b) Negate(normal);
    Translate(normal * back);
    ApplyEnergyLoss();
    RigidBodyInterface& self = *this;
    RigidBodyInterface__CollideWithFixed(&self, surface, point, normal);
    return kContactMoved;
}

// Moves the body without a change of velocity, and notes the potential energy that it gets by that.
int CRigidBody::Translate(const Vec3f& d)
{
    state.center += d;
    pos += d;
    boxPos += d;
    CollisionVolumeSet* set = Volumes();
    if (set) {
        for (unsigned i = 0; i < set->count; i++) *set->volumes[i].box.pos += d;
    }
    energyLoss += -mass * gGravityStrength * Dot(d, gGravityDirection);
    return 1;
}

void CRigidBody::ApplyEnergyLoss()
{
    if (CRigidBody__RemoveEnergy(this, state.vel, state.angVel)) {
        angVel = state.angVel * axes;
        vel = state.vel - Cross(angVel, centerOffset) * rot;
    }
}

// Takes energyLoss out of the velocities: first out of the part along gravity, the rest out of the whole motion. 0 if they
// did not change, also after a step below 0.01 s.
extern "C" int CRigidBody__RemoveEnergy(CRigidBody* self, Vec3f& vel, Vec3f& angVel)
{
    if (self->step < 0.01f) {
        self->energyLoss = 0.0f;
        return 0;
    }
    if (!(self->energyLoss > 0.0f)) {
        self->energyLoss = 0.0f;
        return 0;
    }
    float energy;
    float fall = Dot(vel, gGravityDirection);
    if (fall > 0.0f) {
        energy = 0.5f * self->mass * fall * fall;
        if (!(energy < self->energyLoss)) {
            vel -= gGravityDirection * (fall - sqrtf(2.0f * (energy - self->energyLoss) / self->mass));
            self->energyLoss = 0.0f;
            return 1;
        }
        vel -= gGravityDirection * fall;
        self->energyLoss -= energy;
    }
    energy = 0.5f * (self->mass * Dot(vel, vel) + Dot(angVel, angVel * self->inertia));
    if (!(energy < self->energyLoss)) {
        float k = sqrtf((energy - self->energyLoss) / energy);
        vel *= k;
        angVel *= k;
    } else {
        ZeroVec(vel);
        ZeroVec(angVel);
    }
    self->energyLoss = 0.0f;
    return 1;
}

void CRigidBody::GetState(F32* mass, Mat33* inertia, Vec3f* center, Mat33* orient, Vec3f* vel, Vec3f* angVel)
{
    *mass = this->mass;
    *inertia = this->inertia;
    *center = state.center;
    *orient = state.orient;
    *vel = state.vel;
    *angVel = state.angVel;
}

// The velocities of the centre of mass, in world and in body space; those of the actor follow.
void CRigidBody::SetVelocity(const Vec3f& vel, const Vec3f& angVel)
{
    state.vel = vel;
    state.angVel = angVel;
    this->angVel = state.angVel * axes;
    this->vel = state.vel - Cross(this->angVel, centerOffset) * rot;
}

extern "C" {
// Sine and cosine by the first terms of their series, for -pi / 4 to pi / 4.
void Math__SinCosTaylor(void* self, float x, F32* s, F32* c)
{
    float sq = x * x;
    *s = ((sq * 0.00833333f + -0.166667f) * sq + 1.0f) * x;
    *c = (sq * 0.0416667f + -0.5f) * sq + 1.0f;
}

// Sine and cosine of an angle; one beyond 20 counts as 0. The results are only right up to 2.35619 (135 degrees) from 0: beyond that
// the original turns by 2 pi where its signs need pi. The only caller passes the turn of one step of a body.
void Math__SinCos(void* self, float angle, F32* s, F32* c)
{
    float a = angle;
    if (a > 20.0f || a < -20.0f) a = 0.0f;
    while (a > kPI) a -= kTwoPI;
    while (a <= -kTwoPI) a += kTwoPI;
    float t;
    float u;
    if (a < -2.35619f) {
        Math__SinCosTaylor(self, a + kTwoPI, &t, &u);
        *s = -t;
        *c = -u;
    } else if (a < -0.785398f) {
        Math__SinCosTaylor(self, a + 1.570796f, &t, &u);
        *s = -u;
        *c = t;
    } else if (a <= 0.785398f) {
        Math__SinCosTaylor(self, a, s, c);
    } else if (a < 2.35619f) {
        Math__SinCosTaylor(self, a - 1.570796f, &t, &u);
        *s = u;
        *c = -t;
    } else {
        Math__SinCosTaylor(self, a - kTwoPI, &t, &u);
        *s = -t;
        *c = -u;
    }
}

void Physics__SetGravity(Vec3f gravity)
{
    float strength = gravity.Length();
    float k = 1.0f / strength;
    gGravityStrength = strength;
    gGravityDirection = gravity * k;
    gGravity = gGravityDirection * strength;
}

}

const char* CRigidBody::GetTypeName() { return "RigidBody"; }

// What a rigid body adds to the save record of an actor.
struct RigidBodyRecord {
    F32 mass;
    F32 invMass;
    F32 energyLoss;
    Vec3f centerOffset;     // 0x0C
    Vec3f center;
    Vec3f vel;
    Vec3f angVel;
    Vec3f boxPos;
    Vec3f boxOffset;
    Vec3f force;
    Vec3f torque;
    Vec3f force2;
    Vec3f torque2;
    Mat33 inertia;          // 0x84
    Mat33 invInertia;
    Mat33 axes;
    Mat33 orient;
    Mat33 boxRot;
    Mat33 boxAxes;
    S32 forceAdded;         // 0x15C
};
SIZE_CHECK(RigidBodyRecord, 0x160);

extern "C" int CRigidBody__GetRecordSize(void* self) { return sizeof(RigidBodyRecord); }

static inline void SaveBody(const CRigidBody* self, RigidBodyRecord* r)
{
    r->mass = self->mass;
    r->invMass = self->invMass;
    r->energyLoss = self->energyLoss;
    r->centerOffset = self->centerOffset;
    r->center = self->state.center;
    r->vel = self->state.vel;
    r->angVel = self->state.angVel;
    r->boxPos = self->boxPos;
    r->boxOffset = self->boxOffset;
    r->force = self->force;
    r->torque = self->torque;
    r->force2 = self->force2;
    r->torque2 = self->torque2;
    r->inertia = self->inertia;
    r->invInertia = self->invInertia;
    r->axes = self->axes;
    r->orient = self->state.orient;
    r->boxRot = self->boxRot;
    r->boxAxes = self->boxAxes;
    r->forceAdded = self->forceAdded;
}
static inline void RestoreBody(CRigidBody* self, const RigidBodyRecord* r)
{
    self->mass = r->mass;
    self->invMass = r->invMass;
    self->energyLoss = r->energyLoss;
    self->centerOffset = r->centerOffset;
    self->state.center = r->center;
    self->state.vel = r->vel;
    self->state.angVel = r->angVel;
    self->boxPos = r->boxPos;
    self->boxOffset = r->boxOffset;
    self->force = r->force;
    self->torque = r->torque;
    self->force2 = r->force2;
    self->torque2 = r->torque2;
    self->inertia = r->inertia;
    self->invInertia = r->invInertia;
    self->axes = r->axes;
    self->state.orient = r->orient;
    self->boxRot = r->boxRot;
    self->boxAxes = r->boxAxes;
    self->forceAdded = r->forceAdded;
}

int CRigidBody::GetSaveSize() { return CRigidBody__GetRecordSize(this) + CProtagonist::GetSaveSize(); }

int CRigidBody::SaveRestore(void* record, int save)
{
    record = (char*)record + CProtagonist::SaveRestore(record, save);
    if (save) SaveBody(this, (RigidBodyRecord*)record);
    else RestoreBody(this, (const RigidBodyRecord*)record);
    return CRigidBody::GetSaveSize();
}
