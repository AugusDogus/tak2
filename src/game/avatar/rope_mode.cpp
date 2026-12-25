// The avatar on a rope: takes a rope or pulls it in, climbs, swings and jumps off. The mode with its only state.
#define OWNS_801411A0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

extern "C" {
extern const F32 lbl_80406F70;                          // pi / 2
extern F32 lbl_80406F8C;                                // 180 / pi
extern const S32 lbl_80407060;                          // kChainWind
extern const S32 lbl_80407084;                          // 0: the contact is not resolved
extern const S32 lbl_80407094;                          // 3: the avatar was moved out of the contact
extern char lbl_8036E1F8[], lbl_8036E278[];             // vtables of AvatarModeRope and AvatarRopeState

void RegisterFloat(AvatarTuning* tuning, F32* value, const char* name, float initial, float min, float max, int)
    asm("AvatarConfig__RegisterFloatSetting");
void RegisterVector(AvatarTuning* tuning, Vec3f* value, const char* name, int, float x, float y, float z, float minX, float minY,
    float minZ, float maxX, float maxY, float maxZ) asm("TunableVec3");
Camera* FindCamera(CameraStack* stack, int type) asm("CameraList__Find");
Vec3f HandWeaponPosition(AvatarWeapons* weapons) asm("AvatarWeapons__GetWeaponPos");
int PlaySound(const char* name, Vec3f* pos, Vec3f* vel, S32* handle) asm("Sound__Play3D");
int PlaySoundAt(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");
float call_sinf(float) asm("sinf");
float call_cosf(float) asm("cosf");

void AvatarModeRope__BeginStep(AvatarModeRope* self);
void AvatarModeRope__Step(AvatarModeRope* self, float dt);
void AvatarModeRope__EndStep(AvatarModeRope* self);
void AvatarModeRope__AfterSteps(AvatarModeRope* self);
void AvatarModeRope__ClimbDown(AvatarModeRope* self, float dt);
void AvatarModeRope__ClimbUp(AvatarModeRope* self, float dt);
void AvatarModeRope__ReleaseRope(AvatarModeRope* self);
void AvatarModeRope__UpdateRopeNodes(AvatarModeRope* self);
int AvatarModeRope__ResolveContact(AvatarModeRope* self, CActor* other, Contact* contact, int arg);
int AvatarModeRope__Retrieve(AvatarModeRope* self, CRope* rope);
int AvatarModeRope__AttachToRope(AvatarModeRope* self, CRope* rope);
int AvatarModeRope__PlaceAvatar(AvatarModeRope* self);
int AvatarModeRope__GetSwingState(AvatarModeRope* self);
int AvatarModeRope__GetRecordSize(AvatarModeRope* self);
void AvatarRopeState__dtor(AvatarRopeState* self, int flags);
}

extern template struct FunctorA<AvatarRopeState>;
extern template struct FunctorB<AvatarRopeState>;

// How the avatar swings, result of AvatarModeRope__GetSwingState, for the scripts.
enum RopeSwing {
    ROPE_FORWARD_NEAR_TOP = 0,          // in the upper part, where the rope hardly swings
    ROPE_FORWARD = 1,
    ROPE_FORWARD_END = 2,               // the turning point
    ROPE_BACKWARD = 3,
    ROPE_BACKWARD_NEAR_TOP = 4,
    ROPE_BACKWARD_END = 5,
    ROPE_NO_SWING = 6
};

// AvatarRopeState::gear
enum { ROPE_CLIMBS_UP = 0, ROPE_STAYS = 1, ROPE_CLIMBS_DOWN = 2 };

// Animations of the avatar on a rope.
enum {
    ANIM_ROPE_GRAB = 0xC00,
    ANIM_ROPE_HANG = 0xC01,
    ANIM_ROPE_UP = 0xC02,
    ANIM_ROPE_DOWN = 0xC03,
    ANIM_ROPE_DOWN_END = 0xC04,
    ANIM_ROPE_SWING = 0xC05,
    ANIM_ROPE_JUMP_OFF = 0xC06,
    ANIM_ROPE_SWING_END = 0xC07
};

// Rows of AvatarInputMap::handlers, by the keys of the default mapping.
enum { INPUT_B = 0, INPUT_JUMP = 4, INPUT_X = 5 };

// CAvatar::nearbyKinds
enum { NEARBY_ROPE = 2 };

enum { HINT_NONE = 0, HINT_SWING_ROPE = 10, HINT_CLIMB_ROPE = 11 };

// Event numbers without a name in game/events.h.
enum { EVENT_ROPE_TAKEN = 0x10A, EVENT_ROPE_LEFT = 0x10B };

// Record of AvatarModeRope::Save. The ropes are saved by their numbers.
struct RopeModeRecord {
    Vec3f handDirection;
    Vec3f footDirection;                // 0x0C
    F32 distance;                       // 0x18
    F32 regrabDelay;
    F32 launchSpeed;                    // 0x20
    F32 savedIterationRate;
    F32 savedCameraDistance;
    F32 headingRate;
    F32 speed;                          // 0x30
    F32 oldDistance;
    F32 retrieveLength;
    F32 footRatio;
    F32 retrieveTime;                   // 0x40
    S32 next;                           // 0x44, CActor::saveKey
    S32 rope;
    S32 lastRope;
    S32 retrieved;                      // 0x50
    S32 footSegment;
    S32 retrieveState;
    S32 retrieveSegment;
    S32 retrieveWait;                   // 0x60
    S16 segment;
    S16 shownSegment;
    S16 oldSegment;                     // 0x68
    unsigned atEnd : 1;
    S32 unk_6C;
};
SIZE_CHECK(RopeModeRecord, 0x70);

static inline int Level() { return gWorld->setup->level; }
static inline Vec3f NodeVelocity(CRope* rope, int i) { return rope->chain.Vel(i); }

AvatarModeRope::AvatarModeRope(CAvatar* avatar) : AvatarMode(avatar), state(avatar, this)
{
    next = 0;
    rope = 0;
    unk_80 = 0;
    unk_74 = 0.0f;
    unk_84 = 4.0f;
    retrieved = 0;
    heading = 0.0f;
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_RopeLaunch, "RopeLaunch", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_RopeSwingState, "RopeSwingState", this, 0);
}

