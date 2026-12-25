// CCatapult in motion: driving and firing, the forces of the wheels, the pose of the model, hits, sounds and the break-up.
#define OWNS_800E3E6C
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/weapons.h"
#include "game/world.h"

// Actions of the ControllerMap that the driver uses. The second one of a pair works with the shift key held.
enum CatapultAction {
    kActionForward = 0,
    kActionFire = 1,
    kActionReverse = 3,
    kActionForwardShift = 9,
    kActionFireShift = 10
};

// Script labels of the animations.
enum CatapultAnimation {
    kAnimWind = 0x200,
    kAnimFire = 0x300,
    kAnimFireBackwards = 0x600
};

// Weapon types that the catapult loads.
enum CatapultWeapon {
    kWeaponStone = 0x3D,
    kWeaponChaosStone = 0x4F,           // the two of the mini game Catapult Chaos
    kWeaponChaosStoneBackwards = 0x50
};

static const int kScriptPlaying = 1;    // ts_Actor::scriptFlags, an animation runs that must not be interrupted

// The definition of the stone, copied for the search of the aim.
struct AimWeaponDef : public ProjectileWeaponDef {
    AimWeaponDef(const ProjectileWeaponDef& def) asm("ProjectileWeaponDef__copy_ctor");
    virtual ~AimWeaponDef();            // 0x800805F0, the one of the base
};

