// CWeapon, the rigid body of a missile: box, mass and inertia, launch, lift and damping.
#define OWNS_80080204
#include "game/functions.h"
#include "game/missile.h"
#include "game/model.h"
#include "game/script.h"
#include "game/weapons.h"

extern "C" {
int PlaySound(const char* name, CActor* actor, int, float volume) asm("Sfx__Play3DDefault");
int CWeapon__GetRecordSize(CWeapon* self);
}

CWeapon::CWeapon(const TypeId& type) : CRigidBody(type)
{
    selectShape = 0;
    CWeapon::Setup(0, 0, 0);
}

static inline void SetBox(ObbShape& shape, const Aabb& box)
{
    shape.box.Set(box.lo, box.hi);
    shape.radius = shape.box.hi.Length();
    S32 unused[8];      // makes no code, but the original has a copy of the shape on the stack here
}
static inline void SetBoxFrame(CWeapon* self, const Vec3f& offset, const Mat33& axes)
{
    self->boxOffset = offset;
    self->boxAxes = axes;
    self->Actor_v17();
}
static inline void SetMassFrame(CWeapon* self, const Vec3f& offset, const Mat33& axes)
{
    self->centerOffset = offset;
    self->axes = axes;
    self->Actor_v17();
}
// Lower corner first: the order of the operands decides the registers.
static inline Vec3f Extent(const Vec3f& lo, const Vec3f& hi) { return Vec3f(hi.x - lo.x, hi.y - lo.y, hi.z - lo.z); }

// Sets the model. With a body definition the box of the model, grown by the size of the weapon definition, becomes the collision box, and
// mass and inertia are those of a solid box. The mass is at least 0.7.
void CWeapon::Setup(ModelRef* model, const MissileBodyDef* body, Weapon* newWeapon)
{
    CProtagonist::Actor_v07(model);
    weapon = newWeapon;
    if (!body) return;
    Vec3f lo = ts->GetModel(0.0f)->box.lo;
    Vec3f hi = ts->GetModel(0.0f)->box.hi;
    Vec3f center = (lo + hi) * 0.5f;
    Aabb bounds;
    Vec3f half = (hi - lo) * 0.5f;
    half += newWeapon->def->size;
    bounds.hi = half;
    bounds.lo = -half;
    SetBox(box, bounds);
    Mat33 identity;
    identity.SetIdentity();
    SetBoxFrame(this, center, identity);
    SetMassFrame(this, center, identity);
    ObbShape* shape = (ObbShape*)ActorInterface_v14();
    Vec3f d = Extent(((ObbShape*)ActorInterface_v14())->box.lo, shape->box.hi);
    float m = body->density * d.x * d.y * d.z;
    if (!(m >= 0.7f)) m = 0.7f;
    mass = m;
    invMass = 1.0f / m;
    float ix = m * (d.y * d.y + d.z * d.z) * 0.083333336f;     // 1 / 12
    float iy = m * (d.x * d.x + d.z * d.z) * 0.083333336f;
    float iz = m * (d.x * d.x + d.y * d.y) * 0.083333336f;
    inertia.SetDiag(ix, iy, iz);
    invInertia.SetDiag(1.0f / ix, 1.0f / iy, 1.0f / iz);
    surfaceType = body->surface;
}

// Puts the body at a place with a velocity.
extern "C" void CWeapon__Launch(CWeapon* self, const Mtx33* rot, const Vec3f* pos, const Vec3f* vel, const Vec3f* angVel)
{
    self->rot.Assign(*rot);
    self->pos = *pos;
    self->vel = *vel;
    self->angVel = *angVel;
    self->Actor_v17();
    self->Actor_v20();
}

// Turn a vector from object space into body space and add it to the sums of the step.
static inline void AddLocalForce(CWeapon* self, const Vec3f& f) { self->force += self->axes * f; }
static inline void AddLocalTorque(CWeapon* self, const Vec3f& t) { self->torque += self->axes * t; }

// Start of a physics step: the gravity of the weapon definition and a damping of the rotation.
void CWeapon::Protagonist_v25(F32 dt)
{
    CRigidBody::Protagonist_v25(dt);
    WeaponDef* def = weapon->def;
    if (def && def->gravity != 0.0f) {
        Vec3f gravity(0.0f, def->gravity, 0.0f);
        AddLocalForce(this, rot * (gravity * mass));
    }
    Vec3f damping = angVel * -0.95f;
    AddLocalTorque(this, damping);
}

extern "C" void Actor__PlaySound3D(CActor* self, const char* sound, float volume) { PlaySound(sound, self, 0, volume); }

// Size of the part of the save record that CWeapon adds to the one of CRigidBody.
extern "C" int CWeapon__GetRecordSize(CWeapon* self) { return 16; }

int CWeapon::Actor_v22() { return CWeapon__GetRecordSize(this) + CRigidBody::Actor_v22(); }