// Destructor of AvatarModeRope; that of the state is not declared.
extern "C" void AvatarModeRope__dtor(AvatarModeRope* self, int flags)
{
    OFF(char*, self, 4) = lbl_8036E1F8;
    if (self->sound) SfxLoop__Stop(&self->sound);
    AvatarRopeState__dtor(&self->state, 2);
    if (flags & 1) Heap_Delete(self);
}

void AvatarModeRope::Init()
{
    RegisterVector(&avatar->tuning, &RopeRetrievePos, "RopeRetrievePos", 0, 0.0f, 0.35f, 0.3f, -1.5f, 0.0f, -0.5f, 1.5f, 2.0f,
        1.5f);
    RegisterFloat(&avatar->tuning, &RopeRetrieveRadius, "RopeRetrieveRadius", 0.5f, 0.0f, 2.0f, 0);
    RegisterFloat(&avatar->tuning, &RopeRetrieveRate, "RopeRetrieveRate", 3.0f, 0.0f, 5.0f, 0);
    RegisterVector(&avatar->tuning, &RopeGrabPos, "RopeGrabPos", 0, 0.0f, 0.7f, 0.0f, -1.5f, 0.0f, -0.5f, 1.5f, 2.0f, 1.5f);
    RegisterFloat(&avatar->tuning, &RopeGrabRadius, "RopeGrabRadius", 0.2f, 0.0f, 1.0f, 0);
    RegisterVector(&avatar->tuning, &RopeFootPos, "RopeFootPos", 0, 0.0f, 0.0f, 0.0f, -1.5f, 0.0f, -0.5f, 1.5f, 2.0f, 1.5f);
    RegisterFloat(&avatar->tuning, &RopeMaxHeadingRate, "RopeMaxHeadingRate", 3.0f, 0.0f, 5.0f, 0);
    RegisterFloat(&avatar->tuning, &RopeMaxAscentRate, "RopeMaxAscentRate", 1.0f, 0.0f, 5.0f, 0);
    RegisterFloat(&avatar->tuning, &RopeMaxDescentRate, "RopeMaxDescentRate", 2.5f, 0.0f, 5.0f, 0);
    RegisterFloat(&avatar->tuning, &RopeSlipperyMaxAscentRate, "RopeSlipperyMaxAscentRate", -0.2f, -5.0f, 5.0f, 0);
    RegisterFloat(&avatar->tuning, &RopeSlipperySlipRate, "RopeSlipperySlipRate", 1.0f, 0.0f, 5.0f, 0);
    RegisterFloat(&avatar->tuning, &RopeSlipperyMaxDescentRate, "RopeSlipperyMaxDescentRate", 2.5f, 0.0f, 5.0f, 0);
    RegisterFloat(&avatar->tuning, &RopeTargetSnapAngle, "RopeTargetSnapAngle", 0.2f, 0.0f, lbl_80406F70, 0);
    sound = 0;
    state.AvatarRopeState::Init();
}

void AvatarModeRope::TuningChanged() {}
int AvatarModeRope::AcceptsStart(Vec3f* pos, float heading) { return 0; }
void AvatarModeRope::Place(Vec3f* pos, float heading) {}
int AvatarModeRope::WantsControl() { return next != 0; }

static inline void SetIgnoredRope(CAvatar* avatar, CRope* rope)
{
    avatar->ignoreActor = rope;
    if (rope) rope->deathEvents |= EVENT_TO_AVATARS;
}
static inline void SetShotDirection(CAvatar* avatar, Vec3f direction) { avatar->weapons.shotDirection = direction; }