extern "C" {
extern GP(char) gShadows;
extern Vec3f lbl_803BF794;              // place of the rider's origin in the catapult's frame, set on first use
extern const F32 kPi asm("lbl_80406F68");    // the code needs it const, math/geom.h has it as a variable
extern S32 lbl_80405BA8;                // not zero: it is set
extern S32 lbl_80407084;                // result of Protagonist_v31 for a contact that is ignored: 0

int SpawnEffect(const char* name, const Vec3f* pos, const Vec3f* up, int, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");

void CCatapult__ClearGround(CCatapult* self);
void CCatapult__AddGroundWheel(CCatapult* self, CActor* actor);
void CCatapult__UpdatePlatform(CCatapult* self);
void CCatapult__ApplyWheelForce(CCatapult* self, Wheel* wheel, float dt);
void CCatapult__SteerFrontWheels(CCatapult* self);
void CCatapult__ShowWeapon(CCatapult* self);
void CCatapult__LaunchWeapon(CCatapult* self);
int CCatapult__WindUp(CCatapult* self);
void CCatapult__Relax(CCatapult* self);
void CCatapult__UpdateAutomatic(CCatapult* self);
void CCatapult__UpdateSurfaces(CCatapult* self);
void CCatapult__EjectDriver(CCatapult* self);
void CCatapult__Break(CCatapult* self);
void CCatapult__SpawnPieces(CCatapult* self, float minFade, float maxFade, float minSpeed, float maxSpeed, float scale, float lift, Vec3f pos,
                 Vec3f vel, Mtx33 rot, const char* effect, const char* smoke);
}

static inline ControllerMap* Controls(const CCatapult* self) { return (ControllerMap*)(InputDevice*)self->pad; }
static inline int Released(const CCatapult* self, int action) { return ControllerMap__IsReleased(Controls(self), action, 0); }
static inline unsigned Held(const CCatapult* self, int action) { return ControllerMap__IsHeld((char*)Controls(self), action, 0); }
static inline int CurrentLevel(CWorld* world) { return world->setup->level; }
static inline CAvatar* Driver(const CCatapult* self)
{
    CAvatar* avatar = 0;
    if (self->avatarIndex <= 1) avatar = gWorld->GetPlayer(self->avatarIndex);
    return avatar;
}
static inline int CanPay(AvatarInventory* items, float cost) { return AvatarInventory__GetAmount(items, AVATAR_ITEM_JUJU) >= cost; }
// 0 with the arm relaxed, 1 with full tension.
static inline float Charge(const CCatapult* self) { return 1.0f - (self->tension - 0.25f) * 1.3333334f; }
static inline int TuningChanged(CatapultTuning& tuning)
{
    if (tuning.set) {
        tuning.set = 0;
        return 1;
    }
    return 0;
}
// amount 0 to 1
static inline void SetBrake(Wheel& wheel, float amount)
{
    if (amount < 0.0f) amount = 0.0f;
    if (amount > 1.0f) amount = 1.0f;
    wheel.staticBrakeTorque = amount * wheel.staticBrakeTorqueRange + wheel.minStaticBrakeTorque;
    wheel.dynamicBrakeTorque = wheel.dynamicBrakeRatio * wheel.staticBrakeTorque;
}
// The parts of a wheel go through its address, not through that of the catapult.
static inline U8 State(const Wheel& wheel) { return wheel.state; }
static inline int Surface(const Wheel& wheel) { return wheel.material; }
static inline CActor* Ground(const Wheel& wheel) { return (CActor*)(CStageEntity*)wheel.hitActor; }
static inline const Mat33& MountRotation(const Wheel& wheel) { return wheel.mountRot; }
static inline void* Dust(const Wheel& wheel) { return (void*)wheel.dust; }
static inline int IsAnimating(const CCatapult* self) { return self->ts->scriptFlags & kScriptPlaying; }
static inline void LoadWeapon(CCatapult* self, int type)
{
    WeaponInventory__Add((char*)&self->weapons, type);
    WeaponInventory__Select(&self->weapons, type);
}
static inline Weapon* CurrentWeapon(CCatapult* self) { return (Weapon*)WeaponInventory__GetCurrent((char*)&self->weapons, 0); }

// One frame: tension display, driving with the pad of the driver, firing, brakes, sounds. Juju makes the engine and the
// shot stronger while the driver has enough of it.
void CCatapult::Actor_v14()
{
    if (automatic) CCatapult__UpdateAutomatic(this);
    float charge = (tension - 0.25f) * 1.3333334f;
    charge = 1.0f - charge;
    charge *= 0.5f;
    if (avatarIndex <= 1 && CurrentLevel(gWorld) != LEVEL_D_PULT)
        CatapultBar__Update(charge, gWorld->GetPlayer(avatarIndex)->playerIndex, 0.0f, 0.0f);
    float dt = gTime.dt;
    if (TuningChanged(tuning)) CCatapult__ApplyTuning(this);
    float drive = 0.0f;
    if (!gTime.mode && hasPad) {
        if (Released(this, kActionFire) || Released(this, kActionFireShift)) fireWanted = 1;
    }
    if (hasPad && CWorld__IsAnyPlayerControlled(gWorld)) {
        steering = -Controls(this)->stickX;
        if (unk_2B50 >= -0.6f) {
            drive = Held(this, kActionForward);
            if (drive == 0.0f) drive = Held(this, kActionForwardShift);
        }
        if (unk_2B50 <= 0.6f && drive == 0.0f) drive = Held(this, kActionReverse) * -0.8f;
        unk_2B50 = 0.0f;
        if (gTime.mode && hasPad && !unk_2B54) {
            if (!IsAnimating(this)) {
                if (Released(this, kActionFire) || Released(this, kActionFireShift) || fireWanted) {
                    fireWanted = 0;
                    CAvatar* driver = Driver(this);
                    float cost = tuning.jujuFireCost * Charge(this);
                    if (driver && AvatarInventory__WantsPower(driver->inventory) && CanPay(driver->inventory, cost) &&
                        CurrentLevel(gWorld) != LEVEL_D_PULT) {
                        AvatarInventory__PayJuju(driver->inventory, 0, cost);
                        jujuShot = 1;
                    } else {
                        jujuShot = 0;
                    }
                    float stickY = Controls(this)->stickY;
                    if (CurrentLevel(gWorld) == LEVEL_D_PULT && stickY < -0.5f) {
                        fireBackwards = 1;
                        LoadWeapon(this, kWeaponChaosStoneBackwards);
                        CActor__StartAnimation(this, kAnimFireBackwards, 0, 0, 0);
                    } else {
                        fireBackwards = 0;
                        if (CurrentLevel(gWorld) == LEVEL_D_PULT) LoadWeapon(this, kWeaponChaosStone);
                        else LoadWeapon(this, kWeaponStone);
                        CActor__StartAnimation(this, kAnimFire, 0, 0, 0);
                    }
                } else if (Held(this, kActionFire) || Held(this, kActionFireShift)) {
                    fireWanted = 0;
                    CActor__StartAnimation(this, kAnimWind, 0, 0, 0);
                    CCatapult__WindUp(this);
                }
            } else {
                int label = ts->threads[TS_THREAD_ANIM]->label;
                if (label == kAnimFire || label == kAnimFireBackwards) CCatapult__Relax(this);
            }
        }
    } else {
        steering = 0.0f;
        drive = 0.0f;
    }
    CAvatar* driver = Driver(this);
    if (drive > 0.0f && driver && AvatarInventory__WantsPower(driver->inventory) && CanPay(driver->inventory, tuning.jujuMoveCost)) {
        AvatarInventory__PayJuju(driver->inventory, 0, tuning.jujuMoveCost);
        engineTorque = drive * tuning.maxJujuEngineTorque;
    } else {
        engineTorque = drive * tuning.maxEngineTorque;
    }
    if (drive == 0.0f && LenSq(vel) < 1.0f) {
        if (steering == 0.0f) {
            for (int i = 0; i <= 1; i++)
                for (int j = 0; j <= 1; j++) SetBrake(axles[i].side[j].wheel, 1.0f);
        } else {
            // It turns on the spot.
            float k = dt * 300000.0f;
            turnTorque.Set(0.0f, steering * k, 0.0f);
        }
    } else {
        for (int i = 0; i <= 1; i++)
            for (int j = 0; j <= 1; j++) SetBrake(axles[i].side[j].wheel, 0.0f);
    }
    tilt += dt * tiltSpeed;
    if (tilt > 0.0f) {
        tilt = 0.0f;
        tiltSpeed = -1.0f;
    }
    float lowest = -Rad(180.0f);
    if (tilt < lowest) {
        tilt = lowest;
        tiltSpeed = 1.0f;
    }
    unk_2904 -= dt;
    CCatapult__UpdateSurfaces(this);
}

// The sums of CRigidBody are kept in the frame of its principal axes, the arguments are in world axes relative to the body.
static inline void AddTo(Vec3f& sum, const Vec3f& v) { sum += v.Ref(); }
static inline void ApplyForce(CCatapult* self, const Vec3f& f, const Vec3f& at)
{
    Vec3f bodyForce = self->axes * f;
    AddTo(self->force, bodyForce);
    self->torque += Cross(self->axes * (at - self->centerOffset), bodyForce);
}
static inline void ApplyForce(CCatapult* self, const Vec3f& f) { self->force += self->axes * f; }
static inline void ApplyTorque(CCatapult* self, const Vec3f& t) { self->torque += self->axes * t; }

// Sums up the forces of a step. An automatic catapult stands still: it only turns, damped, and is held on the ground.
void CCatapult::Protagonist_v25(F32 dt)
{
    CRigidBody::Protagonist_v25(dt);
    if (automatic) {
        CQueryXZ query;
        query.includeMask = kLayerC0000000;
        const Vec3f& from = Pos();
        query.Above(from, 0.25f);
        if (CastQuery(&query)) startState.center.y = query.end.y;
        float damping = gTime.dt * -150000.0f;
        SetY(turnTorque, Y(turnTorque) + CRigidBody::state.angVel.y * damping);
        if (Abs(Y(turnTorque)) > 1.0f) ApplyTorque(this, turnTorque);
        SetY(turnTorque, 0.0f);
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                Wheel__UpdateLoad(&axles[i].side[j].wheel);
                CCatapult__ApplyWheelForce(this, &axles[i].side[j].wheel, 0.0f);
            }
        }
        return;
    }
    int i, j;
    int anyOnGround = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            Wheel__UpdateLoad(&axles[i].side[j].wheel);
            if (!(lbl_80406467 & State(axles[i].side[j].wheel))) anyOnGround = 1;
        }
    }
    if (Y(turnTorque) != 0.0f) {
        ApplyTorque(this, turnTorque);
        SetY(turnTorque, 0.0f);
    }
    if (!anyOnGround && hasPad && CWorld__IsAnyPlayerControlled(gWorld) && clock > tuning.aeroControlDelay) {
        // In the air the stick pitches it.
        if (Controls(this)->stickY != 0.0f) {
            float push = gTime.dt * 50000.0f;
            Vec3f pitch(Controls(this)->stickY * push, 0.0f, 0.0f);
            ApplyTorque(this, pitch);
        }
    }
    ApplyForce(this, rot * (lbl_803D3C4C * mass));
    if (X(hitForce) != 0.0f) {
        ApplyForce(this, hitForce, hitPosition);
        ApplyTorque(this, hitTorque);
        ZeroVec(hitForce);
    }
    Vec3f localVel = rot * vel;
    ApplyForce(this, localVel * (-tuning.dragCoeff * dragScale));
    if (anyOnGround) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (!(lbl_80406467 & State(axles[i].side[j].wheel))) CCatapult__ApplyWheelForce(this, &axles[i].side[j].wheel, 0.0f);
            }
        }
        clock = 0.0f;
    }
    driveSpeed = vel.Length();
}

