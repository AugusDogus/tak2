// AvatarRoamChicken: the avatar in the chicken suit flaps, glides and drops eggs.
#define OWNS_8015AF5C
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/query.h"
#include "math/geom.h"

extern "C" {
int PlayFollowingSound(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");

void AvatarRoamChicken__DropEgg(AvatarRoamChicken* self);
void AvatarRoamChicken__SetCamera(AvatarRoamChicken* self, int on);
}

extern template struct FunctorA<AvatarRoamChicken>;
extern template struct FunctorB<AvatarRoamChicken>;
extern template struct LazyValue<AvatarRoamChicken, F32>;

// AvatarRoamChicken::flags
const U32 kGliding = 0x80000000;        // has stopped flapping
const U32 kCameraMoved = 0x40000000;    // the camera settings are changed
const U32 kOnGround = 0x20000000;
const U32 kEggFalling = 0x10000000;     // the sound of the egg on the ground is due
const U32 kCameraHeld = 0x08000000;     // the button of AvatarRoamChicken__CameraPressed is held

AvatarRoamChicken::AvatarRoamChicken(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoamChicken::On_8015DCBC),
      on_120(this, &AvatarRoamChicken::On_8015CA54),
      on_130(this, &AvatarRoamChicken::On_8015CBF4),
      on_140(this, &AvatarRoamChicken::On_8015CD04),
      on_150(this, &AvatarRoamChicken::On_8015CD8C),
      on_160(this, &AvatarRoamChicken::On_8015CD14),
      on_170(this, &AvatarRoamChicken::On_8015CD58)
{
}

// The lift is made of three values: glideSpeed is its goal, unk_1AC follows the goal, and unk_1B0 is unk_1AC cut to 1, which is
// also the value of CAvatar::chickenMeter.
void AvatarRoamChicken::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[0][0] = &on_120;
    map.handlers[7][0] = &on_160;
    map.handlers[7][1] = &on_170;
    map.handlers[4][0] = &on_150;
    map.handlers[4][1] = &on_140;
    map.stick = &on_110;
    glide.Init(this, &AvatarRoamChicken::ComputeGlide);
    avatar->chickenMeter = &glide;
    effect = 0;
    flags &= ~kCameraMoved;
    for (int i = 0; i < 15; i++) avatar->chickenCounts[i] = 0;
    unk_1C8 = 0;
    glideSpeed = 0.0f;
    unk_1AC = 0.0f;
    unk_1B0 = 0.0f;
    flapTimer = 0.5f;
    avatar->chickenMeter->Set(&unk_1B0);
}

// The air resistance at which the avatar falls with the speed of the setting.
void AvatarRoamChicken::TuningChanged()
{
    AvatarTuning& body = avatar->tuning;
    AvatarRoamTuning& tuning = mode->tuning;
    unk_1B4 = body.Gravity / tuning.MinDescentSpeed;
    unk_1B8 = body.Gravity / tuning.ChickenGlideDescentSpeed;
}

static inline void SetShotDirection(AvatarWeapons& weapons, Vec3f direction) { weapons.shotDirection = direction; }