// Takes the rope: sets the follow camera 3.5 behind and 1.85 above the avatar, puts away the item in the hand and shows
// the hint.
AvatarState* AvatarModeRope::Begin()
{
    CCameraMgr* view = avatar->camera;
    if (view->stack.CurrentId() == kFollowCam) {
        FollowCamera* camera = (FollowCamera*)FindCamera(&view->stack, kFollowCam);
        savedCameraDistance = camera->defaultDistance;
        savedCameraHeight = camera->defaultHeight;
        FollowCamera__SetDistance(camera, 0, -3.5f, 1.0f);
        FollowCamera__SetHeight(camera, 0, 1.85f);
    }
    rope = next;
    CProtagonist__AttachTo(avatar, rope);
    AvatarModeRope__PlaceAvatar(this);
    avatar->angVel.Zero();
    // At least 1500 constraint passes per second while the avatar hangs on the rope.
    RopeChain* chain = &rope->chain;
    float rate = chain->iterationRate;
    unk_88 = rate;
    if (!(rate >= 1500.0f)) chain->iterationRate = 1500.0f;
    state.AvatarRopeState::Begin();
    SetIgnoredRope(avatar, rope);
    AvatarInventory* inventory = avatar->inventory;
    if (inventory->handItem) {
        int flags = inventory->defs[inventory->handItem].flags;
        if (flags & 0x20) {             // a weapon with a target
            Vec3f none(0.0f, 0.0f, 0.0f);
            SetShotDirection(avatar, none);
            avatar->weapons.hasTarget = 0;
            fn_8011E644((char*)&avatar->weapons);
        } else if (flags & 0x40) {      // an object that is carried
            CActor* carried = avatar->carried;
            if (carried) {
                Vec3f& pos = carried->pos;
                pos = HandWeaponPosition(&avatar->weapons);
                avatar->carried->Actor_v11(0);
            }
            AvatarInventory__ClearHand(avatar->inventory, AVATAR_ITEM_NONE);
        }
    }
    if (!(gLevels[Level()].flags & LEVEL_DINKY_GAME)) {
        if (rope->pump) CGameMgr__ShowHint((char*)&gGame->hints, HINT_SWING_ROPE, 0.0f, 0);
        else CGameMgr__ShowHint((char*)&gGame->hints, HINT_CLIMB_ROPE, 0.0f, 0);
    }
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | EVENT_ROPE_TAKEN, 0, avatar, 0);
    return &state;
}

// Gives the follow camera its old distances, also when the reverse camera of the scripts looks at the avatar.
// One variable holds the view and then the camera: with two the compiler swaps the registers.
static inline void RestoreCamera(void* viewOrCamera, AvatarModeRope* self)
{
    CameraStack* stack;
    switch (((CCameraMgr*)viewOrCamera)->stack.CurrentId()) {
    case kUserCam:
        if (((UserCamera*)FindCamera(&((CCameraMgr*)viewOrCamera)->stack, kUserCam))->mode != kUserCamReverse) return;
        stack = &((CCameraMgr*)viewOrCamera)->stack;
        break;
    case kFollowCam:
        stack = &((CCameraMgr*)viewOrCamera)->stack;
        break;
    default:
        return;
    }
    viewOrCamera = FindCamera(stack, kFollowCam);
    FollowCamera__SetDistance(viewOrCamera, 0, self->savedCameraDistance, 1.0f);
    FollowCamera__SetHeight(viewOrCamera, 0, self->savedCameraHeight);
}

void AvatarModeRope::End()
{
    AvatarModeRope__ReleaseRope(this);
    SfxLoop__Stop(&sound);
    AvatarRopeState__StopSound((char*)&state);
    CGameMgr__ShowHint((char*)&gGame->hints, HINT_NONE, 0.0f, 0);
    RestoreCamera(avatar->camera, this);
    CAvatar__SetNoCollideActor((char*)avatar, 0);
    avatar->ignoreActor = 0;
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | EVENT_ROPE_LEFT, 0, avatar, 0);
}

AvatarState* AvatarModeRope::Continue() { return &state; }

static inline void ReleaseRetrieved(AvatarModeRope* self)
{
    if (self->retrieved) {
        CRope__OnReleased((char*)(CRope*)self->retrieved);
        self->retrieved = 0;
    }
}

// Counts down the time until the last rope can be taken again, and lets go of a rope that is no longer pulled in.
void AvatarModeRope::Update(F32 dt)
{
    if (unk_74 != 0.0f) {
        unk_74 -= dt;
        if (unk_74 < 0.0f) unk_74 = 0.0f;
    }
    if (retrieveState > 0) {
        retrieveState--;
        if (retrieveState == 0) ReleaseRetrieved(this);
    }
}