extern "C" {
// Forgets what the wheels stand on.
void CCatapult__ClearGround(CCatapult* self)
{
    for (int i = 0; i < 4; i++) {
        self->ground[i] = 0;
        self->groundWheels[i] = 0;
    }
    self->maxGroundWheels = 0;
    self->mainGround = -1;
}

// Counts a wheel that stands on the actor.
void CCatapult__AddGroundWheel(CCatapult* self, CActor* actor)
{
    if (!actor) return;
    int i;
    for (i = 0; i < 4; i++) {
        if (self->ground[i] == actor) {
            self->groundWheels[i]++;
            break;
        }
        if (!self->ground[i]) {
            self->ground[i] = actor;
            self->groundWheels[i]++;
            break;
        }
    }
    int wheels = self->groundWheels[i];
    if (wheels > self->maxGroundWheels) {
        self->maxGroundWheels = wheels;
        self->mainGround = i;
    }
}

// Rides on the actor that carries at least two wheels.
void CCatapult__UpdatePlatform(CCatapult* self)
{
    CActor* carrier = 0;
    if (self->maxGroundWheels > 1) carrier = self->ground[self->mainGround];
    CSimple* old = (CSimple*)(CActor*)self->platform;
    if (carrier == old) return;
    if (old) old->ProtagonistOff(self);
    if (carrier && IsType(carrier, kClass_Simple)) self->platform = carrier;
    else self->platform = 0;
    old = (CSimple*)(CActor*)self->platform;
    if (old) {
        old->ProtagonistOn(self);
        CProtagonist__AttachTo(self, self->platform);
        self->platform->deathEvents |= EVENT_TO_ACTORS;
    }
}
}

