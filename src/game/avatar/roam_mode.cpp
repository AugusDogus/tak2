// The roam mode of the avatar (on foot, in all forms): setup, the handlers of the action buttons, requests for states, placing and respawn.
#define OWNS_8012FB14
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/world.h"
#include "math/geom.h"

// AvatarInteractState::step, the interactions with a known meaning.
enum {
    INTERACT_USE_SHRINE = 4,
    INTERACT_AT_PARTNER = 16,           // stands where the partner is
    INTERACT_ON_NOSE = 17,              // held at the nose of the partner
    INTERACT_CHANGE_COSTUME = 18
};

// Animations of the avatar.
enum {
    ANIM_RESPAWN = 0x100,
    ANIM_RESPAWNED = 0x3700
};

extern "C" {
extern const F32 kTwoPi asm("lbl_80406F6C");    // const, the compiler loads it once before the loop

int StartInteraction(AvatarInteractState* state, int step) asm("AvatarInteractState__Start");
int PutAwayHandItem(AvatarInventory* inventory, int) asm("AvatarInventory__EmptyHand");
int AddItem(AvatarInventory* inventory, int item, int flags, float amount) asm("AvatarInventory__AddItem");
void UseDevice(CDevice* device, CAvatar* avatar) asm("CDevice__Use");
void SendEventToAll(CEventDispatcher* events, int id, int data, void* sender) asm("CEventDispatcher__SendToAll");
int PlaySound(const char* name, float volume, void** handle, float) asm("Sfx__Play2D");
int RegisterMethod(CAvatar* avatar, EventFunctor<AvatarModeRoam>* method, const char* name, int) asm("AvatarRegisterScriptMethod");

void AvatarModeRoam__StartCostumeChange(AvatarModeRoam* self);
}

extern template struct FunctorA<AvatarModeRoam>;
extern template struct EventFunctor<AvatarModeRoam>;
extern template struct LazyValue<AvatarModeRoam, RayHit>;
extern template struct LazyValue<AvatarModeRoam, S32>;
extern template struct LazyValue<AvatarModeRoam, F32>;

// The state that becomes current in the next frame.
static inline void SetNextState(AvatarModeRoam* self, AvatarRoamState* state) { OFF(AvatarRoamState*, self, 0x63C) = state; }

static inline CDevice* UsedDevice(CAvatar* avatar) { return (CDevice*)(CActor*)avatar->unk_64DC; }

AvatarModeRoam::AvatarModeRoam(CAvatar* avatar)
    : AvatarMode(avatar),
      on_8(this, &AvatarModeRoam::On_8013070C),
      on_18(this, &AvatarModeRoam::On_80130734),
      on_28(this, &AvatarModeRoam::On_80130828),
      on_38(this, &AvatarModeRoam::On_80130854),
      on_48(this, &AvatarModeRoam::On_80130880),
      on_58(this, &AvatarModeRoam::On_801308AC),
      on_68(this, &AvatarModeRoam::On_801308D8),
      on_78(this, &AvatarModeRoam::On_80130904),
      on_88(this, &AvatarModeRoam::On_80130930),
      on_98(this, &AvatarModeRoam::On_80130AAC),
      on_A8(this, &AvatarModeRoam::On_80130740),
      on_B8(this, &AvatarModeRoam::On_8013079C),
      on_C8(this, &AvatarModeRoam::On_801307F8),
      on_D8(this, &AvatarModeRoam::On_80130B44),
      on_E8(this, &AvatarModeRoam::On_80130BBC),
      on_F8(this, &AvatarModeRoam::On_80130BE4),
      on_108(this, &AvatarModeRoam::On_80130C3C),
      on_118(this, &AvatarModeRoam::On_80130978),
      standard(avatar, this),
      sheep(avatar, this),
      carry(avatar, this),
      web(avatar, this),
      trampoline(avatar, this),
      goTo(avatar, this),
      wallSplat(avatar, this),
      transform(avatar, this),
      squirrel(avatar, this),
      bear(avatar, this),
      boar(avatar, this),
      frog(avatar, this),
      chicken(avatar, this),
      flea(avatar, this),
      look(avatar, this),
      guardian(avatar, this),
      probe(&avatar->box)
{
    ground = 0;
    sampleDirections = 0;
    numSampleDirections = 0;
    for (unsigned i = 0; i < 2; i++) drainEffects[i] = 0;
    slideSound = 0;
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_Footprint, "Footprint", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_RollParticle, "RollParticle", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_SlideParticle, "SlideParticle", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_LandParticle, "LandParticle", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_TestFootprint, "TestFootprint", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_JumpLaunch, "JumpLaunch", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_VariableHeightJump, "VariableHeightJump", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_MidAirDashLaunch, "MidAirDashLaunch", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_HitTripWire, "HitTripWire", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_SetZVel, "SetZVel", this, 0);
    AvatarRegisterScriptFunction(this->avatar, (void*)ScriptThunk_SetYVel, "SetYVel", this, 0);
    RegisterMethod(this->avatar, onTrackFeet.Set(this, &AvatarModeRoam::TrackFeet), "TrackFeet", 0);
    RegisterMethod(this->avatar, onGetProneOrientation.Set(this, &AvatarModeRoam::GetProneOrientation), "GetProneOrientation", 0);
    RegisterMethod(this->avatar, onGetWallOrientation.Set(this, &AvatarModeRoam::GetWallOrientation), "GetWallOrientation", 0);
    RegisterMethod(this->avatar, onOverrideZVel.Set(this, &AvatarModeRoam::OverrideZVel), "OverrideZVel", 0);
}