extern "C" {
// Remembers the place on the rope at the start of a step.
void AvatarModeRope__BeginStep(AvatarModeRope* self)
{
    self->oldSegment = self->segment;
    self->oldDistance = self->distance;
}

// A step: turns the avatar and climbs, then puts it to its place on the rope.
void AvatarModeRope__Step(AvatarModeRope* self, float dt)
{
    if (Level() == LEVEL_D_VINE) self->avatar->yaw = WrapPi(self->heading + self->headingRate * dt);
    else self->avatar->yaw = WrapPi(self->avatar->stepYaw + self->headingRate * dt);
    self->unk_A8 = 0;
    if (self->speed > 0.0f) AvatarModeRope__ClimbUp(self, dt);
    else if (self->speed < 0.0f) AvatarModeRope__ClimbDown(self, dt);
    AvatarModeRope__PlaceAvatar(self);
}

// End of a step: the avatar gets the velocity of its rope segment. At the lower end it lets go of the rope.
void AvatarModeRope__EndStep(AvatarModeRope* self)
{
    if (self->unk_A8 != 0) {
        self->next = 0;
        return;
    }
    AvatarModeRope__UpdateRopeNodes(self);
    self->avatar->vel = NodeVelocity(self->rope, self->segment);
}

// Makes the rope creak when the swing state changes.
void AvatarModeRope__AfterSteps(AvatarModeRope* self)
{
    int swing = AvatarModeRope__GetSwingState(self);
    if (swing == self->unk_60) return;
    if (!Sound__IsHandlePlaying(self->sound)) {
        S32* sound = &self->sound;
        SfxLoop__Stop(sound);
        CAvatar* avatar = self->avatar;
        PlaySound("rope_creaks", &avatar->CActor::pos, &avatar->vel, sound);
    }
    self->unk_60 = swing;
}

// Climbs down for a time. At the end of the rope the avatar stays where it was and unk_A8 is set.
void AvatarModeRope__ClimbDown(AvatarModeRope* self, float dt)
{
    self->segment = self->oldSegment;
    self->distance = self->oldDistance - self->speed * dt;
    float length = (self->rope->chain.Pos(self->segment) - self->rope->chain.Pos(self->segment - 1)).Ref().Length();
    while (self->distance > length) {
        if (self->segment >= self->rope->chain.Count() - 1) {
            self->unk_A8 = 1;
            self->segment = self->oldSegment;
            self->distance = self->oldDistance;
            return;
        }
        self->distance -= length;
        self->segment++;
        length = (self->rope->chain.Pos(self->segment) - self->rope->chain.Pos(self->segment - 1)).Ref().Length();
    }
}

// Climbs up for a time, at most to the start of the first segment.
void AvatarModeRope__ClimbUp(AvatarModeRope* self, float dt)
{
    self->distance = self->oldDistance - self->speed * dt;
    self->segment = self->oldSegment;
    while (self->distance < 0.0f) {
        if (self->segment == 1) {
            self->distance = 0.0f;
            return;
        }
        short i = --self->segment;
        CRope* rope = self->rope;
        self->distance = self->distance + (rope->chain.Pos(i) - rope->chain.Pos(i - 1)).Length();
    }
}

// Lets go of the rope, which cannot be taken again for a second.
void AvatarModeRope__ReleaseRope(AvatarModeRope* self)
{
    self->segment = -1;
    AvatarModeRope__UpdateRopeNodes(self);
    self->rope->chain.iterationRate = self->unk_88;
    self->unk_74 = 1.0f;
    self->unk_80 = (int)(CRope*)self->rope;
    CProtagonist__AttachTo(self->avatar, 0);
    CRope__OnReleased((char*)(CRope*)self->rope);
    self->rope = 0;
    self->next = 0;
    self->avatar->ignoreActor = 0;
}

static inline U32 ControlMask(DynamicBoneChain& chain, int i)
{
    if (i >= 0 && i < chain.count) return chain.nodes[i].controlMask;
    return 0;
}

// Tells the simulation where the avatar hangs: there is no wind on the rope above it, and the node at the feet weighs 20
// instead of 1.
void AvatarModeRope__UpdateRopeNodes(AvatarModeRope* self)
{
    if (!self->rope) return;
    if (self->segment == self->unk_6C) return;
    self->unk_6C = self->segment;
    for (int i = 1; i < self->segment; i++) {
        U32 mask = ControlMask(self->rope->chain, i);
        mask &= ~lbl_80407060;
        self->rope->chain.SetControlMask(i, mask);
        self->rope->chain.SetMass(i, 1.0f);
    }
    for (int i = self->segment; i < self->rope->chain.Count(); i++) {
        U32 mask = ControlMask(self->rope->chain, i);
        mask |= lbl_80407060;
        self->rope->chain.SetControlMask(i, mask);
        if (i == self->unk_68) self->rope->chain.SetMass(i, 20.0f);
        else self->rope->chain.SetMass(i, 1.0f);
    }
}

// Contact of the avatar while it hangs on the rope: moves it out along the normal, pulls the rope to its hands and
// feet, and finds its new place on the rope.
int AvatarModeRope__ResolveContact(AvatarModeRope* self, CActor* other, Contact* contact, int arg)
{
    F32 t;
    Vec3f point, normal;
    if (!CAvatar__NeedsPushOut(self->avatar, (char*)other, &contact, arg, &t) || !Contact__GetPlane(contact, &point, &normal))
        return lbl_80407084;
    F32 depthA, depthB;
    Contact__GetDepths(contact, &point, &normal, &depthA, &depthB);
    float push = 0.001f;
    if (self->avatar == contact->b) {
        Negate(normal);
        if (t >= 0.0f) push += (1.0f - t) * depthB;
        else push += depthB - t * depthA;
    } else {
        if (t >= 0.0f) push += (1.0f - t) * depthA;
        else push += depthA - t * depthB;
    }
    self->avatar->CActor::pos += normal * push;
    self->avatar->Actor_v17();
    if (self->segment < self->rope->chain.Count() - 1) {
        Vec3f feet = self->RopeFootPos * self->avatar->rot + self->avatar->CActor::pos;
        CRope__BendTo(self->rope, &feet, self->unk_68);
    }
    {
        Vec3f hands = self->RopeGrabPos * self->avatar->rot + self->avatar->CActor::pos;
        CRope__BendTo(self->rope, &hands, self->segment);
        Vec3f hit;
        F32 fraction;
        int segment = CRope__FindLinkNear(self->rope, &hands, &hit, &fraction, self->RopeGrabRadius);
        if (!segment) {
            self->segment = 1;
            self->distance = 0.0f;
        } else {
            self->segment = segment;
            self->distance = fraction
                * (self->rope->chain.Pos(self->segment) - self->rope->chain.Pos(self->segment - 1)).Length();
        }
    }
    AvatarModeRope__PlaceAvatar(self);
    return lbl_80407094;
}

static inline bool HasGuise(AvatarInventory* inventory)
{
    bool has = true;
    if (!inventory->guise) has = false;
    return has;
}

// Pulls in a rope, unless the avatar wears a guise or has just let go of this rope.
int AvatarModeRope__TryRetrieve(AvatarModeRope* self, CRope* rope)
{
    if (HasGuise(self->avatar->inventory)) return 0;
    if ((int)rope == self->unk_80 && self->unk_74 != 0.0f) return 0;
    return AvatarModeRope__Retrieve(self, rope);
}

// A direction in the frame of m.
static inline Vec3f ToLocal(const Vec3f& v, const Mtx33& m)
{
    return Vec3f(v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2],
                 v.x * m.m[3] + v.y * m.m[4] + v.z * m.m[5],
                 v.x * m.m[6] + v.y * m.m[7] + v.z * m.m[8]);
}
static inline void Creak(AvatarModeRope* self)
{
    if (!Sound__IsHandlePlaying(self->sound)) {
        S32* sound = &self->sound;
        SfxLoop__Stop(sound);
        PlaySound("rope_creaks", &self->avatar->CActor::pos, &self->avatar->vel, sound);
    }
}