// End of a step: turns the wheels, runs the dust of those on the ground and finds the platform. The sum of the ground
// normals is not used.
void CCatapult::Protagonist_v27(F32 dt)
{
    CRigidBody::Protagonist_v27(dt);
    CCatapult__ClearGround(this);
    Vec3f normals(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            Wheel__UpdateSpin(&axles[i].side[j].wheel, dt);
            if (Wheel__ProbeGround(&axles[i].side[j].wheel)) {
                CCatapult__AddGroundWheel(this, Ground(axles[i].side[j].wheel));
                normals += axles[i].side[j].wheel.HitNormal();
                if (Dust(axles[i].side[j].wheel)) Emitter__Activate(Dust(axles[i].side[j].wheel));
            } else {
                if (Dust(axles[i].side[j].wheel)) Emitter__Deactivate(Dust(axles[i].side[j].wheel));
            }
        }
    }
    CCatapult__UpdatePlatform(this);
    CCatapult__SteerFrontWheels(this);
    clock += dt;
}

// The rotation without touching the translation.
static inline void SetRotation(Mtx44& out, const Mtx33& r)
{
    out.m[0][0] = r.m[0]; out.m[0][1] = r.m[1]; out.m[0][2] = r.m[2]; out.m[0][3] = 0.0f;
    out.m[1][0] = r.m[3]; out.m[1][1] = r.m[4]; out.m[1][2] = r.m[5]; out.m[1][3] = 0.0f;
    out.m[2][0] = r.m[6]; out.m[2][1] = r.m[7]; out.m[2][2] = r.m[8]; out.m[2][3] = 0.0f;
    out.m[3][3] = 1.0f;
}

// Like Mtx33::SetRotZ, but the matrix is cleared first.
static inline void SetSpin(Mat33& out, float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    out.SetZero();
    out.m[0] = c; out.m[1] = s; out.m[2] = 0.0f;
    out.m[3] = -s; out.m[4] = c; out.m[5] = 0.0f;
    out.m[6] = 0.0f; out.m[7] = 0.0f; out.m[8] = 1.0f;
}

// Poses the bones of the wheels: each turns by its spin angle, mirrored on the second side, and sits at the end of its
// suspension.
void CCatapult::Actor_v16()
{
    CRigidBody::Actor_v16();
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            Wheel__UpdateTrack(&axles[i].side[j].wheel);
            float angle;
            if (j == 0) angle = axles[i].side[j].wheel.SpinAngle();
            else angle = -axles[i].side[j].wheel.SpinAngle();
            Mtx44 pose;
            Vec3f center;
            Mat33 spin;
            SetSpin(spin, angle);
            center = MountRotation(axles[i].side[j].wheel).Up();
            center *= axles[i].wheelRadius + axles[i].side[j].wheel.Length();
            center += axles[i].side[j].wheel.Mount();
            SetRotation(pose, spin * axles[i].side[j].wheel.boneRot * MountRotation(axles[i].side[j].wheel) * bodyBoneInverse);
            pose.SetPos((center - bodyBonePosition) * bodyBoneInverse);
            Bone__SetParentSpaceMatrix(axles[i].side[j].bone, &pose);
        }
    }
    if (wheelsMoved) wheelsMoved = 0;
}

static inline bool TakesAnyTorque(const Wheel* wheel) { return wheel->unk_0A4 || wheel->unk_0AC; }