AvatarModeRoam::~AvatarModeRoam()
{
    delete[] sampleDirections;
    if (slideSound) SfxLoop__Stop(&slideSound);
}

static inline void SetControl(CAvatar* avatar, int on) { S32 v = on; avatar->control->Set(&v); }

// Gives the avatar the values that this mode computes, and prepares the states. The toes are only looked up in levels
// where the avatar walks.
void AvatarModeRoam::Init()
{
    groundHit.Init(this, &AvatarModeRoam::ComputeGroundHit);
    avatar->groundHit = &groundHit;
    isOnGround.Init(this, &AvatarModeRoam::ComputeIsOnGround);
    avatar->isOnGround = &isOnGround;
    floorHeight.Init(this, &AvatarModeRoam::ComputeFloorHeight);
    avatar->floorHeight = &floorHeight;
    ceilingHeight.Init(this, &AvatarModeRoam::ComputeCeilingHeight);
    avatar->ceilingHeight = &ceilingHeight;
    control.Init(this, &AvatarModeRoam::ComputeControl);
    avatar->control = &control;
    SetControl(avatar, 1);
    AvatarRoamTuning__Register((char*)&tuning, (char*)&avatar->tuning);
    standard.AvatarRoamStandard::Init();
    sheep.AvatarRoamSheep::Init();
    carry.AvatarRoamBoomDust::Init();
    web.AvatarRoamWeb::Init();
    goTo.AvatarRoam_36D4E0::Init();
    wallSplat.AvatarRoamWallSplat::Init();
    transform.AvatarRoamTransform::Init();
    squirrel.AvatarRoamSquirrel::Init();
    bear.AvatarRoamBear::Init();
    boar.AvatarRoamBoar::Init();
    frog.AvatarRoamFrog::Init();
    chicken.AvatarRoamChicken::Init();
    guardian.AvatarRoamGuardian::Init();
    yawMode = 3;
    unk_2960 = 0;
    unk_2968 = 0;
    speedMode = 0;
    unk_27F0 = 0.0f;
    goalSpeed = 0.0f;
    int level = gWorld->setup->level;
    if (level != LEVEL_ST1RR1 && level != LEVEL_ST1RR2 && level != LEVEL_ST2RR3 && level != LEVEL_D_KUALIFIER
        && level != LEVEL_D_KRASHKOURSE) {
        CActor__GetBoneMatrix(avatar, "toesleft", &toesLeftBone);
        CActor__GetBoneMatrix(avatar, "toesright", &toesRightBone);
    }
    unk_2980 = 0;
    unk_28D8 = 0.0f;
    unk_2804 = 0.0f;
}

void AvatarModeRoam::TuningChanged()
{
    AvatarRoamTuning* t = &tuning;
    AvatarRoamTuning__ResolveSurfaces(t);
    AvatarSetScriptVarFloat(avatar, "hardFallSpeed", tuning.form->HardFallSpeed, 0);
    maxSlopeCos = cosf(Rad(tuning.form->MaxSlopeDeg));
    slickSlopeCos = cosf(Rad(tuning.form->SlickSlopeDeg));
    if (numSampleDirections != t->NumSurfaceSamples) {
        numSampleDirections = t->NumSurfaceSamples;
        delete[] sampleDirections;
        sampleDirections = new Vec2f[numSampleDirections];
        for (int i = 0; i < numSampleDirections; i++) {
            float angle = (float)i * kTwoPi / (float)numSampleDirections;
            sampleDirections[i].x = sinf(angle);
            sampleDirections[i].y = cosf(angle);
        }
    }
    transform.AvatarRoamTransform::TuningChanged();
    squirrel.AvatarRoamSquirrel::TuningChanged();
    chicken.AvatarRoamChicken::TuningChanged();
    unk_295C = avatar->tuning.Gravity / tuning.MinMidAirDashDescentSpeed;
}