// Pulls a rope to the avatar. The first call finds the rope near RopeRetrievePos; the next ones shorten the way to the
// hands and feet by RopeRetrieveRate until it is 0; the call after that takes the rope. Returns 0 if there is no rope to
// pull or it is lost.
int AvatarModeRope__Retrieve(AvatarModeRope* self, CRope* rope)
{
    if (rope->unk_610) {
        if (rope != self->retrieved) {
            Vec3f probe = self->RopeRetrievePos * self->avatar->rot + self->avatar->CActor::pos;
            Vec3f hit;
            F32 fraction;
            int segment = CRope__FindLinkNear(rope, &probe, &hit, &fraction, self->RopeRetrieveRadius);
            if (segment > 0 && segment < rope->chain.Count() - 1) {
                self->unk_C0 = segment;
                self->retrieved = rope;
                Vec3f local = ToLocal(hit - self->avatar->CActor::pos, self->avatar->rot);
                self->unk_CC = local - self->RopeGrabPos;
                self->retrieveLength = self->unk_CC.Length();
                if (IsZero(self->retrieveLength, 1.0f)) self->unk_CC.Set(0.0f, 0.0f, 1.0f);
                else self->unk_CC *= 1.0f / self->retrieveLength;
                self->unk_D8 = local - self->RopeFootPos;
                float length = self->unk_D8.Length();
                if (IsZero(length, 1.0f)) self->unk_D8 = self->unk_CC;
                else self->unk_D8 *= 1.0f / length;
                if (IsZero(self->retrieveLength, length)) self->unk_B8 = 1.0f;
                else self->unk_B8 = length / self->retrieveLength;
                self->retrieveState = 2;
                self->retrieveTime = gTime.time;
                self->unk_C4 = 0;
                CRope__ReleaseAttach(self->retrieved);
                Creak(self);
                return 1;
            }
        } else {
            if (self->unk_C4 == 0) {
                float now = gTime.time;
                self->retrieveLength -= self->RopeRetrieveRate * (now - self->retrieveTime);
                self->retrieveTime = now;
                if (!(self->retrieveLength > 0.0f)) {
                    self->retrieveLength = 0.0f;
                    self->unk_C4 = 2;
                }
            }
            {
                CRope* pulled = self->retrieved;
                Vec3f hands = (self->RopeGrabPos + self->unk_CC * self->retrieveLength) * self->avatar->rot
                    + self->avatar->CActor::pos;
                self->unk_C0 = CRope__BendTo(pulled, &hands, self->unk_C0);
            }
            if (self->unk_C0 >= 0) {
                {
                    CRope* pulled = self->retrieved;
                    Vec3f feet = (self->RopeFootPos + self->unk_D8 * (self->unk_B8 * self->retrieveLength)) * self->avatar->rot
                        + self->avatar->CActor::pos;
                    CRope__BendTo(pulled, &feet, self->unk_C0);
                }
                if (self->unk_C4 == 0 || --self->unk_C4 != 0) {
                    self->retrieveState = 2;
                    return 1;
                }
                if (AvatarModeRope__AttachToRope(self, self->retrieved)) {
                    self->retrieved = 0;
                    self->retrieveState = 0;
                    Creak(self);
                    return 1;
                }
            }
            CRope__OnReleased((char*)(CRope*)self->retrieved);
            self->retrieved = 0;
            self->retrieveState = 0;
        }
    }
    return 0;
}

