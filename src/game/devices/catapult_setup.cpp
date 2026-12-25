// CCatapult, the drivable catapult: construction, setup and reset, its event handler, the physics made from its tuning, and its driver.
#include "game/functions.h"
#include "game/devices.h"
#include "game/avatar.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/pickups.h"
#include "game/rigid_body.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/surface_types.h"
#include "game/vehicle.h"
#include "game/weapons.h"
#include "game/world.h"

// Events of the catapult.
enum {
    kEventTuningChanged = 0x24,
    kEventStopFiring = 0x127,
    kEventRevive = 0x128,
    kEventMakeInvulnerable = 0x129,
    kEventDestroyed = EVENT_TO_LEVEL | 0x135,   // sent
    kEventAssignDriver = 0x136,     // data: DriverList
    kEventHide = 0x137
};

// Data of kEventAssignDriver. The next free enemy of the list becomes the driver, and its entry is cleared. The last entry is -1.
struct DriverList {
    GP(GP(CEnemy)) drivers;
    GP(CEnemy)& operator[](int i) { return drivers[i]; }
};

static const float kNeverReached = 3.39e38f;       // also health that no hit can use up
static const int kNumWheelHistory = 100;

extern "C" {
extern char CCatapult__RigidBodyInterface_vtable[], CCatapult__EventHandler_vtable[], CCatapult__PathFollower_vtable[], CCatapult__vtable[];     // CCatapult and its three other bases
extern char CRigidBody__RigidBodyInterface_vtable[], CRigidBody__vtable[];   // CRigidBody and its RigidBodyInterface

void* CreateShadow_CatapultSetup(void* shadows, void* texture, Vec3f* pos, Mtx33* rot, int, int, int, float radius, float, float, float, float, float)
    asm("GroundShadowMgr__CreateFixedShadow");
int StopVoice(SfxPlayer* player, S32* voice) asm("SfxPlayer__StopVoice");
Mtx44* BoneMatrix(Bone* bone) asm("Bone__GetDef");
ControlSurface* ConstructCannon(void* cannon, const char* bone, Skeleton* skeleton) asm("ControlSurface__ctor");
void SetEnemyState(CEnemy* enemy, const char* state, int, int, float) asm("Enemy_SetStateByName");
void SendEvent_CatapultSetup(CEventDispatcher* events, int id, int data, CActor* sender, int to) asm("CEventDispatcher__Send");
void RegisterReceiver(CEventDispatcher* events, EventHandler* handler, int groups) asm("CEventDispatcher__Register");
void HideTensionMeter(int player) asm("CatapultBar__Destroy");
ControllerMap* PlayerPad(CAvatar* player) asm("CAvatar__GetControllerMap");
float asinf(float);
}

// The axles of the catapult, for its destructor.
struct AxlePair {
    struct Slot {
        GP(Bone) bone;
        struct Part {
            char wheel[sizeof(Wheel)];
            ~Part() { Wheel__dtor((Wheel*)this, 2); }
        } part;
    };
    struct Side {
        F32 wheelRadius;
        S32 unk_0004;
        Slot side[2];
    } axles[2];
    ~AxlePair() {}
};

// Points of the two wheels of an axle.
struct WheelEnds {
    Vec3f side[2];
};

static inline unsigned NumWeapons() { return kWeaponNone; }
static inline Weapon* GetWeapon(WeaponInventory& weapons, unsigned i)
{
    if (i > kWeaponNone - 1) return 0;
    return weapons.slots[i];
}

// The address of a base; through a reference there is no test for null.
static inline EventHandler* Events(CCatapult& self) { return &(EventHandler&)self; }
static inline PathFollower* Follower(CCatapult& self) { return &(PathFollower&)self; }
static inline RigidBodyInterface* Interface(CRigidBody& self) { return &(RigidBodyInterface&)self; }

static inline void SetBody(Wheel& wheel, CRigidBody* body) { wheel.body = body; }

static inline void SetPose(Wheel& wheel, const Vec3f& mount, const Mat33& rot)
{
    wheel.mount = mount;
    wheel.mountRot = rot;
    Wheel__UpdatePosition(&wheel);
}

