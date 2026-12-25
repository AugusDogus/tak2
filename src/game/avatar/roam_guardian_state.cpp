// AvatarRoamGuardian, the state of the avatar in the guardian guise: it moves sideways under the attached camera,
// catches the fireballs that hit it, and throws them.
#define OWNS_8017C720
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/light.h"
#include "game/menu.h"
#include "game/world.h"
#include "math/geom.h"

// Animations of the avatar. The low byte is the variant.
enum {
    ANIM_CLASS_MASK = 0xFF00,
    ANIM_START = 0x100,
    ANIM_CATCH = 0x5B00,
    ANIM_CATCH_READY = 0x5B01,              // the only part in which a fireball is caught
    ANIM_CATCH_END = 0x5B02,
    ANIM_CATCH_END_HOLDING = 0x5B03,
    ANIM_THROW_RELEASE = 0x6A01
};

// Types of weapons (WeaponDef::type). Each catch while a fireball is held gives the next one, B to D.
enum {
    kWeaponFireballA = 0x45,
    kWeaponFireballB = 0x49,                // held after the first catch
    kWeaponShot57 = 0x57,
    kWeaponShot58 = 0x58,
    kWeaponShot59 = 0x59,
    kWeaponFireball5A = 0x5A,
    kWeaponFireball5B = 0x5B,
    kWeaponFireballC = 0x5C,
    kWeaponFireballD = 0x5D
};

// AvatarRoamGuardian::count: the bone that holds the fireball, a number for AvatarWeapons::hand.
enum {
    kPartHandRight = 1,
    kPartJaw = 13
};

// CAvatar::unk_6374 in this state; Final__AvatarGetHeldWeapon reads it.
enum {
    HOLDS_NOTHING = -1,
    HOLDS_FIREBALL_B = 3,
    HOLDS_FIREBALL_C = 4,
    HOLDS_FIREBALL_D = 5
};

// Record of Save. GetSaveSize asks for twice as much.
struct GuardianRecord {
    F32 unk_0;
    F32 unk_4;
};

extern "C" {
void SetCameraOffset(AttachedCamera* camera, const Vec3f& offset) asm("AttachedCamera__SetOffset");
char* CreateEmitter(const char* name, Vec3f* pos, Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int PlayFollowingSound(const char* name, CActor* actor, void* handle) asm("Sfx__Play3DDefault");
int IsPlaying(char* sound) asm("Sound__IsHandlePlaying");

void AvatarRoamGuardian__EndCatch(AvatarRoamGuardian* self);
void AvatarRoamGuardian__DropFireball(AvatarRoamGuardian* self);
int AvatarRoamGuardian__CanCatch(AvatarRoamGuardian* self);
void AvatarRoamGuardian__CreateLight(AvatarRoamGuardian* self);
void AvatarRoamGuardian__UpdateFireball(AvatarRoamGuardian* self);
}

static inline int CurrentAnimation(CAvatar* avatar) { return ts_GetCurrentScript((char*)(ts_Actor*)avatar->ts, 0); }

// Handler for releasing the button of the catch, also called when its time is over: ends the catch.
extern "C" void AvatarRoamGuardian__EndCatch(AvatarRoamGuardian* self)
{
    int animation = CurrentAnimation(self->avatar);
    self->coolingDown = 0;
    if ((animation & ANIM_CLASS_MASK) == ANIM_CATCH) {
        if (self->armed) CAvatar__StartAnimation(self->avatar, ANIM_CATCH_END_HOLDING, 1, 1, 0, 1);
        else CAvatar__StartAnimation(self->avatar, ANIM_CATCH_END, 1, 1, 0, 1);
    }
}

static inline void SetToes(AvatarModeRoam* mode, int left, int right)
{
    mode->toesLeftBone = left;
    mode->toesRightBone = right;
}

void AvatarRoamGuardian::Begin()
{
    footBones[1] = avatar->rightFootBone;
    footBones[0] = avatar->leftFootBone;
    CActor__GetBoneMatrix(avatar, "footLeft", &avatar->leftFootBone);
    CActor__GetBoneMatrix(avatar, "footRight", &avatar->rightFootBone);
    handleBones[0] = mode->toesLeftBone;
    handleBones[1] = mode->toesRightBone;
    SetToes(mode, avatar->leftFootBone, avatar->rightFootBone);
    AvatarRoamTuning__SetForm((char*)&mode->tuning, (char*)&mode->tuning.Guardian);
    AvatarRoamTuning__SetAir((char*)&mode->tuning, (char*)&mode->tuning.StandardAir);
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, ANIM_START, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on;
        on = 1;
        control->Set(&on);
    }
    CCameraMgr* camera = avatar->camera;
    CameraStack* stack = &camera->stack;
    savedCameraMode = stack->cur->Camera_v04();
    camera->SetMode(kAttachedCam);
    AttachedCamera* attached = (AttachedCamera*)CameraList__Find(&camera->stack, kAttachedCam);
    SetCameraOffset(attached, Vec3f(0.0f, 3.5f, -4.0f));
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
    unk_170 = avatar->unk_6374;
    avatar->unk_6374 = HOLDS_NOTHING;
    unk_15C = 0;
    unk_160 = 0;
    coolingDown = 0;
    armed = 0;
    loaded = 0;
    unk_174 = 0;
    unk_19C = 0;
    light = 0;
}