// Takes a rope at the place nearest to the hands, not below the segment that was pulled in when that is the last one.
int AvatarModeRope__AttachToRope(AvatarModeRope* self, CRope* rope)
{
    Vec3f hands = self->RopeGrabPos * self->avatar->rot + self->avatar->CActor::pos;
    Vec3f hit;
    F32 fraction;
    int segment = CRope__FindLinkNear(rope, &hands, &hit, &fraction, self->RopeGrabRadius);
    if (segment == rope->chain.count - 1 && segment > self->unk_C0) {
        segment = self->unk_C0;
        fraction = 1.0f;
    }
    if (segment == 0) return 0;
    self->segment = segment;
    self->next = rope;
    float length = (rope->chain.Pos(self->segment) - rope->chain.Pos(self->segment - 1)).Length();
    self->distance = fraction * length;
    self->unk_68 = self->segment;
    return 1;
}

static inline void GetDirection(RopeChain* chain, int i, Vec3f& direction) { BoneChain__GetLinkDirection(chain, i, &direction); }
static inline void SetRight(Mtx33& m, const Vec3f& v) { m.m[0] = v.x; m.m[1] = v.y; m.m[2] = v.z; }
static inline void SetUp(Mtx33& m, const Vec3f& v) { m.m[3] = v.x; m.m[4] = v.y; m.m[5] = v.z; }
static inline void SetFwd(Mtx33& m, const Vec3f& v) { m.m[6] = v.x; m.m[7] = v.y; m.m[8] = v.z; }

// Puts the avatar to its place on the rope: upright along the line from its feet to its hands, turned to its heading.
int AvatarModeRope__PlaceAvatar(AvatarModeRope* self)
{
    Vec3f up;
    GetDirection(&self->rope->chain, self->segment, up);
    Negate(up);
    RopeChain* chain = &self->rope->chain;
    Vec3f hands = chain->Pos(self->segment - 1) - up * self->distance;
    if (self->segment < chain->count - 1) {
        Vec3f feet = hands + (self->RopeFootPos - self->RopeGrabPos) * self->avatar->rot;
        Vec3f nearest;
        F32 fraction;
        BoneChain__FindNearestPointFrom(chain, &feet, &nearest, (int*)&self->unk_68, &fraction);
        if (self->unk_68 > self->segment) {
            nearest = hands - nearest;
            if (Normalize(nearest)) up = nearest;
        } else {
            self->unk_68 = self->segment;
        }
    } else {
        self->unk_68 = self->segment;
    }
    Vec3f heading;
    float sine = sinf(self->avatar->yaw);
    float cosine = cosf(self->avatar->yaw);
    heading.x = sine;
    SetY(heading, 0.0f);
    heading.z = cosine;
    if (!(Y(up) >= 0.0f)) Negate(heading);
    Vec3f forward(heading.x * Y(up), -heading.x * up.x - heading.z * Z(up), heading.z * Y(up));
    NormFast(forward);
    if (!(Dot(forward, heading) >= 0.0f)) Negate(forward);
    CAvatar* avatar = self->avatar;
    SetRight(avatar->rot, Cross(up, forward));
    SetUp(self->avatar->rot, up);
    SetFwd(self->avatar->rot, forward);
    self->avatar->CActor::pos = hands - self->RopeGrabPos * self->avatar->rot;
}

// Jumps off with 5 units per second: to another rope within 60 degrees of the heading, else straight ahead. In the vine
// climb the avatar jumps to the side of the stick.
void RopeLaunch(AvatarModeRope* self)
{
    AddY(self->avatar->vel, self->unk_84);
    Vec3f pos = self->avatar->CActor::pos;
    float yaw = WrapPiN(self->avatar->yaw);
    if (self->avatar->nearbyKinds & NEARBY_ROPE) {
        int n = self->avatar->nearby.count;
        for (int i = 0; i < n; i++) {
            CActor* actor = self->avatar->nearby[i];
            if (!IsType(actor, kClass_Rope)) continue;
            if (self->rope == actor) continue;
            Vec3f at = actor->pos;
            F32 heading;
            Camera__TryComputeHeadingBetweenXZPoints(&pos, at.x, at.z, &heading);
            heading = heading * lbl_80406F88;
            float turn = WrapPiN(heading - yaw);
            if (Abs(turn) < Rad(60.0f)) {
                self->avatar->yaw = heading;
                float z = self->avatar->vel.z;
                self->avatar->vel.z = call_cosf(heading) * 5.0f + z;
                float x = self->avatar->vel.x;
                self->avatar->vel.x = call_sinf(heading) * 5.0f + x;
                self->next = 0;
                return;
            }
        }
    }
    if (Level() == LEVEL_D_VINE) {
        F32 side;
        F32 stickY;
        CAvatar__GetStick(self->avatar, &side, &stickY);
        if (!(side >= 0.0f)) side = -1.0f;
        else side = 1.0f;
        self->avatar->yaw -= side * lbl_80406F70;
        self->avatar->vel.z = 0.0f;
        self->avatar->vel.x = -side * 5.0f;
    } else {
        self->avatar->vel.z = call_cosf(yaw) * 5.0f;
        self->avatar->vel.x = call_sinf(yaw) * 5.0f;
    }
    self->next = 0;
}