static inline void SetBrakeTorques(Wheel& wheel, float minStatic, float maxStatic, float maxDynamic)
{
    wheel.dynamicBrakeRatio = maxDynamic / maxStatic;
    wheel.minStaticBrakeTorque = minStatic;
    wheel.staticBrakeTorqueRange = maxStatic - minStatic;
}

// Sets the brake, from 0 to 1.
static inline void SetBrake(Wheel& wheel, float t)
{
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    wheel.staticBrakeTorque = t * wheel.staticBrakeTorqueRange + wheel.minStaticBrakeTorque;
    wheel.dynamicBrakeTorque = wheel.dynamicBrakeRatio * wheel.staticBrakeTorque;
}

static inline void SetPose(WheelSlot& slot, const Vec3f& mount, const Mat33& rot) { SetPose(slot.wheel, mount, rot); }
static inline void SetBrakeTorques(WheelSlot& slot, float a, float b, float c) { SetBrakeTorques(slot.wheel, a, b, c); }
static inline void SetBrake(WheelSlot& slot, float t) { SetBrake(slot.wheel, t); }
static inline void SetBoneRot(WheelSlot& slot, float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    slot.wheel.boneRot.Set(a, b, c, d, e, f, g, h, i);
}

// Puts the wheel in the air at rest.
static inline void ResetWheel(Wheel& wheel)
{
    wheel.spinSpeed = 0.0f;
    wheel.spinAngle = 0.0f;
    wheel.spinning = 0;
    wheel.state = kWheelInAirMask;
    wheel.ground = 0;
    wheel.groundActor = 0;
    wheel.hitGround = 0;
    wheel.hitActor = 0;
    wheel.unk_23C = 0;
    for (int i = 0; i < kNumWheelHistory; i++) wheel.history[i].unk_0C = 0;
    wheel.material = -1;
}

static inline Bone* Parent(Bone* bone) { return bone->parent; }
static inline bool IsNull(Bone* bone) { return bone == 0; }
static inline float MountUp(const Wheel& wheel) { return wheel.mountRot.m[4]; }
static inline float MountZ(const Wheel& wheel) { return wheel.mount.z; }
static inline void FindPieces(CCatapult* self, const char* name) { BreakPiece__FindAll((char*)name, &self->pieces); }
static inline bool HasNoPieces(CCatapult* self) { return self->pieces == 0; }
static inline bool HasAvatar(CCatapult* self, unsigned avatar) { return self->avatarIndex == avatar; }
static inline bool IsLevel(GameSetup& setup, int level) { return setup.level == level; }
static inline bool IsLevel(CWorld* world, int level) { return IsLevel(*world->setup, level); }
static inline bool HasPlayer(CWorld* world, unsigned i) { return i < world->numPlayers; }
static inline CAvatar* Player_CatapultSetup(CWorld* world, unsigned i) { return HasPlayer(world, i) ? world->players[i] : 0; }
static inline CAvatar* Driver(CCatapult* self) { return Player_CatapultSetup(gWorld, self->avatarIndex); }
static inline void ClearControls(CCatapult* self)
{
    self->speedSquared = 0.0f;
    self->steering = 0.0f;
    self->engineTorque = 0.0f;
    self->clock = 0.0f;
    self->unk_588 = 0.0f;
    self->unk_58C = 0.0f;
}
static inline void LoadTread(const char* texture)
{
    if (texture && texture[0]) TireTrackMgr__AddSet(gTireTracks, texture, 0.5f);
}

static inline void SetBox_CatapultSetup(ObbShape& shape, const Aabb& box)
{
    shape.box.Set(box.lo, box.hi);
    shape.radius = shape.box.hi.Length();
    char unused[0x20];      // only its place on the stack is left
}
static inline void SetBoxFrame(CRigidBody* self, const Vec3f& offset, const Mat33& axes)
{
    self->boxOffset = offset;
    self->boxAxes = axes;
    self->OnMoved();
}
static inline void SetMassFrame(CRigidBody* self, const Vec3f& center, const Mat33& axes)
{
    self->centerOffset = center;
    self->axes = axes;
    self->OnMoved();
}