extern "C" {
// Drops an egg, at most one per second and only in the air. It is the projectile 0x36 of the weapon inventory, shot forwards.
void AvatarRoamChicken__DropEgg(AvatarRoamChicken* self)
{
    if (gTime.mode != Clock::kPaused && self->mode->onGround == 0 && self->throwCooldown == 0.0f) {
        Vec3f direction(0.0f, 0.0f, 4.25f);
        PlayFollowingSound("egg_squirt1", self->avatar, 0);
        int hand = 10;
        WeaponInventory__Add((char*)&self->avatar->weapons.inventory, 0x36);
        AvatarWeapons* weapons = &self->avatar->weapons;
        WeaponInventory__Select(&weapons->inventory, 0x36);
        weapons->hand = hand;
        AvatarWeapons__Show(&self->avatar->weapons, 0);
        direction = direction * self->avatar->rot;
        SetShotDirection(self->avatar->weapons, direction);
        self->avatar->weapons.hasTarget = 0;
        fn_8011E644((char*)&self->avatar->weapons);
        self->flags |= kEggFalling;
        self->throwCooldown = 1.0f;
    }
}

// Jump button pressed in the air: one stroke of the wings. Near the greatest lift the feathers leave a trail.
void AvatarRoamChicken__Flap(AvatarRoamChicken* self)
{
    if (self->flags & kGliding) {
        self->flags &= ~kGliding;
        self->flapTimer = 0.0f;
    }
    CActor__SetAnimScriptVarInt((char*)self->avatar, "chickenFlap", 1, 0);
    float lift = self->glideSpeed;
    if (lift <= 0.0f) {
        self->glideSpeed = self->mode->tuning.LiftTargetStep;
    } else {
        AvatarRoamTuning* tuning = &self->mode->tuning;
        float raised = lift + tuning->LiftTargetStep;
        self->glideSpeed = raised;
        if (raised >= tuning->LiftTargetMax * 0.7f && !self->effect) {
            CAvatar* avatar = self->avatar;
            self->effect = (char*)ParticleEmitter__Create("FeatherTrail", &avatar->pos, (int)&avatar->vel, 0, 0, 0, 0, 0, -1);
        }
    }
    if (self->glideSpeed > self->mode->tuning.LiftTargetMax) self->glideSpeed = self->mode->tuning.LiftTargetMax;
}

// Jump button released: the wings flap for a while longer.
void AvatarRoamChicken__FlapReleased(AvatarRoamChicken* self) { self->flapTimer = self->mode->tuning.FlapTime; }

// Handler of input 7, pressed: changes the camera in the air for as long as the button is held.
void AvatarRoamChicken__CameraPressed(AvatarRoamChicken* self)
{
    if (!self->mode->onGround) {
        self->flags |= kCameraHeld;
        AvatarRoamChicken__SetCamera(self, 1);
    }
}

// Handler of input 7, released.
void AvatarRoamChicken__CameraReleased(AvatarRoamChicken* self)
{
    self->flags &= ~kCameraHeld;
    AvatarRoamChicken__SetCamera(self, 0);
}

// Jump button pressed on the ground.
void AvatarRoamChicken__Jump(AvatarRoamChicken* self)
{
    if (self->mode->onGround) {
        CAvatar__StartAnimation(self->avatar, 0x300, 0, 0, 0, 1);
        AvatarRoamTuning* tuning = &self->mode->tuning;
        float lift = tuning->LiftTargetMax;
        self->glideSpeed = lift;
        self->unk_1AC = lift;
        self->unk_1B0 = lift;
        self->flapTimer = tuning->FlapTime;
        CActor__SetAnimScriptVarInt((char*)self->avatar, "chickenFlap", 1, 0);
    }
}
}

static inline void SetToeBones(AvatarModeRoam* mode, U8 left, U8 right)
{
    mode->toesLeftBone = left;
    mode->toesRightBone = right;
}

// The bones of the feet have other names in the chicken suit; End puts the old numbers back.
void AvatarRoamChicken::Begin()
{
    CAvatar* a = avatar;
    footBones[1] = a->rightFootBone;
    footBones[0] = a->leftFootBone;
    CActor__GetBoneMatrix(a, "footLeft", &a->leftFootBone);
    CActor__GetBoneMatrix(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* m = mode;
    CAvatar* owner = avatar;
    footBones[2] = m->toesLeftBone;
    footBones[3] = m->toesRightBone;
    SetToeBones(m, owner->leftFootBone, owner->rightFootBone);
    startTime = gTime.prevTime;
    flags &= ~kCameraHeld;
    flags &= ~kGliding;
    AvatarRoamTuning__SetForm((char*)&mode->tuning, (char*)&mode->tuning.Chickensuit);
    AvatarRoamTuning__SetAir((char*)&mode->tuning, (char*)&mode->tuning.ChickenAir);
    avatar->chickenMeter->Get(&glideSpeed);
    unk_1B0 = unk_1AC = glideSpeed;
    flags &= ~kEggFalling;
    if (mode->onGround != 0) {
        flags |= kOnGround;
        AvatarInputMap* map = &inputs;
        map->handlers[4][0] = &on_150;
        CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "chickenFlap", 0, 0);
        flapTimer = 0.0f;
    } else {
        flags &= ~kOnGround;
        AvatarInputMap* map = &inputs;
        map->handlers[4][0] = &on_130;
        if (ControllerMap__IsHeld(CAvatar__GetControllerMap((char*)(CAvatar*)avatar), 0, 0) != 0) {
            flapTimer = 0.0f;
            CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "chickenFlap", 1, 0);
        } else {
            flapTimer = mode->tuning.FlapTime;
            CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "chickenFlap", 1, 0);
        }
    }
    throwCooldown = 0.0f;
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, 0x100, 1, 1, 0, 1);
    LazyValueBase* control = avatar->control;
    S32 on;
    on = 1;
    control->Set(&on);
}