extern "C" {
// Adds the force of a wheel to the body. Tries the force models in turn: the static and the locked one hold only for an
// engine torque between low and high, then comes the rolling one, and sliding is left.
void CCatapult__ApplyWheelForce(CCatapult* self, Wheel* wheel, float dt)
{
    TireForce result;
    F32 low;
    F32 high;
    Wheel__UpdateContactFrame(wheel);
    if (!(Wheel__SolveStatic(wheel, &low, &high, &result, dt) &&
          (TakesAnyTorque(wheel) || (self->engineTorque >= low && self->engineTorque <= high))) &&
        !(Wheel__SolveLockedSlide(wheel, &result.contactForce, &low, &high, dt, &result) &&
          (TakesAnyTorque(wheel) || (self->engineTorque >= low && self->engineTorque <= high)))) {
        if (!Wheel__SolveRolling(wheel, self->engineTorque, dt, &result)) Wheel__SolveSpinSlide(wheel, &result, self->engineTorque, dt);
    }
    if (self->engineTorque == 0.0f) ZeroVec(result.grip);
    TireForce applied(result);
    Wheel__ApplyTireForce(wheel, &applied);
    if (!self->automatic) ApplyForce(self, wheel->Force(), wheel->LocalPos());
}

static inline void SetMountRotation(Wheel& wheel, const Mat33& r)
{
    wheel.mountRot = r;
    Wheel__UpdatePosition(&wheel);
}

// Turns the front wheels. The angle gets smaller with the speed, down to a tenth.
void CCatapult__SteerFrontWheels(CCatapult* self)
{
    if (!gTime.mode) return;
    float angle = 0.0f;
    if (self->hasPad && CWorld__IsAnyPlayerControlled(gWorld)) {
        self->dragScale = LenSq(self->vel);     // the drag grows with the square of the speed
        angle = self->steering * (self->tuning.maxSteerAngle / Clamp(self->dragScale * 0.03f, 1.0f, 10.0f));
    }
    float yaw = atanf(self->frontWheelRotation[0].m[0] * tanf(angle));
    Mat33 turn;
    turn.SetRotY(yaw);
    SetMountRotation(self->axles[0].side[0].wheel, turn * self->frontWheelRotation[0]);
    SetMountRotation(self->axles[0].side[1].wheel, turn * self->frontWheelRotation[1]);
}
}

// Surface type of the body: a contact from below is on the undercarriage.
int CCatapult::ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part)
{
    if (Y(rot * dir) > tuning.undercarriageCOS) return undercarriageSurface;
    return bodySurface;
}

static inline Vec3f MovedX(const Vec3f& v, float dx) { return Vec3f(v.x + dx, v.y, v.z); }

extern "C" {
// World position of the driver's seat.
void CCatapult__GetSeatPosition(CCatapult* self, Vec3f* out)
{
    Vec3f zero(0.0f, 0.0f, 0.0f);
    *out = MovedX(self->tuning.driverSeat, zero.x) * self->rot + self->CActor::pos;
}

// Shows the stone in the spoon.
void CCatapult__ShowWeapon(CCatapult* self)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) Weapon__Show((char*)weapon);
}

// Hides it.
void CCatapult__HideWeapon(CCatapult* self)
{
    Weapon* weapon = CurrentWeapon(self);
    if (weapon) Weapon__Hide((char*)weapon);
}

// Lets the stone go forward, or backwards. The shot leaves with the next Actor_v12.
void CCatapult__LaunchWeapon(CCatapult* self)
{
    self->shotDirection = self->rot.Fwd();
    if (self->fireBackwards) self->shotDirection *= -1.0f;
    self->shotPending = 1;
    Sfx__Play3DAtPos("cata_rls_3", &self->CActor::pos, 0);
}
}

// Updates the weapon, which fires a pending shot, and the animation of the steering.
void CCatapult::Actor_v12()
{
    CActor__Animate(this, 1, 0);
    Weapon* weapon = CurrentWeapon(this);
    if (weapon) {
        short ticks = (short)(int)(gTime.dt * 300.0f);
        float power = 0.7f / tension;
        if (CurrentLevel(gWorld) == LEVEL_D_PULT) power = 1.0f;
        if (jujuShot) power = power * tuning.jujuFireMultiplier;
        weapon->Update(this, shotPart, 1, &shotDirection, ticks, &shotPending, 0, power, 0);
        shotPending = 0;
    }
    float frame;
    if (avatarIndex <= 1) {
        frame = steering * 0.5f + 0.5f;
        frame = 1.0f - frame;
    } else
        frame = 0.5f;
    CActor__SetFrameFraction1((char*)this, frame);
}

