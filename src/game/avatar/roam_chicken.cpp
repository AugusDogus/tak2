// AvatarRoamChicken: the avatar in the chicken suit flaps, glides and drops eggs.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/query.h"
#include "math/geom.h"

extern "C" {
int PlayFollowingSound(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");
}

extern template struct FunctorA<AvatarRoamChicken>;
extern template struct FunctorB<AvatarRoamChicken>;
extern template struct LazyValue<AvatarRoamChicken, F32>;

enum { kWeaponEgg = 0x36 };             // WeaponDef::type
enum { kPartEgg = 10, kPartHandRight = 1 }; // AvatarWeapons::hand

// AvatarRoamChicken::flags
const U32 kGliding = 0x80000000;        // has stopped flapping
const U32 kCameraMoved = 0x40000000;    // the camera settings are changed
const U32 kOnGround = 0x20000000;
const U32 kEggFalling = 0x10000000;     // the sound of the egg on the ground is due
const U32 kCameraHeld = 0x08000000;     // the button of AvatarRoamChicken__CameraPressed is held

AvatarRoamChicken::AvatarRoamChicken(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      onStick(this, &AvatarRoamChicken::OnStick),
      onDropEgg(this, &AvatarRoamChicken::OnDropEgg),
      onFlap(this, &AvatarRoamChicken::OnFlap),
      onFlapReleased(this, &AvatarRoamChicken::OnFlapReleased),
      onJump(this, &AvatarRoamChicken::OnJump),
      onCameraPressed(this, &AvatarRoamChicken::OnCameraPressed),
      onCameraReleased(this, &AvatarRoamChicken::OnCameraReleased)
{
}

// Installs the handlers and makes the lift the value of CAvatar::chickenMeter.
void AvatarRoamChicken::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &onDropEgg;
    map.handlers[AVATAR_INPUT_R][AVATAR_INPUT_PRESSED] = &onCameraPressed;
    map.handlers[AVATAR_INPUT_R][AVATAR_INPUT_RELEASED] = &onCameraReleased;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJump;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &onFlapReleased;
    map.stick = &onStick;
    glide.Init(this, &AvatarRoamChicken::ComputeGlide);
    avatar->chickenMeter = &glide;
    effect = 0;
    flags &= ~kCameraMoved;
    for (int i = 0; i < 15; i++) avatar->chickenCounts[i] = 0;
    unk_1C8 = 0;
    liftGoal = 0.0f;
    liftNow = 0.0f;
    lift = 0.0f;
    flapTimer = 0.5f;
    avatar->chickenMeter->Set(&lift);
}

// The air resistance at which the avatar falls with the speed of the setting.
void AvatarRoamChicken::TuningChanged()
{
    AvatarTuning& body = avatar->tuning;
    AvatarRoamTuning& tuning = mode->tuning;
    flapDrag = body.Gravity / tuning.MinDescentSpeed;
    glideDrag = body.Gravity / tuning.ChickenGlideDescentSpeed;
}

static inline void SetShotDirection(AvatarWeapons& weapons, Vec3f direction) { weapons.shotDirection = direction; }

extern "C" {
// Drops an egg, at most one per second and only in the air. It is a projectile of the weapon inventory, shot forwards.
void AvatarRoamChicken__DropEgg(AvatarRoamChicken* self)
{
    if (gTime.mode != Clock::kPaused && self->mode->onGround == 0 && self->eggCooldown == 0.0f) {
        Vec3f direction(0.0f, 0.0f, 4.25f);
        PlayFollowingSound("egg_squirt1", self->avatar, 0);
        int hand = kPartEgg;
        WeaponInventory__Add(&self->avatar->weapons.inventory, kWeaponEgg);
        AvatarWeapons* weapons = &self->avatar->weapons;
        WeaponInventory__Select(&weapons->inventory, kWeaponEgg);
        weapons->hand = hand;
        AvatarWeapons__Show(&self->avatar->weapons, 0);
        direction = direction * self->avatar->rot;
        SetShotDirection(self->avatar->weapons, direction);
        self->avatar->weapons.hasTarget = 0;
        AvatarWeapons__LaunchNow(&self->avatar->weapons);
        self->flags |= kEggFalling;
        self->eggCooldown = 1.0f;
    }
}

// A in the air: one stroke of the wings. Near the greatest lift the feathers leave a trail.
void AvatarRoamChicken__Flap(AvatarRoamChicken* self)
{
    if (self->flags & kGliding) {
        self->flags &= ~kGliding;
        self->flapTimer = 0.0f;
    }
    CActor__SetAnimScriptVarInt(self->avatar, "chickenFlap", 1, 0);
    float lift = self->liftGoal;
    if (lift <= 0.0f) {
        self->liftGoal = self->mode->tuning.LiftTargetStep;
    } else {
        AvatarRoamTuning* tuning = &self->mode->tuning;
        float raised = lift + tuning->LiftTargetStep;
        self->liftGoal = raised;
        if (raised >= tuning->LiftTargetMax * 0.7f && !self->effect) {
            CAvatar* avatar = self->avatar;
            self->effect = (char*)ParticleEmitter__Create("FeatherTrail", &avatar->pos, &avatar->vel, 0, 0, 0, 0, 0, -1);
        }
    }
    if (self->liftGoal > self->mode->tuning.LiftTargetMax) self->liftGoal = self->mode->tuning.LiftTargetMax;
}

// A released: the wings flap for a while longer.
void AvatarRoamChicken__FlapReleased(AvatarRoamChicken* self) { self->flapTimer = self->mode->tuning.FlapTime; }

// R: changes the camera in the air for as long as the button is held.
void AvatarRoamChicken__CameraPressed(AvatarRoamChicken* self)
{
    if (!self->mode->onGround) {
        self->flags |= kCameraHeld;
        AvatarRoamChicken__SetCamera(self, 1);
    }
}

// R released.
void AvatarRoamChicken__CameraReleased(AvatarRoamChicken* self)
{
    self->flags &= ~kCameraHeld;
    AvatarRoamChicken__SetCamera(self, 0);
}

// A on the ground.
void AvatarRoamChicken__Jump(AvatarRoamChicken* self)
{
    if (self->mode->onGround) {
        CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP, 0, 0, 0, 1);
        AvatarRoamTuning* tuning = &self->mode->tuning;
        float lift = tuning->LiftTargetMax;
        self->liftGoal = lift;
        self->liftNow = lift;
        self->lift = lift;
        self->flapTimer = tuning->FlapTime;
        CActor__SetAnimScriptVarInt(self->avatar, "chickenFlap", 1, 0);
    }
}
}