// Sets the air resistance: that of gliding, or the lift times that of flapping.
void AvatarRoamChicken::BeginStep(F32 dt)
{
    if (flags & kGliding) mode->unk_2800 = unk_1B8;
    else mode->unk_2800 = unk_1B4 * unk_1B0;
    AvatarModeRoam__BeginStep((char*)(AvatarModeRoam*)mode);
    if (ControllerMap__IsPressed(CAvatar__GetControllerMap((char*)(CAvatar*)avatar), 7, 1)) AvatarRoamChicken__DropEgg(this);
}

// In the air: the end of flapping, the lift, and the sound of the egg that hits the ground, if that is more than 7 units
// below. The states of the ground and the air have different handlers for the jump button.
void AvatarRoamChicken::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    if (mode->onGround == 0) {
        if (flags & kOnGround) {
            flapTimer = mode->tuning.FlapTime;
            flags &= ~kOnGround;
            inputs.handlers[4][0] = &on_130;
            CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "chickenFlap", 1, 0);
        } else {
            float dt = gTime.smoothDt;
            if (flapTimer > 0.0f) {
                flapTimer -= dt;
                if (flapTimer <= 0.0f) {
                    flapTimer = 0.0f;
                    CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "chickenFlap", 0, 0);
                    flags |= kGliding;
                }
            }
            if (!(flags & kGliding)) {
                AvatarRoamTuning* tuning = &mode->tuning;
                glideSpeed = (tuning->LiftTargetReleasedTau * glideSpeed + dt * tuning->LiftTargetMin) /
                             (tuning->LiftTargetReleasedTau + dt);
                unk_1AC = (unk_1AC * tuning->LiftTau + glideSpeed * dt) / (tuning->LiftTau + dt);
                if (unk_1AC < 0.0f) unk_1AC = 0.0f;
                if (unk_1AC < 1.0f) unk_1B0 = unk_1AC;
                else unk_1B0 = 1.0f;
            }
            if (throwCooldown > 0.0f) {
                throwCooldown -= dt;
                if (flags & kEggFalling && throwCooldown < 0.1f) {
                    flags &= ~kEggFalling;
                    Vec3f p = avatar->pos;
                    RayHit ground;
                    CQueryXZ query;
                    query.includeMask = kLayerC0000000;
                    query.Above(p, 0.25f);
                    int hit = ground.Fill(query.GetRay(), gCollision->Find(&query));
                    if (hit && __builtin_fabsf(Y(p)) - __builtin_fabsf(ground.pos.y) > 7.0f)
                        Sfx__Play3D("egg_drop", avatar, 0.7f, 0.0f, 0);
                }
                if (throwCooldown < 0.0f) throwCooldown = 0.0f;
            }
        }
    } else if (mode->unk_28C0) {
        AvatarInputMap& map = inputs;
        map.handlers[4][0] = &on_150;
        flags |= kOnGround;
        glideSpeed = mode->tuning.LiftTargetMin;
        unk_1AC = 0.0f;
        unk_1B0 = 0.0f;
        CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "chickenFlap", 0, 0);
        flapTimer = 0.0f;
        AvatarRoamChicken__SetCamera(this, 0);
        if (flags & kGliding) flags &= ~kGliding;
    }
    if (glideSpeed < mode->tuning.LiftTargetMax * 0.7f && effect) {
        ParticleEmitter__Kill(effect);
        effect = 0;
    }
}

void AvatarRoamChicken::End()
{
    int hand = 1;
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    SetToeBones(mode, footBones[2], footBones[3]);
    AvatarWeapons* weapons = &avatar->weapons;
    WeaponInventory__Select(&weapons->inventory, kWeaponNone);
    weapons->hand = hand;
    mode->unk_2800 = 0.0f;
    avatar->chickenMeter->Set(&unk_1B0);
    AvatarRoamChicken__SetCamera(this, 0);
    if (flags & kGliding) flags &= ~kGliding;
    if (effect) {
        ParticleEmitter__Kill(effect);
        effect = 0;
    }
}