static inline int IsDead(const CActor* actor)
{
    int dead = 0;
    if (actor->dying && actor->holdCount <= 0) dead = 1;
    return dead;
}
// Sound of an impact, louder with the speed; none within two seconds of the contact before.
static inline void PlayBump(CCatapult* self, float speedSq)
{
    if (speedSq > 4.0f && gTime.time > self->bumpTime + 2.0f) {
        Sound__Play3DWithSourceAndVolumePitch("cata_bump", &self->CActor::pos, Clamp(speedSq * 0.01f, 0.0f, 1.0f), 0.0f, 0);
    }
}

// The body hit something: the driver is thrown out and the catapult breaks.
void CCatapult::Catapult_v48(ActorInterface* other, const Vec3f& point, const Vec3f& dir)
{
    float speedSq = LenSq(vel);
    float unused = LenSq(vel);      // computed twice in the original
    if (IsDead(this)) return;
    CCatapult__EjectDriver(this);
    CCatapult__Break(this);
    if (other->ActorInterface_v05()) return;
    other->ActorInterface_v11(point, dir, -1);
    PlayBump(this, speedSq);
    bumpTime = gTime.time;
}

// The driver takes the hit. In Catapult Chaos the catapult is also pushed along the shot and turned.
int CCatapult::Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b, char* xf, S32* result, int surface)
{
    if (avatarIndex <= 1) {
        if (CurrentLevel(gWorld) == LEVEL_D_PULT) {
            hitForce = Unit(*(Vec3f*)xf) * 1000.0f * 5.0f;
            if (point->x < 0.0f) hitTorque.Set(0.0f, 250000.0f, 0.0f);
            else hitTorque.Set(0.0f, -250000.0f, 0.0f);
            hitPosition = *point;
        }
        return gWorld->GetPlayer(avatarIndex)->Protagonist_v35(by, weapon, point, normal, a, b, xf, result, surface);
    }
    return 1;
}