extern "C" {
void AvatarModeRoam__UseDevice(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    UseDevice(UsedDevice(avatar), avatar);
}

void AvatarModeRoam__StartStandard(AvatarModeRoam* self) { SetNextState(self, &self->standard); }

void AvatarModeRoam__StartSheep(AvatarModeRoam* self)
{
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
    PutAwayHandItem(self->avatar->inventory, 0);
    SetNextState(self, &self->sheep);
}

void AvatarModeRoam__StartCarry(AvatarModeRoam* self)
{
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
    PutAwayHandItem(self->avatar->inventory, 0);
    SetNextState(self, &self->carry);
}

static inline bool WearsGuise(AvatarInventory* inventory)
{
    bool wears = true;
    if (!inventory->guise) wears = false;
    return wears;
}

void AvatarModeRoam__StartFlea(AvatarModeRoam* self)
{
    if (!WearsGuise(self->avatar->inventory)) SetNextState(self, &self->flea);
}

// The next functions start an interaction, which takes over from the roam mode.
int fn_80130828(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 1); }
int fn_80130854(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 3); }
int AvatarModeRoam__StartUseShrine(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, INTERACT_USE_SHRINE); }
int fn_801308AC(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 5); }
int fn_801308D8(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 11); }
int fn_80130904(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 6); }

int fn_80130930(AvatarModeRoam* self)
{
    PutAwayHandItem(self->avatar->inventory, 0);
    return StartInteraction(&self->avatar->interactMode.state, 7);
}

// Sends the event that a script has set for the action button, once.
void AvatarModeRoam__SendUseEvent(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    int event = avatar->useEvent;
    if (event) {
        SendEventToAll(&gEvents, event, 0, avatar);
        self->avatar->useEvent = 0;
    }
}

void fn_801309CC(AvatarModeRoam* self) { StartInteraction(&self->avatar->interactMode.state, 15); }

void fn_801309F8(AvatarModeRoam* self, CActor* partner)
{
    StartInteraction(&self->avatar->interactMode.state, INTERACT_AT_PARTNER);
    OFF(CActor*, &self->avatar->interactMode, 0x27C) = partner;
}

void fn_80130A3C(AvatarModeRoam* self, CActor* partner)
{
    StartInteraction(&self->avatar->interactMode.state, INTERACT_ON_NOSE);
    OFF(CActor*, &self->avatar->interactMode, 0x27C) = partner;
}

void AvatarModeRoam__StartCostumeChange(AvatarModeRoam* self) { StartInteraction(&self->avatar->interactMode.state, INTERACT_CHANGE_COSTUME); }
int fn_80130AAC(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 8); }

// Steers the falling avatar to a goal if it can still get there.
void AvatarModeRoam__StartGoTo(AvatarModeRoam* self, Vec3f* goal, float minDrop, float speed, float slack)
{
    AvatarRoam_36D4E0* goTo = &self->goTo;
    if (AvatarRoamGoTo__CanReach(goTo, goal, minDrop, speed, slack)) {
        AvatarRoamGoTo__SetGoal(goTo, goal, speed);
        SetNextState(self, goTo);
    }
}

void AvatarModeRoam__StartWallSplat(AvatarModeRoam* self) { SetNextState(self, &self->wallSplat); }

// Uses an animal totem: its id is the item that turns the avatar into the animal. The press after that only clears unk_228.
void AvatarModeRoam__UseAnimalTotem(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    int wasUsed = avatar->unk_228;
    avatar->unk_228 = 0;
    if (wasUsed) return;
    CAvatar* user = self->avatar;
    UseDevice(UsedDevice(user), user);
    CAvatar* owner = self->avatar;
    AddItem(owner->inventory, UsedDevice(owner)->id, 0, 1.0f);
    self->avatar->unk_228 = 1;
}

void fn_80130BBC(AvatarModeRoam* self) { CWorld__ShowAlchemyCards(gWorld, 1); }

// Chooses an animal: uses the device and changes the costume.
void AvatarModeRoam__UseChooseAnimal(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    UseDevice(UsedDevice(avatar), avatar);
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
    AvatarModeRoam__StartCostumeChange(self);
}

void AvatarModeRoam__StartLook(AvatarModeRoam* self) { SetNextState(self, &self->look); }
}

int AvatarModeRoam::AcceptsStart(Vec3f* pos, float heading) { return 1; }