void AvatarRoamGuardian::BeginStep(F32 dt)
{
    gWorld->hud->ShowHealth(0);
    AvatarModeRoam__BeginStep((char*)(AvatarModeRoam*)mode);
}

void AvatarRoamGuardian::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    if (unk_174) AvatarRoamGuardian__UpdateFireball(this);
}

static inline void SelectWeapon(AvatarWeapons* weapons, int type, int hand)
{
    WeaponInventory__Select(&weapons->inventory, type);
    weapons->hand = hand;
}
static inline void SetShotDirection(AvatarWeapons* weapons, Vec3f direction) { weapons->shotDirection = direction; }

// Throws the fireball straight ahead when the animation gets to that point, and ends a catch after its time.
void AvatarRoamGuardian::EndStep(F32 dt)
{
    if (armed && loaded && (S16)CurrentAnimation(avatar) == ANIM_THROW_RELEASE) {
        WeaponInventory__Add((char*)&avatar->weapons.inventory, item);
        SelectWeapon(&avatar->weapons, item, count);
        avatar->weapons.scale = 5.0f;
        SetShotDirection(&avatar->weapons, avatar->rot.Fwd());
        avatar->weapons.hasTarget = 0;
        AvatarWeapons__Show(&avatar->weapons, 0);
        AvatarWeapons__Launch(&avatar->weapons);
        AvatarRoamGuardian__DropFireball(this);
    }
    if (coolingDown) {
        Approach(cooldown, 0.0f, dt);
        if (__builtin_fabsf(cooldown) < 1e-7f) AvatarRoamGuardian__EndCatch(this);
    }
}

void AvatarRoamGuardian::End()
{
    AvatarRoamGuardian__DropFireball(this);
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    SetToes(mode, handleBones[0], handleBones[1]);
    avatar->unk_6374 = 0;
    CCameraMgr* camera = avatar->camera;
    camera->SetMode(savedCameraMode);
    if (savedCameraMode == kFollowCam) FollowCamera__Reset((FollowCamera*)(Camera*)camera->stack.cur);
}

extern "C" {
// Drops the fireball: ends its particles, sound and light.
void AvatarRoamGuardian__DropFireball(AvatarRoamGuardian* self)
{
    self->armed = 0;
    self->loaded = 0;
    if (self->unk_174) {
        ParticleEmitter__Kill(self->unk_174);
        self->unk_174 = 0;
    }
    self->item = -1;
    self->avatar->unk_6374 = HOLDS_NOTHING;
    if (self->unk_19C) {
        if (IsPlaying(self->unk_19C)) SfxLoop__Stop((S32*)&self->unk_19C);
        Sound__ReleaseHandle((S32*)&self->unk_19C);
        self->unk_19C = 0;
    }
    if (self->light) {
        LightMgr__RemoveDynamicLight((char*)&lbl_803D617C, self->light);
        if (self->light) delete self->light;
        self->light = 0;
    }
}

static inline void SetSpeed(AvatarModeRoam* mode, int speedMode, float speed, float heading)
{
    mode->speedMode = speedMode;
    mode->goalSpeed = speed;
    mode->unk_27FC = heading;
}

// Stick handler: moves sideways only, and not to a side that is blocked.
void AvatarRoamGuardian__OnStick(AvatarRoamGuardian* self, float x)
{
    if (self->unk_15C) {
        if (x < 0.0f) x = 0.0f;
    } else if (self->unk_160) {
        if (x > 0.0f) x = 0.0f;
    }
    Vec3f stick(x, 0.0f, 0.0f);
    float heading = Avatar__GetInputAngleRadians(stick.x, 0.0f);
    float speed = stick.Length();
    speed *= AvatarRoamTuning__GetMaxSpeed((char*)&self->mode->tuning, self->mode->surface, self->mode->onGround);
    SetSpeed(self->mode, 2, speed, heading);        // relative to where the avatar looks
}
}

// Four events close and open the two sides for the stick handler.
void AvatarRoamGuardian::HandleEvent(int id, void* data, CActor* sender)
{
    switch ((unsigned)(U16)id) {
    case 0x111: unk_160 = 1; break;
    case 0x131: unk_160 = 0; break;
    case 0x110: unk_15C = 1; break;
    case 0x130: unk_15C = 0; break;
    }
}