extern "C" {
// Winds the arm up; returns 1 when it is latched.
int CCatapult__WindUp(CCatapult* self)
{
    if (!self->latched) {
        float dt = gTime.dt;
        float left = self->tension - 0.2f;
        float k = dt * 2.5f;
        self->tension -= left * k;
        if (CurrentLevel(gWorld) != LEVEL_D_PULT) {
            if (!self->tensionSound) Sfx__Play3D("cata_clik_1", self, 1.0f, 0.0f, &self->tensionSound);
            if (!(self->tension > 0.25f)) {
                self->tension = 0.25f;
                self->latched = 1;
                SfxLoop__Stop(&self->tensionSound);
                Sound__Play3DWithSourceAndVolumePitch("cata_latch2", &self->CActor::pos, 0.9f, 0.0f, 0);
                self->tensionPitch = 0.0f;
            } else {
                self->tensionPitch = 8.0f - self->tension * 8.0f;
                SfxPlayer__SetVoicePitch(self->soundPlayer, (void*)self->tensionSound, self->tensionPitch);
            }
        }
    }
    return self->latched;
}

// Relaxes the arm after a shot.
void CCatapult__Relax(CCatapult* self)
{
    if (self->tensionSound) SfxLoop__Stop(&self->tensionSound);
    self->tension += gTime.dt;
    if (self->tension > 1.0f) self->tension = 1.0f;
    self->latched = 0;
}

// Four callbacks in the table at 0x803A14D0; each returns 0.
int CCatapult__OnShowWeapon(CCatapult* self)
{
    CCatapult__ShowWeapon(self);
    return 0;
}

int CCatapult__OnLaunchWeapon(CCatapult* self)
{
    CCatapult__LaunchWeapon(self);
    return 0;
}

int fn_800E70EC() { return 0; }

int CCatapult__OnRelax(CCatapult* self)
{
    CCatapult__Relax(self);
    return 0;
}

// Makes it stand still and shoot at the avatar by itself.
void CCatapult__SetAutomatic(CCatapult* self)
{
    self->automatic = 1;
    self->fireTime = 5.0f;
    self->wakeTime = 0.0f;
    self->unk_2BC4 = 0;
    LoadWeapon(self, kWeaponStone);
    self->saveKey |= SAVE_GAME_NO_STATE;
}

// The automatic catapult: carries its rider, wakes up after wakeTime, turns towards the first player and fires when
// fireTime is over. The tension is searched by halving the step until the shot lands within 1 of the player.
void CCatapult__UpdateAutomatic(CCatapult* self)
{
    if (self->rider) {
        if (!lbl_80405BA8) {
            lbl_803BF794.Set(0.0f, 0.0f, 1.11f);
            lbl_80405BA8 = 1;
        }
        self->rider->pos = self->Pos() + lbl_803BF794 * self->Rot();
        self->rider->rot.Assign(self->rot);
    }
    if (self->fireTime == 1000.0f) return;      // switched off by an event
    if (self->wakeTime > 0.0f) {
        self->wakeTime -= gTime.dt;
        if (self->wakeTime > 0.0f) return;
        self->Actor_v11(0);
        if (self->shadow) Render__ShowShadow(gShadows, self->shadow);
        CCatapult__ShowWeapon(self);
        CProtagonist__EnableCollision(self);
        self->fireTime = 3.0f;
    }
    CAvatar* target = gWorld->GetPlayer(0);
    Vec3f forward = self->rot.Fwd();
    if ((self->ts->scriptFlags & kScriptPlaying) == 0) {
        float heading = Yaw(forward);
        float turn = WrapPi(Atan2(target->pos.x - self->CActor::pos.x, target->pos.z - self->CActor::pos.z) - heading);
        if (Abs(turn) > Rad(5.0f)) {
            float k = gTime.dt * 30000.0f;
            if (turn < 0.0f) k = -k;
            self->turnTorque.Set(0.0f, k, 0.0f);
            self->fireTime += gTime.dt;
        }
    }
    self->fireTime -= gTime.dt;
    if (self->fireTime > 0.0f) return;
    Weapon* weapon = CurrentWeapon(self);
    float distance = (target->Pos() - self->Pos()).Length();
    if (distance < 10.0f) {
        self->fireTime = 0.5f;
        return;
    }
    self->tension = 1.0f;
    float step = 0.5f;
    AimWeaponDef aim(*(ProjectileWeaponDef*)(WeaponDef*)weapon->def);
    float error;
    for (;;) {
        Vec3f launch = forward;
        launch += aim.launchOffset.Ref();
        launch *= aim.speed;
        launch *= 0.7f / self->tension;
        float time = MathUtil__BallisticTimeToHeight(2.8f, 0.0f, launch.y, aim.gravity);
        float range = sqrtf(launch.x * launch.x + launch.z * launch.z) * time;
        error = Abs(distance - range);
        if (error > 1.0f) {
            if (range > distance) self->tension += step;
            else self->tension -= step;
            step *= 0.5f;
        }
        if (!(error > 1.0f)) break;
        if (Abs(step) < 0.01f) break;
    }
    CActor__StartAnimation(self, kAnimFire, 0, 0, 0);
    self->fireTime = 5.0f;
}

// Chooses the spray of each wheel and the rolling sound by the surface, and breaks a catapult without a driver
// that falls more than 50 below the place where it left the ground.
void CCatapult__UpdateSurfaces(CCatapult* self)
{
    int current = -1;
    S32 surfaces[4];
    int sum = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            Axle& axle = self->axles[i];
            surfaces[i * 2 + j] = Surface(self->axles[i].side[j].wheel);
            if (surfaces[i * 2 + j] != self->wheelSurfaces[i * 2 + j]) {
                if (surfaces[i * 2 + j] == -1 || surfaces[i * 2 + j] == self->stoneSurface ||
                    surfaces[i * 2 + j] == self->woodSurface || surfaces[i * 2 + j] == self->bounceSurface) {
                    Wheel__StopGrass(&axle.side[j].wheel);
                    Wheel__StopDust(&axle.side[j].wheel);
                } else if (surfaces[i * 2 + j] == self->dirtSurface || surfaces[i * 2 + j] == 0) {
                    Wheel__StopGrass(&axle.side[j].wheel);
                    Wheel__StartDust(&axle.side[j].wheel);
                } else if (surfaces[i * 2 + j] == self->grassSurface || surfaces[i * 2 + j] == self->iceSurface ||
                           surfaces[i * 2 + j] == self->snowSurface) {
                    Wheel__StopDust(&axle.side[j].wheel);
                    Wheel__StartGrass(&axle.side[j].wheel);
                }
            }
            if (surfaces[i * 2 + j] != -1) current = surfaces[i * 2 + j];
            self->wheelSurfaces[i * 2 + j] = surfaces[i * 2 + j];
            sum += surfaces[i * 2 + j];
        }
    }
    if (sum == -4) current = -1;
    if (current != self->rollSurface) {
        if (self->rollSound) {
            SfxPlayer__StopVoice((int)(void*)self->soundPlayer, &self->rollSound);
            self->rollSound = 0;
        }
        if (current == self->woodSurface || current == self->stoneSurface || current == self->bounceSurface || current == 0)
            Sfx__Play3D("rolling_01", self, 0.0f, 0.0f, &self->rollSound);
        else if (current == self->grassSurface)
            Sfx__Play3D("rolling_d1", self, 0.0f, 0.0f, &self->rollSound);
        else if (current == self->dirtSurface || current == self->iceSurface || current == self->snowSurface)
            Sfx__Play3D("rolling_d1", self, 0.0f, 0.0f, &self->rollSound);
    }
    float volume = Clamp(self->driveSpeed * 0.045f, 0.0f, 0.55f);
    float pitch = Clamp(self->driveSpeed * 3.0f - 24.0f, -24.0f, 24.0f);
    if (current == -1) volume = 0.0f;
    if (self->soundPlayer && self->rollSound) {
        SfxPlayer__SetVoiceVolume(self->soundPlayer, (void*)self->rollSound, volume);
        SfxPlayer__SetVoicePitch(self->soundPlayer, (void*)self->rollSound, pitch);
    }
    self->rollSurface = current;
    if (current == -1) {
        if (self->grounded && self->avatarIndex == -1 && self->CActor::pos.y < self->fallHeight - 50.0f)
            self->HandleEvent(EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_FALL_DEATH, 0, 0);
    } else {
        self->grounded = 1;
        self->fallHeight = self->CActor::pos.y;
    }
}