extern "C" {
// Stick handler: the speed depends on what the avatar does.
void AvatarRoamChicken__Stick(AvatarRoamChicken* self, float x, float y)
{
    AvatarModeRoam* mode = self->mode;
    if (mode->onGround) AvatarRoamState__OnStick((char*)self, x, y);
    else if (self->flags & kGliding) AvatarRoamState__SteerFromStick((char*)self, x, y, mode->tuning.ChickenMaxGlideSpeed);
    else AvatarRoamState__SteerFromStick((char*)self, x, y, mode->tuning.ChickenMaxFlapSpeed);
}

static inline int IsCameraMoved(AvatarRoamChicken* self) { return (self->flags >> 30) & 1; }

// Moves the FollowCamera to 5 units behind the avatar and 3 above it, or back to the settings it had (unk_19C, unk_1A0 and
// unk_1A4). The camera manager may blend during the change.
void AvatarRoamChicken__SetCamera(AvatarRoamChicken* self, int on)
{
    FollowCamera* camera;
    if (on && !IsCameraMoved(self)) {
        gCameraMgr[self->avatar->playerIndex].blending = 1;
        camera = (FollowCamera*)CameraList__Find(&self->avatar->camera->stack, kFollowCam);
        self->unk_19C = camera->defaultDistance;
        self->unk_1A0 = camera->defaultHeight;
        self->unk_1A4 = camera->defaultFocalHeight;
        FollowCamera__SetDistance(camera, 0, -5.0f, 3.39e38f);
        FollowCamera__SetHeight(camera, 0, 3.0f);
        gCameraMgr[self->avatar->playerIndex].blending = 0;
        self->flags |= kCameraMoved;
    } else if (IsCameraMoved(self) && !on) {
        gCameraMgr[self->avatar->playerIndex].blending = 1;
        camera = (FollowCamera*)CameraList__Find(&self->avatar->camera->stack, kFollowCam);
        FollowCamera__SetDistance(camera, 0, self->unk_19C, 3.39e38f);
        FollowCamera__SetHeight(camera, 0, self->unk_1A0);
        FollowCamera__SetFocalHeight(camera, 0, self->unk_1A4);
        gCameraMgr[self->avatar->playerIndex].blending = 0;
        self->flags &= ~kCameraMoved;
    }
}

// The value is always valid.
void AvatarRoamChicken__ComputeGlide(AvatarRoamChicken* self) { self->glide.valid = 1; }
}

// What the state saves.
struct ChickenRecord {
    F32 cameraDistance, cameraHeight, cameraFocalHeight;
    F32 liftGoal, liftNow, lift;
    F32 flapDrag, glideDrag;
    F32 flapTimer, throwCooldown;
    S32 gliding, cameraMoved, onGround, eggFalling;
    S32 unk_38;
};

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
        record->cameraDistance = unk_19C;
        record->cameraHeight = unk_1A0;
        record->cameraFocalHeight = unk_1A4;
        record->liftGoal = glideSpeed;
        record->liftNow = unk_1AC;
        record->lift = unk_1B0;
        record->flapDrag = unk_1B4;
        record->glideDrag = unk_1B8;
        record->flapTimer = flapTimer;
        record->throwCooldown = throwCooldown;
        record->gliding = bits.gliding;
        record->cameraMoved = bits.cameraMoved;
        record->onGround = bits.onGround;
        record->eggFalling = bits.eggFalling;
        record->unk_38 = unk_1C8;
    } else {
        Begin();
        unk_19C = record->cameraDistance;
        unk_1A0 = record->cameraHeight;
        unk_1A4 = record->cameraFocalHeight;
        glideSpeed = record->liftGoal;
        unk_1AC = record->liftNow;
        unk_1B0 = record->lift;
        unk_1B4 = record->flapDrag;
        unk_1B8 = record->glideDrag;
        flapTimer = record->flapTimer;
        throwCooldown = record->throwCooldown;
        bits.gliding = record->gliding;
        bits.cameraMoved = record->cameraMoved;
        bits.onGround = record->onGround;
        bits.eggFalling = record->eggFalling;
        unk_1C8 = record->unk_38;
    }
    return AvatarRoamChicken::GetSaveSize();
}