static inline void SetToes(AvatarModeRoam* mode, U8 left, U8 right)
{
    mode->toesLeftBone = left;
    mode->toesRightBone = right;
}

// The bones of the feet have other names in the chicken suit; End puts the old numbers back.
void AvatarRoamChicken::Begin()
{
    CAvatar* owner = avatar;
    footBones[1] = owner->rightFootBone;
    footBones[0] = owner->leftFootBone;
    CActor__FindBoneId(owner, "footLeft", &owner->leftFootBone);
    CActor__FindBoneId(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* roam = mode;
    CAvatar* feet = avatar;
    footBones[2] = roam->toesLeftBone;
    footBones[3] = roam->toesRightBone;
    SetToes(roam, feet->leftFootBone, feet->rightFootBone);
    startTime = gTime.prevTime;
    flags &= ~kCameraHeld;
    flags &= ~kGliding;
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Chickensuit);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.ChickenAir);
    avatar->chickenMeter->Get(&liftGoal);
    lift = liftNow = liftGoal;
    flags &= ~kEggFalling;
    if (mode->onGround != 0) {
        flags |= kOnGround;
        AvatarInputMap* map = &inputs;
        map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJump;
        CActor__SetAnimScriptVarInt((CAvatar*)avatar, "chickenFlap", 0, 0);
        flapTimer = 0.0f;
    } else {
        flags &= ~kOnGround;
        AvatarInputMap* map = &inputs;
        map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onFlap;
        if (ControllerMap__IsHeld((ControllerMap*)CAvatar__GetControllerMap(avatar), 0, 0) != 0) {
            flapTimer = 0.0f;
            CActor__SetAnimScriptVarInt((CAvatar*)avatar, "chickenFlap", 1, 0);
        } else {
            flapTimer = mode->tuning.FlapTime;
            CActor__SetAnimScriptVarInt((CAvatar*)avatar, "chickenFlap", 1, 0);
        }
    }
    eggCooldown = 0.0f;
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt((CAvatar*)avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, AVATAR_ANIM_STAND, 1, 1, 0, 1);
    LazyValueBase* control = avatar->control;
    S32 on;
    on = 1;
    control->Set(&on);
}