// Tells the driver to get out.
void CCatapult__EjectDriver(CCatapult* self)
{
    CAvatar* driver = gWorld->GetPlayer(self->avatarIndex);
    Sfx__Play3DAtPos("eject_drvr", &self->CActor::pos, 0);
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_AVATARS | 0x2C, 0, self, (EventHandler*)driver);
}

// Breaks it into its pieces, which keep a thousandth of its velocity.
void CCatapult__Break(CCatapult* self)
{
    CActor__MarkForDeath(self, 0.0f);
    self->vel *= 0.001f;
    CCatapult__SpawnPieces(self, 0.5f, 1.0f, 1.0f, 2.0f, 1.0f, 1.0f, self->CActor::pos, self->vel, self->rot, "TRK_EXPLODE",
                "TRK_PART_SMOKE");
    self->sounds->PlaySoundNoOffset("cata_boom");
}

// Random numbers with a seed of their own.
struct RandomSource {
    S32 seed;
    RandomSource(int s) { Rand__Construct(&seed, s); }
    float Range(float lo, float hi) { return RandRange(&seed, lo, hi); }
};

static inline Instance* PartOf(const BreakPiece* piece) { return (Instance*)piece->model; }

// Throws the pieces from their places around pos, `scale` times as far from it and `lift` higher. Each flies away from
// the middle at minSpeed to maxSpeed times its distance and fades for minFade to maxFade seconds. smoke is not used.
void CCatapult__SpawnPieces(CCatapult* self, float minFade, float maxFade, float minSpeed, float maxSpeed, float scale, float lift, Vec3f pos,
                 Vec3f vel, Mtx33 rot, const char* effect, const char* smoke)
{
    Vec3f unused0, unused1;     // they have their place on the stack
    Vec3f spin;
    Vec3f offset, away;
    Mat33 pieceRot;
    RandomSource random(-1);
    SpawnEffect(effect, &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    self->sounds->PlaySoundNoOffset("catapult_destroy");
    for (BreakPiece* piece = self->pieces; piece; piece = piece->next) {
        float fade = random.Range(minFade, maxFade);
        PartOf(piece)->mtx.GetRot(pieceRot);
        offset = PartOf(piece)->mtx.Pos();
        offset = offset * rot;
        offset *= scale;
        offset.y += lift;
        away = offset * random.Range(minSpeed, maxSpeed);
        spin.x = random.Range(-kPi, kPi);
        spin.y = random.Range(-kPi, kPi);
        spin.z = random.Range(-kPi, kPi);
        ModelRef model;
        Database__GetReferenceStorage(piece->model, &model);
        piece->debris = new CShatterPieces(&model, pos + offset, pieceRot.Times(rot), vel + away, spin, 1.0f, 1, 1, fade);
        Cast__AddNonProtagonist((char*)gActorMgr, piece->debris);
    }
}
}

// Contact with another actor. It drives through pickups.
int CCatapult::Protagonist_v31(CActor* other, Contact* contact, int arg)
{
    if (IsType(other, kClass_Pickup)) return lbl_80407084;
    float speedSq = LenSq(vel);
    PlayBump(this, speedSq);
    bumpTime = gTime.time;
    return CRigidBody::Protagonist_v31(other, contact, arg);
}