static inline void IgnoreForCollision(CSimple* self, RigidBodyInterface* other)
{
    self->ignoreInterface = other;
    if (other) {
        self->ignoreActor = other->GetActor();
        self->ignoredActor = self->ignoreInterface->GetActor();
        if (gIgnoredActorEvents) self->ignoredActor->deathEvents |= gIgnoredActorEvents;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}
static inline void StopCollision(CSimple* self)
{
    self->collisionParticipating = 0;
    CSimple__UpdateCollisionMask(self);
}

CCatapult::CCatapult(int unused, const char* prefix, InputDevice* pad, void* shadowMgr, void* shadowTexture, WeaponRegistry* registry,
                     Vec3f* position, float heading, int avatar)
    : CRigidBody(*kClass_Catapult), weapons(0)
{
    unk_2B74.Clear();
    avatarIndex = avatar;
    fireWanted = 0;
    cannon = 0;
    rider = 0;
    pieces = 0;
    for (int a = 0; a <= 1; a++)
        for (int s = 0; s < 2; s++) SetBody(axles[a].side[s].wheel, this);
    CCatapult__Setup(this, unused, prefix, pad, position, heading, registry);
    shadow = CreateShadow_CatapultSetup(shadowMgr, shadowTexture, &this->CActor::pos, &rot, 0, 0, 0, tuning.shadowRadius, 1.0f, 10.0f, 25.0f, 0.5f, 0.05f);
    GroundShadowMgr__SetShadowFadeStart(gShadows, (GroundShadow*)shadow, 0.8f);
    RegisterReceiver(&gEvents, Events(*this), EVENT_TO_ACTORS);
    tension = 1.0f;
}

// The destructor: gives back the sounds, the shadow and the stones in flight, then takes the parts apart.
void CCatapult__dtor(CCatapult* self, int flags)
{
    OFF(char*, self, 0x190) = CCatapult__RigidBodyInterface_vtable;
    OFF(char*, self, 0x360) = CCatapult__EventHandler_vtable;
    OFF(char*, self, 0x404) = CCatapult__PathFollower_vtable;
    OFF(char*, self, 0x30) = CCatapult__vtable;
    if (self->cannon) {
        ControlSurface__dtor((ControlSurface*)self->cannon, 3);
        self->cannon = 0;
    }
    CEventDispatcher__Unregister(&gEvents, Events(*self));
    for (unsigned i = 0; i < NumWeapons(); i++) {
        Weapon* weapon = GetWeapon(self->weapons, i);
        if (weapon && weapon->def->GetKind() == kWeaponProjectile) weapon->DetachMissiles(self, weapon);
    }
    if (self->shadow && gShadows) GroundShadowMgr__DeleteShadow(gShadows, (GroundShadow**)&self->shadow);
    if (self->rollSound) {
        StopVoice(self->soundPlayer, &self->rollSound);
        self->rollSound = 0;
    }
    if (self->tensionSound) {
        StopVoice(self->soundPlayer, &self->tensionSound);
        self->tensionSound = 0;
    }
    while (self->pieces) {
        BreakPiece* next = self->pieces->next;
        MemFree(self->pieces);
        self->pieces = next;
    }
    WeaponInventory__dtor(&self->weapons, 2);
    ((AxlePair*)self->axles)->~AxlePair();
    CatapultTuning__dtor(&self->tuning, 2);
    PathFollower__dtor(Follower(*self), 0);
    EventHandler__dtor(Events(*self), 0);
    OFF(char*, self, 0x190) = CRigidBody__RigidBodyInterface_vtable;
    OFF(char*, self, 0x30) = CRigidBody__vtable;
    RigidBodyInterface__dtor((RigidBodyInterface*)((char*)self + 0x190), 0);
    CProtagonist__dtor(self, flags);
}

// Loads the model, reads the tuning and brings the catapult to its start: the given place, else the one of its driver.
// The wheels are mounted by the bones of the model; both sides of an axle get the mean of the two, mirrored.
void CCatapult__Setup(CCatapult* self, int unused, const char* prefix, InputDevice* pad, Vec3f* position, float heading, WeaponRegistry* weapons)
{
    self->fireWanted = 0;
    self->grounded = 0;
    self->platform = 0;
    self->fireBackwards = 0;
    self->category |= kLayer01000000.Plus(kLayer02000000);
    CProtagonist__Init(self, LoadContext__LoadModel(&gDataPath, "replace\\catapult.dbl", 0, 0));
    CActor__LoadMotionFrom(self, "environ\\catapult", "catapult.mdb", "catapult.sdb", 0xffff, 0, 0xffff);
    if (weapons) {
        self->weapons.registry = weapons;
        WeaponInventory__Add(&self->weapons, kWeaponCatapultStone);
        WeaponInventory__Add(&self->weapons, kWeaponChaosStone);
        WeaponInventory__Add(&self->weapons, kWeaponChaosStoneBackwards);
        if (IsLevel(gWorld, LEVEL_D_PULT)) WeaponInventory__Select(&self->weapons, kWeaponChaosStone);
        else WeaponInventory__Select(&self->weapons, kWeaponCatapultStone);
    }
    CActor__StartAnimation(self, kCatapultAnimIdle, 1, 1, 0);
    self->shotPart = 1;
    self->unk_2AE4 = 0;
    ZeroVec(self->shotDirection);
    self->shotPending = 0;
    self->health = 1.0f;
    self->creationTime = gTime.frame;
    self->pad = (ControllerMap*)pad;
    self->hasPad = pad != 0;
    if (position) {
        self->CActor::pos = *position;
        self->rot.SetRotY(heading);
    } else if (self->HasDriver()) {
        self->CActor::pos = CActor__GetBoneStartModelPos(Driver(self), 0);
        self->rot.SetRotY(Driver(self)->yaw);
    } else {
        self->CActor::pos.Set(0.0f, 0.0f, 0.0f);
        self->rot.SetRotY(0.0f);
    }
    ZeroVec(self->vel);
    ZeroVec(self->angVel);
    self->UpdateInstanceMatrix();
    self->OnMoved();
    self->startPosition = self->CActor::pos;
    self->startRotation.Assign(self->rot);

    Skeleton* skeleton = self->ts->skeleton;
    Skeleton__FindBoneByName(skeleton, &self->axles[0].side[0].bone, "frwhlL");
    Skeleton__FindBoneByName(skeleton, &self->axles[0].side[1].bone, "frwhlR");
    Skeleton__FindBoneByName(skeleton, &self->axles[1].side[0].bone, "bkwhlL");
    Skeleton__FindBoneByName(skeleton, &self->axles[1].side[1].bone, "bkwhlR");
    self->cannon = ConstructCannon(operator new(0x44), "cannon", skeleton);
    self->tilt = 0.0f;
    self->tiltSpeed = 1.0f;
    self->unk_2904 = 0.0f;
    Bone* body = Parent(self->axles[0].side[0].bone);
    if (IsNull(body)) {
        self->bodyBoneInverse.SetIdentity();
        ZeroVec(self->bodyBonePosition);
    } else {
        self->bodyBonePosition = BoneMatrix(body)->Pos();
        self->bodyBoneInverse.Set(*BoneMatrix(body));
        self->bodyBoneInverse.Invert();
    }

    PORT_TEMP0(WheelEnds, hub);
    float angle[2];
    PORT_TEMP0(Vec3f, d);
    Mtx44 unusedMatrix;     // only its place on the stack is left
    Mat33 rot;
    int a, s, next;
    for (a = 0; a <= 1; a++) {
        for (s = 0; s <= 1; s++) {
            Bone__GetBindStart(self->axles[a].side[s].bone, &hub.side[s]);
            Bone__GetBindEnd(self->axles[a].side[s].bone, &d);
            d -= hub.side[s];
            NormFast(d);
            angle[s] = asinf(d.y);
        }
        hub.side[0].x = (hub.side[0].x - hub.side[1].x) * 0.5f;
        SetY(hub.side[0], (Y(hub.side[0]) + hub.side[1].y) * 0.5f);
        SetZ(hub.side[0], (Z(hub.side[0]) + hub.side[1].z) * 0.5f);
        angle[0] = (angle[0] + angle[1]) * 0.5f;
        hub.side[1].x = -hub.side[0].x;
        hub.side[1].y = Y(hub.side[0]);
        hub.side[1].z = Z(hub.side[0]);
        angle[1] = -angle[0];
        self->axles[a].wheelRadius = Y(hub.side[0]) / cosf(angle[0]);
        for (s = 0; s <= 1; s++) {
            rot.SetRotZ(angle[s]);
            d.Set(0.0f, -self->axles[a].wheelRadius, 0.0f);
            SetPose(self->axles[a].side[s], hub.side[s] + d * rot, rot);
            if (a == 0) self->frontWheelRotation[s].Assign(rot);
        }
        SetBoneRot(self->axles[a].side[0], 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        SetBoneRot(self->axles[a].side[1], 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f);
    }

    CatapultTuning__SetDefaults(&self->tuning);
    CatapultTuning__Load(&self->tuning, prefix);
    CatapultTuning__OnLoaded(&self->tuning);
    if (IsLevel(gGame->setup, LEVEL_ARENA)) {
        self->tuning.collisionFrontLength = 1.8f;
        self->tuning.collisionRearLength = 1.6f;
        self->tuning.collisionWidth = 2.2f;
    }
    CCatapult__ApplyTuning(self);
    ClearControls(self);
    LoadTread(self->tuning.treadTexture);
    for (a = 0; a <= 1; a = next) {
        next = a + 1;
        for (s = 0; s <= 1; s++) {
            SetBrakeTorques(self->axles[a].side[s], 10.0f, 700.0f, 700.0f);
            SetBrake(self->axles[a].side[s], 0.0f);
            Wheel__ProbeGround(&self->axles[a].side[s].wheel);
            Wheel__CreateGroundEmitter(&self->axles[a].side[s].wheel, 0);
            Wheel__CreateDustEmitter(&self->axles[a].side[s].wheel, "CatWheelDust");
            Wheel__CreateGrassEmitter(&self->axles[a].side[s].wheel, "EMITTER_WHEEL_ON_GRASS");
        }
    }
    self->unk_2AD0 = 0;
    ZeroVec(self->turnTorque);
    ZeroVec(self->hitForce);
    ZeroVec(self->hitTorque);
    ZeroVec(self->hitPosition);
    self->rot.RotateY(1.5f);
    self->soundPlayer = Audio__FindSfxPlayer(gSound, "Sfx3D");
    Sfx__Play3D("rolling_01", self, 0.0f, 0.0f, &self->rollSound);
    self->tensionSound = 0;
    self->rollSurface = -1;
    for (a = 0; a < 4; a++) self->wheelSurfaces[a] = -1;
    FindPieces(self, "catapult_piece");
    if (HasNoPieces(self)) FindPieces(self, "catbreak");
    if (HasAvatar(self, 1)) {
        // The second catapult of a match: the camera looks at the middle between the players.
        Vec3f first = CActor__GetBoneStartModelPos(Player_CatapultSetup(gWorld, 0), 0);
        Vec3f second = CActor__GetBoneStartModelPos(Player_CatapultSetup(gWorld, 1), 0);
        Vec3f middle = first - second;
        middle *= 0.5f;
        middle += second;
        gWorld->orbitCameras[0].look = middle;
    }
    self->dirtSurface = CSurfaceTable__FindType(gSurfaces, "Dirt", -1);
    self->stoneSurface = CSurfaceTable__FindType(gSurfaces, "Stone", -1);
    self->woodSurface = CSurfaceTable__FindType(gSurfaces, "Wood", -1);
    self->grassSurface = CSurfaceTable__FindType(gSurfaces, "Grass", -1);
    self->bounceSurface = CSurfaceTable__FindType(gSurfaces, "Bounce", -1);
    self->iceSurface = CSurfaceTable__FindType(gSurfaces, "Ice", -1);
    self->snowSurface = CSurfaceTable__FindType(gSurfaces, "Snow", -1);
    self->automatic = 0;
    self->jujuShot = 0;
    self->canMount = 1;
    CCatapult__Reset(self);
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess.
void CCatapult__Dropped(CCatapult* self, float t)
{
    for (int s = 0; s <= 1; s++) SetBrake(self->axles[0].side[s].wheel, t);
}
#endif

// Puts the catapult back to its start, at rest.
void CCatapult__Reset(CCatapult* self)
{
    ZeroVec(self->vel);
    ZeroVec(self->angVel);
    self->CActor::pos = self->startPosition;
    self->rot.Assign(self->startRotation);
    self->UpdateInstanceMatrix();
    self->OnMoved();
    ClearControls(self);
    for (int a = 0; a <= 1; a++) {
        for (int s = 0; s <= 1; s++) {
            ResetWheel(self->axles[a].side[s].wheel);
            SetBrake(self->axles[a].side[s].wheel, 0.0f);
            Wheel__ProbeGround(&self->axles[a].side[s].wheel);
        }
    }
    CCatapult__SteerFrontWheels(self);
    self->unk_41C = 0;
    self->unk_408 = 0;
    self->unk_40C = 0;
    self->unk_410 = 1.0f;
    self->unk_418 = 0;
    self->bumpTime = 0.0f;
    self->latched = 0;
    self->tensionPitch = 0.0f;
    self->unk_2B54 = 0;
    self->unk_414 = 1.0f;
    self->unk_2B50 = 0.0f;
    self->wheelsMoved = 0;
}

void CCatapult::HandleEvent(int id, void* data, CActor* sender)
{
    switch ((U32)(U16)id) {
    case kEventTuningChanged:
        CCatapult__ApplyTuning(this);
        break;
    case kEventStopFiring:
        fireTime = kCatapultNoShot;
        break;
    case kEventRevive:
        CCatapult__Reset(this);
        fireTime = 5.0f;
        if (wakeTime > 0.0f) wakeTime = 0.01f;
        health = 1.0f;
        Hide(0);
        if (shadow) GroundShadowMgr__ShowShadow(gShadows, (GroundShadow*)shadow);
        CCatapult__ShowWeapon(this);
        break;
    case kEventMakeInvulnerable:
        health = kNeverReached;
        break;
    case kEventAssignDriver: {
        DriverList& list = *(DriverList*)data;
        int i = 0;
        while (list[i] == 0) i++;
        if ((int)PORT_ADDR(list[i]) == -1) break;
        rider = list[i];
        list[i] = 0;
        rider->deathEvents |= EVENT_TO_ACTORS;
        SetEnemyState((CEnemy*)rider, "catapultdriver", 0, 0, 0.0f);
        IgnoreForCollision((CEnemy*)rider, Interface(*this));
        ((CEnemy*)rider)->gravity = 0.0f;
        StopCollision((CEnemy*)rider);
        CSimple__DestroyShadow((CSimple*)rider);
        break;
    }
    case EVENT_FALL_DEATH:
        CCatapult__EjectDriver(this);
        CCatapult__Break(this);
        if (automatic) fireTime = kCatapultNoShot;
        break;
    case EVENT_AVATAR_DIED:
        if (avatarIndex <= 1 && sender == Driver(this)) {
            CCatapult__EjectDriver(this);
            CCatapult__Break(this);
        }
        if (automatic) fireTime = kCatapultNoShot;
        break;
    case EVENT_ACTOR_REMOVED:
        for (int a = 0; a <= 1; a++)
            for (int s = 0; s <= 1; s++) Wheel__ForgetActor(&axles[a].side[s].wheel, sender);
        if (sender == platform) platform = 0;
        if (sender == rider) rider = 0;
        break;
    case EVENT_BLAST: {
        if (automatic && !(health < 0.0f)) {
            BlastEvent* blast = (BlastEvent*)data;
            if (!(DistSq(CActor::pos, blast->pos) >= blast->radius * blast->radius)) {
                health -= blast->power;
                if (!(health >= 0.0f)) {
                    CCatapult__SpawnPieces(this, 0.5f, 1.0f, 1.0f, 2.0f, 1.0f, 1.0f, CActor::pos, vel, rot, "TRK_EXPLODE", "TRK_PART_SMOKE");
                    Hide(1);
                    if (shadow) GroundShadowMgr__HideShadow(gShadows, (GroundShadow*)shadow);
                    CCatapult__HideWeapon(this);
                    CProtagonist__DisableCollision(this);
                    wakeTime = kNeverReached;
                    SendEvent_CatapultSetup(&gEvents, kEventDestroyed, 0, this, 0);
                    if (rider) ((CEnemy*)rider)->health = 0.0f;
                }
            }
        }
        break;
    }
    case kEventHide:
        Hide(1);
        if (shadow) GroundShadowMgr__HideShadow(gShadows, (GroundShadow*)shadow);
        CCatapult__HideWeapon(this);
        break;
    }
}

// Collision box, mass, tyres and suspension from the tuning. At rest the springs of each axle carry its share of the weight.
void CCatapult__ApplyTuning(CCatapult* self)
{
    Mat33 identity;
    identity.SetIdentity();
    Vec3f center(0.0f, (self->tuning.collisionHeight + self->tuning.collisionGroundClearance) * 0.5f,
                 (self->tuning.collisionFrontLength - self->tuning.collisionRearLength) * 0.5f);
    Vec3f half(self->tuning.collisionWidth * 0.5f, (self->tuning.collisionHeight - self->tuning.collisionGroundClearance) * 0.5f,
               (self->tuning.collisionFrontLength + self->tuning.collisionRearLength) * 0.5f);
    Aabb box;
    box.hi = half;
    box.lo = -half;
    SetBox_CatapultSetup(self->box, box);
    SetBoxFrame(self, center, identity);
    SetMassFrame(self, self->tuning.cg, identity);
    float mass = self->tuning.mass, xx = self->tuning.momentOfInertiaXX, yy = self->tuning.momentOfInertiaYY, zz = self->tuning.momentOfInertiaZZ;
    self->mass = mass;
    self->invMass = 1.0f / mass;
    self->inertia.SetDiag(xx, yy, zz);
    self->invInertia.SetDiag(1.0f / xx, 1.0f / yy, 1.0f / zz);
    self->bodySurface = CatapultTuning__ResolveBodySurface(&self->tuning);
    self->undercarriageSurface = CatapultTuning__ResolveUndercarriageSurface(&self->tuning);
    int a;
    for (a = 0; a <= 1; a++) {
        for (int s = 0; s <= 1; s++) {
            self->axles[a].side[s].wheel.SetSuspension(self->tuning.axle[a].suspStiffness, self->tuning.axle[a].suspDamping,
                self->tuning.axle[a].sliderStiffness, self->tuning.axle[a].sliderDamping, self->tuning.axle[a].spinSlideClamp);
            self->axles[a].side[s].wheel.SetDrive(self->axles[a].wheelRadius, self->tuning.axle[a].wheelsInertia,
                self->tuning.axle[a].internalDamping, CatapultTuning__ResolveTread(&self->tuning, a));
        }
    }
    float up[2], z[2], load[2];         // of a front and a rear wheel: slope of the suspension, place before the centre of mass, weight
    for (a = 0; a <= 1; a++) {
        up[a] = MountUp(self->axles[a].side[0].wheel);
        z[a] = MountZ(self->axles[a].side[0].wheel) - Z(self->centerOffset);
    }
    float g = gGravityStrength * 0.5f;
    float k = self->tuning.mass * g / (z[0] - z[1]);
    load[0] = -z[1] * k / up[0];
    load[1] = z[0] * k / up[1];
    for (a = 0; a <= 1; a++) {
        float rest = -load[a] / self->tuning.axle[a].suspStiffness;
        float top = (self->tuning.collisionGroundClearance + 0.1f) / up[a];
        float bottom = -self->tuning.maxExtension / up[a];
        self->axles[a].side[0].wheel.SetTravel(rest, top, bottom);
        self->axles[a].side[1].wheel.SetTravel(rest, top, bottom);
    }
}

// Gives the catapult to the player avatar, or to nobody for 2 and more: input, tension meter and the arm.
void CCatapult__SetDriver(CCatapult* self, unsigned avatar)
{
    unsigned driver = self->avatarIndex;
    if (driver <= 1) {
        if (gWorld->GetLevel() != LEVEL_D_PULT) HideTensionMeter(Player_CatapultSetup(gWorld, driver)->playerIndex);
        CActor__StartAnimation(self, kCatapultAnimReleased, 0, 0, 0);
    }
    self->avatarIndex = avatar;
    if (avatar <= 1) self->pad = PlayerPad(Player_CatapultSetup(gWorld, avatar));
    else self->pad = 0;
    self->hasPad = self->pad != 0;
    driver = self->avatarIndex;
    if (driver <= 1) {
        if (gWorld->GetLevel() != LEVEL_D_PULT) CatapultBar__Create(Player_CatapultSetup(gWorld, driver)->playerIndex);
        CActor__StartAnimation(self, kCatapultAnimMounted, 0, 0, 0);
    }
}