// A shot of weapon type `kind` hits the avatar. Returns 1 when that is all there is to do. A fireball that comes at the
// right moment of a catch is held, B first, then C and D; most other hits make the avatar drop what it holds.
int AvatarRoamGuardian::AvatarState_v24(int a, int b, int kind, int c, float d, float amount, U32* flags)
{
    switch (kind) {
    case kWeaponShot57:
    case kWeaponShot59:
        coolingDown = 0;
        AvatarRoamGuardian__DropFireball(this);
        return 0;
    case kWeaponShot58:
        CAvatar__AdjustHealth(avatar, amount);
        return 1;
    case kWeaponFireballA:
    case kWeaponFireball5A:
        if (AvatarRoamGuardian__CanCatch(this) == 0) break;
        *flags = *flags | 1;
        PlayFollowingSound("guardian_catch", avatar, 0);
        if (armed == 0) {
            unk_174 = CreateEmitter("FF_FireballB", &unk_178, &avatar->vel, 0, 0, 0, 0, 0, -1);
            unk_188 = 4.0f;
            item = kWeaponFireballB;
            armed = 1;
            count = kPartHandRight;
            avatar->unk_6374 = HOLDS_FIREBALL_B;
            AvatarRoamGuardian__CreateLight(this);
        } else if (item == kWeaponFireballB) {
            AvatarRoamGuardian__DropFireball(this);
            unk_174 = CreateEmitter("FF_FireballC", &unk_178, &avatar->vel, 0, 0, 0, 0, 0, -1);
            item = kWeaponFireballC;
            armed = 1;
            count = kPartHandRight;
            avatar->unk_6374 = HOLDS_FIREBALL_C;
            AvatarRoamGuardian__CreateLight(this);
        } else if (item == kWeaponFireballC) {
            AvatarRoamGuardian__DropFireball(this);
            unk_174 = CreateEmitter("FF_FireballD", &unk_178, &avatar->vel, 0, 0, 0, 0, 0, -1);
            item = kWeaponFireballD;
            armed = 1;
            count = kPartHandRight;
            avatar->unk_6374 = HOLDS_FIREBALL_D;
            PlayFollowingSound("guardian_orange_loop", avatar, &unk_19C);
            AvatarRoamGuardian__CreateLight(this);
        }
        AvatarRoamGuardian__EndCatch(this);
        return 1;
    default:
        break;
    }
    AvatarRoamGuardian__DropFireball(this);
    return 0;
}

extern "C" {
// Can a fireball be caught now?
int AvatarRoamGuardian__CanCatch(AvatarRoamGuardian* self)
{
    S16 animation = CurrentAnimation(self->avatar);
    if (self->coolingDown && (animation & ANIM_CLASS_MASK) == ANIM_CATCH)
        return (U8)animation == (ANIM_CATCH_READY & 0xFF);
    return 0;
}

// Makes the light of the fireball, in its colour.
void AvatarRoamGuardian__CreateLight(AvatarRoamGuardian* self)
{
    Light* light = (Light*)::operator new(sizeof(Light));
    memset(light, 0, sizeof(Light));
    ColorF color;
    Vec3f pos = self->avatar->CActor::pos;
    switch (self->item) {
    case kWeaponFireballB:
    case kWeaponFireball5B: color.Set(0.59f, 0.92f, 0.99f, 1.0f); break;
    case kWeaponFireballC: color.Set(0.93f, 0.39f, 0.97f, 1.0f); break;
    case kWeaponFireballD: color.Set(1.0f, 0.65f, 0.18f, 1.0f); break;
    default: color.Set(1.0f, 1.0f, 1.0f, 1.0f); break;
    }
    light->color = color;
    light->type = kLight_Point;
    light->SetPos(pos);
    light->SetAttenuation(0.0f, 0.0f, 0.5f);
    LightMgr__AddDynamicLight((char*)&lbl_803D617C, light);
    self->light = (char*)light;
    light->flags |= kLight_On;
}

// Moves the particles and the light with the bone that holds the fireball.
void AvatarRoamGuardian__UpdateFireball(AvatarRoamGuardian* self)
{
    switch (self->count) {
    case kPartJaw: {
        CAvatar* avatar = self->avatar;
        self->unk_178 = CActor__GetBonePos(avatar, CActor__GetBoneMatrixAlt(avatar, "jaw"));
        break;
    }
    case kPartHandRight: {
        CAvatar* avatar = self->avatar;
        self->unk_178 = CActor__GetBonePos(avatar, CActor__GetBoneMatrixAlt(avatar, "handright"));
        break;
    }
    }
    if (self->light) ((Light*)(char*)self->light)->pos = self->unk_178;
}
}

int AvatarRoamGuardian::GetSaveSize() { return 16; }

int AvatarRoamGuardian::Save(void* data, int save)
{
    GuardianRecord* record = (GuardianRecord*)data;
    if (save) {
        record->unk_0 = unk_150;
        record->unk_4 = unk_154;
    } else {
        Begin();
        unk_150 = record->unk_0;
        unk_154 = record->unk_4;
    }
    return AvatarRoamGuardian::GetSaveSize();
}