void RopeSwingState(AvatarModeRope* self)
{
    int swing = AvatarModeRope__GetSwingState(self);
    AvatarSetScriptVarFloat(self->avatar, "swingState", (float)swing, 0);
}

// How the avatar swings, a RopeSwing. While it climbs it does not swing. A turning point is where the rope hangs more
// than 30 degrees from the vertical and moves with less than 1 unit per second.
int AvatarModeRope__GetSwingState(AvatarModeRope* self)
{
    if (!self->state.stopped) return ROPE_NO_SWING;
    int old = AvatarGetScriptVarInt((char*)(CAvatar*)self->avatar, "curSwingState", 0);
    Vec3f face, vel, above, whole;
    above = self->rope->chain.Pos(0) - self->rope->chain.Pos(self->segment);
    float slope = Atan2N(LenXZ(above), above.y) * lbl_80406F8C;
    RopeChain* chain = &self->rope->chain;
    whole = chain->Pos(0) - chain->Pos(chain->count - 1);
    float aboveSq = LenSq(above);
    float wholeSq = LenSq(whole);
    float sine = sinf(self->avatar->yaw);
    float cosine = cosf(self->avatar->yaw);
    face.Set(sine, 0.0f, cosine);
    vel = NodeVelocity(self->rope, self->segment);
    float forward = Dot(face, vel);
    float speed = LenXZ(vel);
    int swing;
    if (!(aboveSq >= wholeSq * 0.6f) && old != ROPE_FORWARD && old != ROPE_BACKWARD) {
        swing = forward <= 0.0f ? ROPE_BACKWARD_NEAR_TOP : ROPE_FORWARD_NEAR_TOP;
    } else if (!(slope <= 30.0f) && !(speed >= 1.0f)) {
        swing = old == ROPE_FORWARD ? ROPE_FORWARD_END : ROPE_BACKWARD_END;
    } else if (old != ROPE_FORWARD_NEAR_TOP && old != ROPE_BACKWARD_NEAR_TOP) {
        swing = ROPE_BACKWARD;
        if (!(forward <= 0.0f)) swing = ROPE_FORWARD;
    } else {
        swing = forward <= 0.0f ? ROPE_BACKWARD_NEAR_TOP : ROPE_FORWARD_NEAR_TOP;
    }
    return swing;
}
}

// Damage while the avatar hangs on the rope. A deadly hit makes it jump off.
void AvatarModeRope::Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power)
{
    if (avatar->healthState > 2) return;
    switch (kind) {
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 68:
        break;
    default:
        return;
    }
    if (!(avatar->health - power > 0.0f)) {
        unk_74 = 10.0f;
        AvatarRopeState__LockClimb((char*)&state);
    } else {
        CAvatar__AdjustHealth(avatar, -power);
        CAvatar__Say((char*)(CAvatar*)avatar, "hit_grunt", 1.0f);
    }
}

extern "C" int AvatarModeRope__GetRecordSize(AvatarModeRope* self) { return sizeof(RopeModeRecord); }

int AvatarModeRope::GetSaveSize() { return AvatarModeRope__GetRecordSize(this); }

int AvatarModeRope::Save(void* data, int save)
{
    RopeModeRecord* record = (RopeModeRecord*)data;
    if (save != 0) {
        record->handDirection = unk_CC;
        record->footDirection = unk_D8;
        record->distance = distance;
        record->regrabDelay = unk_74;
        record->launchSpeed = unk_84;
        record->savedIterationRate = unk_88;
        record->savedCameraDistance = savedCameraDistance;
        record->headingRate = headingRate;
        record->speed = speed;
        record->oldDistance = oldDistance;
        record->retrieveLength = retrieveLength;
        record->footRatio = unk_B8;
        record->retrieveTime = retrieveTime;
        record->next = 0;
        record->rope = 0;
        record->lastRope = 0;
        record->retrieved = 0;
        record->footSegment = unk_68;
        record->retrieveState = retrieveState;
        record->retrieveSegment = unk_C0;
        record->retrieveWait = unk_C4;
        record->segment = segment;
        record->shownSegment = unk_6C;
        record->oldSegment = oldSegment;
        record->atEnd = unk_A8;
        if (next) record->next = next->saveKey;
        if (rope) record->rope = rope->saveKey;
        if (unk_80) record->lastRope = ((CRope*)unk_80)->saveKey;
        if (retrieved) record->retrieved = retrieved->saveKey;
    } else {
        unk_CC = record->handDirection;
        unk_D8 = record->footDirection;
        distance = record->distance;
        unk_74 = record->regrabDelay;
        unk_84 = record->launchSpeed;
        unk_88 = record->savedIterationRate;
        savedCameraDistance = record->savedCameraDistance;
        headingRate = record->headingRate;
        speed = record->speed;
        oldDistance = record->oldDistance;
        retrieveLength = record->retrieveLength;
        unk_B8 = record->footRatio;
        retrieveTime = record->retrieveTime;
        unk_68 = record->footSegment;
        retrieveState = record->retrieveState;
        unk_C0 = record->retrieveSegment;
        unk_C4 = record->retrieveWait;
        segment = record->segment;
        unk_6C = record->shownSegment;
        oldSegment = record->oldSegment;
        unk_A8 = record->atEnd;
        if (record->next) next = (CRope*)CActorMgr__FindBySaveKey(record->next);
        if (record->rope) rope = (CRope*)CActorMgr__FindBySaveKey(record->rope);
        if (record->lastRope) unk_80 = (int)CActorMgr__FindBySaveKey(record->lastRope);
        if (record->retrieved) retrieved = (CRope*)CActorMgr__FindBySaveKey(record->retrieved);
        AvatarModeRope__Retrieve(this, next);
        Begin();
    }
    return AvatarModeRope::GetSaveSize();
}