// Sets the air resistance: that of gliding, or the lift times that of flapping.
void AvatarRoamChicken::BeginStep(F32 dt)
{
    if (flags & kGliding) mode->fallDrag = glideDrag;
    else mode->fallDrag = flapDrag * lift;
    AvatarModeRoam__BeginStep(mode);
    if (ControllerMap__IsPressed((ControllerMap*)CAvatar__GetControllerMap(avatar), 7, 1)) AvatarRoamChicken__DropEgg(this);
}

// In the air: the end of flapping, the lift, and the sound of the egg that hits the ground, if that is more than 7 units
// below. On the ground and in the air the jump button has different handlers.
void AvatarRoamChicken::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    if (mode->onGround == 0) {
        if (flags & kOnGround) {
            flapTimer = mode->tuning.FlapTime;
            flags &= ~kOnGround;
            inputs.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onFlap;
            CActor__SetAnimScriptVarInt((CAvatar*)avatar, "chickenFlap", 1, 0);
        } else {
            float dt = gTime.smoothDt;
            if (flapTimer > 0.0f) {
                flapTimer -= dt;
                if (flapTimer <= 0.0f) {
                    flapTimer = 0.0f;
                    CActor__SetAnimScriptVarInt((CAvatar*)avatar, "chickenFlap", 0, 0);
                    flags |= kGliding;
                }
            }
            if (!(flags & kGliding)) {
                AvatarRoamTuning* tuning = &mode->tuning;
                liftGoal = (tuning->LiftTargetReleasedTau * liftGoal + dt * tuning->LiftTargetMin) /
                             (tuning->LiftTargetReleasedTau + dt);
                liftNow = (liftNow * tuning->LiftTau + liftGoal * dt) / (tuning->LiftTau + dt);
                if (liftNow < 0.0f) liftNow = 0.0f;
                if (liftNow < 1.0f) lift = liftNow;
                else lift = 1.0f;
            }
            if (eggCooldown > 0.0f) {
                eggCooldown -= dt;
                if (flags & kEggFalling && eggCooldown < 0.1f) {
                    flags &= ~kEggFalling;
                    Vec3f p = avatar->pos;
                    RayHit ground;
                    CQueryXZ query;
                    query.includeMask = kLayerWorld;
                    query.Above(p, 0.25f);
                    int hit = ground.Fill(query.GetRay(), gCollision->Find(&query));
                    if (hit && __builtin_fabsf(Y(p)) - __builtin_fabsf(ground.pos.y) > 7.0f)
                        Sfx__Play3D("egg_drop", avatar, 0.7f, 0.0f, 0);
                }
                if (eggCooldown < 0.0f) eggCooldown = 0.0f;
            }
        }
    } else if (mode->landed) {
        AvatarInputMap& map = inputs;
        map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJump;
        flags |= kOnGround;
        liftGoal = mode->tuning.LiftTargetMin;
        liftNow = 0.0f;
        lift = 0.0f;
        CActor__SetAnimScriptVarInt((CAvatar*)avatar, "chickenFlap", 0, 0);
        flapTimer = 0.0f;
        AvatarRoamChicken__SetCamera(this, 0);
        if (flags & kGliding) flags &= ~kGliding;
    }
    if (liftGoal < mode->tuning.LiftTargetMax * 0.7f && effect) {
        ParticleEmitter__Kill((U32)effect);
        effect = 0;
    }
}

void AvatarRoamChicken::End()
{
    int hand = kPartHandRight;
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    SetToes(mode, footBones[2], footBones[3]);
    AvatarWeapons* weapons = &avatar->weapons;
    WeaponInventory__Select(&weapons->inventory, kWeaponNone);
    weapons->hand = hand;
    mode->fallDrag = 0.0f;
    avatar->chickenMeter->Set(&lift);
    AvatarRoamChicken__SetCamera(this, 0);
    if (flags & kGliding) flags &= ~kGliding;
    if (effect) {
        ParticleEmitter__Kill((U32)effect);
        effect = 0;
    }
}