static inline int Bool(int v) { int r = 0; if (v) r = 1; return r; }
static inline void SetGoal(LazyValueBase* value, const AvatarGoal& goal) { value->Set(&goal); }
static inline void SetHeight(LazyValueBase* value, const F32& y) { value->Set(&y); }

// Puts the avatar at rest at a place, on the ground below it if there is any, and moves it with the actor it stands on.
// The standard state is placed as well.
void AvatarModeRoam::Place(Vec3f* pos, float heading)
{
    avatar->yaw = WrapPiN(heading);
    avatar->rot.SetRotY(avatar->yaw);
    avatar->CActor::pos = *pos;
    ZeroVec(avatar->vel);
    ZeroVec(avatar->angVel);
    ZeroVec(push);
    goalYaw = avatar->yaw;
    RayHit hit;
    avatar->groundHit->Get(&hit);
    if (hit.surface != 0xFF) {
        avatar->CActor::pos.y = Y(hit.pos);
        F32 y = Y(hit.pos);
        SetHeight(avatar->floorHeight, y);
        SetY(hit.pos, y);
    }
    groundPos = avatar->CActor::pos;
    unk_28D4 = 0;
    unk_28D8 = 0.0f;
    if (hit.surface != 0xFF && !(hit.normal.y < 1e-6f)) {
        AvatarModeRoam__SetGround(this, (int)(CActor*)hit.actor);
        AvatarModeRoam__SetGroundPlane(this, &hit);
        if (ground) {
            Vec3f spin = ground->angVel * ground->rot;
            avatar->angVel.Set(0.0f, spin.y, 0.0f);
            AvatarModeRoam__GetActorVelocityAt(this, ground, &groundPos, &avatar->vel);
        }
        onGround = 1;
    } else {
        AvatarModeRoam__SetGround(this, 0);
        onGround = 0;
        unk_2830 = 0.0f;
    }
    unk_28E8 = avatar->vel.y;
    avatar->isOnGround->Set(&onGround);
    SetControl(avatar, 1);
    CAvatar__SetNoCollideActor((char*)(CAvatar*)avatar, 0);
    AvatarGoal none;
    none.kind = 0;
    SetGoal(avatar->goal, none);
    CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "onGround", Bool(onGround), 0);
    AvatarSetScriptVarFloat(avatar, "turnRate", 0.0f, 0);
    AvatarSetScriptVarFloat(avatar, "longitudinalSpeed", 0.0f, 0);
    AvatarSetScriptVarFloat(avatar, "verticalSpeed", 0.0f, 0);
    CActor__SetAnimScriptVarInt((char*)(CAvatar*)avatar, "underControl", 1, 0);
    SetNextState(this, &standard);
    OFF(AvatarRoamState*, this, 0x63C)->Place(pos, heading);
}

// The avatar appears. After the first time it stays hidden for a second behind an effect; AvatarMode_v05 shows it then.
void AvatarModeRoam::AvatarMode_v04()
{
    CAvatar__StartAnimation(avatar, ANIM_RESPAWN, 1, 1, 0, 1);
    avatar->forceAnimation = 1;
    if (avatar->unk_636C > 0) {
        avatar->Actor_v11(1);
        avatar->stunTime = 1.0f;
        CAvatar__EnableControl(avatar, 0);
        ParticleEffect__Spawn("TakAppear", &avatar->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        void* sound;
        if (AvatarModeRoam__GetStateId(this) == AVATAR_ROAM_GUARDIAN) {
            PlaySound("guardian_respawn", 1.0f, &sound, 0.0f);
            CAvatar__SetHealth(avatar, avatar->maxHealth);
        } else {
            PlaySound("tak_respawn", 1.0f, &sound, 0.0f);
        }
        Sound__SetHandleVolumeAndPitch(sound, 1.0f, 1.0f);
        if (sound) VoiceHandle__Destroy(sound, 3);
        PlayRespawnVoiceOver((char*)(CAvatar*)avatar);
    }
    avatar->unk_636C++;
}

// Ends the time in which the avatar is hidden, and protects it for three seconds.
void AvatarModeRoam::AvatarMode_v05()
{
    if (avatar->stunTime > 0.0f) {
        Approach(avatar->stunTime, 0.0f, gTime.dt);
        if (avatar->stunTime == 0.0f) {
            int player = avatar->playerIndex;
            avatar->Actor_v11(0);
            SendEventToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0xA2, player, avatar);
            CAvatar__StartAnimation(avatar, ANIM_RESPAWNED, 1, 1, 0, 1);
            avatar->invulnerableTime = 3.0f;
        }
    }
}