AvatarRopeState::AvatarRopeState(CAvatar* avatar, AvatarModeRope* mode)
    : AvatarState(avatar),
      mode(mode),
      on_F8(this, &AvatarRopeState::On_80145D90),
      on_108(this, &AvatarRopeState::On_80145D9C),
      on_118(this, &AvatarRopeState::On_801825BC),
      on_128(this, &AvatarRopeState::On_80145DC4),
      on_138(this, &AvatarRopeState::On_80146380),
      on_148(this, &AvatarRopeState::On_80145DFC),
      on_158(this, &AvatarRopeState::On_80145E00)
{
    sound = 0;
}

// Destructor of AvatarRopeState, which the class does not declare.
extern "C" void AvatarRopeState__dtor(AvatarRopeState* self, int flags)
{
    OFF(char*, self, 4) = lbl_8036E278;
    if (self->sound) SfxLoop__Stop(&self->sound);
    if (flags & 1) Heap_Delete(self);
}

void AvatarRopeState::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[INPUT_JUMP][0] = &on_F8;
    map.handlers[INPUT_X][0] = &on_108;
    map.handlers[INPUT_X][1] = &on_118;
    map.handlers[INPUT_B][0] = &on_128;
    map.stick = &on_138;
}

// Grabs the rope. The avatar swings at once if B is held and the rope allows it; later the button for that is X.
void AvatarRopeState::Begin()
{
    int swings = 0;
    CAvatar__StartAnimation(avatar, ANIM_ROPE_GRAB, 0, 0, 0, 1);
    AnimPlayer__SetRate((char*)&avatar->ts->players[0], 1.0f);
    CAvatar__SetInputMap(avatar, &inputs);
    if (mode->rope->pump && CAvatar__IsInputHeld((char*)(CAvatar*)avatar, INPUT_B)) swings = 1;
    stopped = swings;
    locked = 0;
    gear = ROPE_STAYS;
    avatar->tripFlags &= ~4;
    PlaySoundAt("grab_object", avatar, 0);
}

void AvatarRopeState::Think() { AvatarRopeState__Swing((int)this); }

static inline int CurrentAnimation(CAvatar* avatar) { return avatar->ts->threads[TS_THREAD_ANIM]->label; }

// Starts the animation for what the avatar does on the rope.
void AvatarRopeState::BeginStep(F32 dt)
{
    AvatarModeRope__BeginStep(mode);
    CAvatar* a = avatar;
    int anim = CurrentAnimation(a);
    if (locked) {
        a->tripFlags |= 4;
        anim = ANIM_ROPE_JUMP_OFF;
    } else if (stopped) {
        anim = ANIM_ROPE_SWING;
    }
    switch (anim) {
    case ANIM_ROPE_HANG:
    case ANIM_ROPE_UP:
    case ANIM_ROPE_DOWN:
    case ANIM_ROPE_DOWN_END:
    case ANIM_ROPE_SWING_END:
        if (gear == ROPE_CLIMBS_UP) anim = ANIM_ROPE_UP;
        else if (gear == ROPE_CLIMBS_DOWN) anim = ANIM_ROPE_DOWN;
        else if (anim == ANIM_ROPE_DOWN || anim == ANIM_ROPE_DOWN_END) anim = ANIM_ROPE_DOWN_END;
        else anim = ANIM_ROPE_HANG;
        break;
    case ANIM_ROPE_SWING:
        if (!stopped) anim = ANIM_ROPE_SWING_END;
        break;
    }
    if (anim != CurrentAnimation(avatar)) CAvatar__StartAnimation(avatar, (U16)anim, 1, 0, 0, 1);
}

void AvatarRopeState::Step(F32 dt) { AvatarModeRope__Step(mode, dt); }
void AvatarRopeState::EndStep(F32 dt) { AvatarModeRope__EndStep(mode); }
void AvatarRopeState::AfterSteps() { AvatarModeRope__AfterSteps(mode); }
int AvatarRopeState::AvatarState_v16(CActor* other, Contact* contact, int arg) { return AvatarModeRope__ResolveContact(mode, other, contact, arg); }