extern "C" {
// The stick: the speed depends on what the avatar does.
void AvatarRoamChicken__Stick(AvatarRoamChicken* self, float x, float y)
{
    AvatarModeRoam* mode = self->mode;
    if (mode->onGround) AvatarRoamState__OnStick(self, x, y);
    else if (self->flags & kGliding) AvatarRoamState__SteerFromStick(self, x, y, mode->tuning.ChickenMaxGlideSpeed);
    else AvatarRoamState__SteerFromStick(self, x, y, mode->tuning.ChickenMaxFlapSpeed);
}

static inline int IsCameraMoved(AvatarRoamChicken* self) { return (self->flags >> 30) & 1; }    // kCameraMoved

// Moves the FollowCamera to 5 units behind the avatar and 3 above it, or back to the settings it had. The camera manager may
// blend during the change.
void AvatarRoamChicken__SetCamera(AvatarRoamChicken* self, int on)
{
    FollowCamera* camera;
    if (on && !IsCameraMoved(self)) {
        gCameraMgr[self->avatar->playerIndex].blending = 1;
        camera = (FollowCamera*)CameraStack__Find(&self->avatar->camera->stack, kFollowCam);
        self->savedCameraDistance = camera->defaultDistance;
        self->savedCameraHeight = camera->defaultHeight;
        self->savedCameraFocalHeight = camera->defaultFocalHeight;
        FollowCamera__SetDistance(camera, 0, -5.0f, 3.39e38f);
        FollowCamera__SetHeight(camera, 0, 3.0f);
        gCameraMgr[self->avatar->playerIndex].blending = 0;
        self->flags |= kCameraMoved;
    } else if (IsCameraMoved(self) && !on) {
        gCameraMgr[self->avatar->playerIndex].blending = 1;
        camera = (FollowCamera*)CameraStack__Find(&self->avatar->camera->stack, kFollowCam);
        FollowCamera__SetDistance(camera, 0, self->savedCameraDistance, 3.39e38f);
        FollowCamera__SetHeight(camera, 0, self->savedCameraHeight);
        FollowCamera__SetFocalHeight(camera, 0, self->savedCameraFocalHeight);
        gCameraMgr[self->avatar->playerIndex].blending = 0;
        self->flags &= ~kCameraMoved;
    }
}

// CAvatar::chickenMeter: the state sets the value itself.
void AvatarRoamChicken__ComputeGlide(AvatarRoamChicken* self) { self->glide.valid = 1; }
}

// What the state saves.
struct ChickenRecord {
    F32 savedCameraDistance, savedCameraHeight, savedCameraFocalHeight;
    F32 liftGoal, liftNow, lift;            // 0x0C
    F32 flapDrag, glideDrag;                // 0x18
    F32 flapTimer, eggCooldown;             // 0x20
    S32 gliding, cameraMoved, onGround, eggFalling; // 0x28, bits of the flags
    S32 unk_1C8;                            // 0x38
};
SIZE_CHECK(ChickenRecord, 0x3C);

// AvatarRoamChicken::flags as bits.
struct ChickenFlags {
    U32 gliding : 1;
    U32 cameraMoved : 1;
    U32 onGround : 1;
    U32 eggFalling : 1;
    U32 rest : 28;
};

// Four bytes more than the record has.
int AvatarRoamChicken::GetSaveSize() { return 64; }

int AvatarRoamChicken::Save(void* data, int save)
{
    ChickenRecord* record = (ChickenRecord*)data;
    ChickenFlags& bits = *(ChickenFlags*)&flags;
    if (save) {
        record->savedCameraDistance = savedCameraDistance;
        record->savedCameraHeight = savedCameraHeight;
        record->savedCameraFocalHeight = savedCameraFocalHeight;
        record->liftGoal = liftGoal;
        record->liftNow = liftNow;
        record->lift = lift;
        record->flapDrag = flapDrag;
        record->glideDrag = glideDrag;
        record->flapTimer = flapTimer;
        record->eggCooldown = eggCooldown;
        record->gliding = bits.gliding;
        record->cameraMoved = bits.cameraMoved;
        record->onGround = bits.onGround;
        record->eggFalling = bits.eggFalling;
        record->unk_1C8 = unk_1C8;
    } else {
        Begin();
        savedCameraDistance = record->savedCameraDistance;
        savedCameraHeight = record->savedCameraHeight;
        savedCameraFocalHeight = record->savedCameraFocalHeight;
        liftGoal = record->liftGoal;
        liftNow = record->liftNow;
        lift = record->lift;
        flapDrag = record->flapDrag;
        glideDrag = record->glideDrag;
        flapTimer = record->flapTimer;
        eggCooldown = record->eggCooldown;
        bits.gliding = record->gliding;
        bits.cameraMoved = record->cameraMoved;
        bits.onGround = record->onGround;
        bits.eggFalling = record->eggFalling;
        unk_1C8 = record->unk_1C8;
    }
    return AvatarRoamChicken::GetSaveSize();
}
