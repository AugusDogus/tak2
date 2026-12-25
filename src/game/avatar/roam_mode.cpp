// The roam mode of the avatar (on foot, in all forms): setup, the handlers of the action button, requests for states, placing
// and respawn.
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/query.h"
#include "game/world.h"
#include "math/geom.h"
#include "game/inline/avatar_helpers.h"

extern "C" {
int StartInteraction(AvatarInteractState* state, int step) asm("AvatarInteractState__Start");
int PutAwayHandItem(AvatarInventory* inventory, int) asm("AvatarInventory__EmptyHand");
void SendEventToAll(CEventDispatcher* events, int id, int data, void* sender) asm("CEventDispatcher__SendToAll");
int PlaySound_RoamMode(const char* name, float volume, void** handle, float) asm("Sfx__Play2D");
}

#ifndef WHOLE_UNIT
extern template struct FunctorA<AvatarModeRoam>;
#ifndef WHOLE_UNIT
extern template struct EventFunctor<AvatarModeRoam>;
extern template struct LazyValue<AvatarModeRoam, RayHit>;
extern template struct LazyValue<AvatarModeRoam, S32>;
#endif
extern template struct LazyValue<AvatarModeRoam, F32>;
#endif

extern "C" {
// Tables by FootEffect.
SurfaceVolumes kSurfaceStepVolumes[NUM_FOOT_EFFECTS] = {
    { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f },    // FOOT_DEFAULT
    { 0.45f, 0.5f, 0.5f, 0.5f, 1.0f },    // FOOT_ICE
    { 0.55f, 0.5f, 0.5f, 0.7f, 0.7f },    // FOOT_WATER
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_SAND
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_STONE
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_DIRT
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_HOT
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_GRASS
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_SLIPPERY
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_METAL
    { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f },    // FOOT_WOOD
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_SNOW
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_MUD
    { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f },    // FOOT_LEAFY
    { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f },    // FOOT_SLIPPERY_TIPPY
    { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f },    // FOOT_BRIDGE
    { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f },    // FOOT_MUSHROOM
    { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f },    // FOOT_FEATHER
    { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f },    // FOOT_WET_BEACH
    { 0.45f, 0.8f, 0.8f, 0.8f, 1.0f },    // FOOT_MUCK
    { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f },    // FOOT_SWAMP
};
S32 kSurfaceTakesFootprints[NUM_FOOT_EFFECTS] = { 1, 0, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1 };
GP(const char) kWalkStepEffects[NUM_FOOT_EFFECTS] = {
    "foot_dust_light", "snow_footfall", "foot_water", "foot_sand", "foot_dust_light", "foot_dust_light", "foot_hot",
    "foot_grass", "foot_dust_light", "foot_dust_light", "foot_dust_light", "foot_dust_light", "mudstep", "LeafStep",
    "foot_dust_light", "", "foot_mushroom", "chicken_feather", "foot_beach", "foot_muck_walk", "sogstep"
};
GP(const char) kWalkOtherFootEffects[NUM_FOOT_EFFECTS] = {
    "foot_dust_light", "snow_footfall", "foot_water", "foot_sand", "foot_dust_light", "foot_dust_light", "foot_hot",
    "foot_grass", "foot_dust_light", "foot_dust_light", "foot_dust_light", "foot_dust_light", "mudstep", "LeafStep",
    "foot_dust_light", "", "foot_mushroom", "chicken_feather", "foot_beach", "foot_muck_walk", "sogstep"
};
GP(const char) kRunStepEffects[NUM_FOOT_EFFECTS] = {
    "foot_dust_light", "snow_footfall", "foot_water", "foot_sand", "foot_dust_light", "foot_dust_light", "foot_hot",
    "foot_grass", "foot_dust_light", "foot_dust_light", "foot_dust_light", "foot_dust_light", "mudstep", "LeafRun",
    "foot_dust_light", "", "foot_mushroom", "chicken_feather", "foot_beach", "foot_muck_run", "sogstep"
};
GP(const char) kRunOtherFootEffects[NUM_FOOT_EFFECTS] = {
    "foot_dust_light", "snow_footfall", "foot_water", "foot_sand", "foot_dust_light", "foot_dust_light", "foot_hot",
    "foot_grass", "foot_dust_light", "foot_dust_light", "foot_dust_light", "foot_dust_light", "mudstep", "LeafRun",
    "foot_dust_light", "", "foot_mushroom", "chicken_feather", "foot_beach", "foot_muck_run", "sogstep"
};
GP(const char) kWalkStepSounds[NUM_FOOT_EFFECTS] = {
    "walk_default", "walk_ice", "walk_water", "walk_sand", "walk_stone", "walk_dirt", "walk_hot", "walk_grass",
    "walk_slippery", "walk_metal", "walk_wood", "walk_snow", "walk_mud", "walk_leafy", "walk_slippery_tippy", "walk_bridge",
    "walk_mushroom", "walk_feather", "walk_wetbeach", "walk_muck", "walk_swamp"
};
GP(const char) kRunStepSounds[NUM_FOOT_EFFECTS] = {
    "run_default", "run_ice", "run_water", "run_sand", "run_stone", "run_dirt", "run_hot", "run_grass", "run_slippery",
    "run_metal", "run_wood", "run_snow", "run_mud", "run_leafy", "run_slippery_tippy", "run_bridge", "run_mushroom",
    "run_feather", "run_wetbeach", "run_muck", "run_swamp"
};
GP(const char) kLandSounds[NUM_FOOT_EFFECTS] = {
    "land_default", "land_ice", "land_water", "land_sand", "land_stone", "land_dirt", "land_hot", "land_grass",
    "land_slippery", "land_metal", "land_wood", "land_snow", "land_mud", "land_leafy", "land_slippery_tippy", "land_bridge",
    "land_mushroom", "land_feather", "land_wetbeach", "land_muck", "land_swamp"
};
GP(const char) kRollEffects[NUM_FOOT_EFFECTS] = {
    "Dive_dust_light", "Dive_Snow", "Dive_water", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "Dive_hot",
    "Dive_grass", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "Dive_Grass",
    "Dive_dust_light", "", "Dive_mushroom", "chicken_feather", "Dive_water", "Dive_dust_light", "Dive_dust_light"
};
GP(const char) kLandEffects[NUM_FOOT_EFFECTS] = {
    "BodyThump", "BodyFall_Snow", "splashTak", "BodyThump", "BodyThump", "BodyThump", "", "BodyFall_Grass", "", "",
    "BodyThump", "BodyFall_Snow", "", "", "BodyThump", "", "", "", "", "", ""
};
GP(const char) kSlideEffects[NUM_FOOT_EFFECTS] = {
    "Dive_dust_light", "Dive_Snow", "Dive_water", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "Dive_hot",
    "Dive_grass", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "Dive_dust_light", "LeafLand",
    "Dive_dust_light", "", "Dive_mushroom", "chicken_feather", "Dive_water", "Dive_dust_light", "Dive_dust_light"
};
// Not used by any code. The meaning is unknown: every three entries have the same value.
F32 lbl_803A312C[21] = {
    1.0f, 1.0f, 1.0f, 0.9f, 0.9f, 0.9f, 0.8f, 0.8f, 0.8f, 0.7f, 0.7f, 0.7f, 0.6f, 0.6f, 0.6f, 0.5f, 0.5f, 0.5f, 0.4f, 0.4f,
    0.4f
};
}

// The state that becomes current in the next frame.
static inline void SetNextState(AvatarModeRoam* self, AvatarRoamState* state) { self->next = state; }

static inline CDevice* UsedDevice(CAvatar* avatar) { return (CDevice*)(CActor*)avatar->usedDevice; }

AvatarModeRoam::AvatarModeRoam(CAvatar* avatar)
    : AvatarMode(avatar),
      onUseDevice(this, &AvatarModeRoam::OnUseDevice),
      onStartStandard(this, &AvatarModeRoam::OnStartStandard),
      onTakeTouched(this, &AvatarModeRoam::OnTakeTouched),
      onInteraction3(this, &AvatarModeRoam::OnInteraction3),
      onStartUseShrine(this, &AvatarModeRoam::OnStartUseShrine),
      onInteraction5(this, &AvatarModeRoam::OnInteraction5),
      onInteraction11(this, &AvatarModeRoam::OnInteraction11),
      onInteraction6(this, &AvatarModeRoam::OnInteraction6),
      onTurnDevice(this, &AvatarModeRoam::OnTurnDevice),
      onInteraction8(this, &AvatarModeRoam::OnInteraction8),
      onStartSheep(this, &AvatarModeRoam::OnStartSheep),
      onStartCarry(this, &AvatarModeRoam::OnStartCarry),
      onStartFlea(this, &AvatarModeRoam::OnStartFlea),
      onUseAnimalTotem(this, &AvatarModeRoam::OnUseAnimalTotem),
      onShowAlchemyCards(this, &AvatarModeRoam::OnShowAlchemyCards),
      onUseChooseAnimal(this, &AvatarModeRoam::OnUseChooseAnimal),
      onStartLook(this, &AvatarModeRoam::OnStartLook),
      onSendUseEvent(this, &AvatarModeRoam::OnSendUseEvent),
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
    for (unsigned i = 0; i < 2; i++) footFireEffects[i] = 0;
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
    AvatarRegisterScriptMethod(this->avatar, onTrackFeet.Set(this, &AvatarModeRoam::TrackFeet), "TrackFeet", 0);
    AvatarRegisterScriptMethod(this->avatar, onGetProneOrientation.Set(this, &AvatarModeRoam::GetProneOrientation),
        "GetProneOrientation", 0);
    AvatarRegisterScriptMethod(this->avatar, onGetWallOrientation.Set(this, &AvatarModeRoam::GetWallOrientation),
        "GetWallOrientation", 0);
    AvatarRegisterScriptMethod(this->avatar, onOverrideZVel.Set(this, &AvatarModeRoam::OverrideZVel), "OverrideZVel", 0);
}

AvatarModeRoam::~AvatarModeRoam()
{
    delete[] sampleDirections;
    if (slideSound) SfxLoop__Stop(&slideSound);
}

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
    AvatarRoamTuning__Register(&tuning, &avatar->tuning);
    standard.AvatarRoamStandard::Init();
    sheep.AvatarRoamSheep::Init();
    carry.AvatarRoamBoomDust::Init();
    web.AvatarRoamWeb::Init();
    goTo.AvatarRoamGoTo::Init();
    wallSplat.AvatarRoamWallSplat::Init();
    transform.AvatarRoamTransform::Init();
    squirrel.AvatarRoamSquirrel::Init();
    bear.AvatarRoamBear::Init();
    boar.AvatarRoamBoar::Init();
    frog.AvatarRoamFrog::Init();
    chicken.AvatarRoamChicken::Init();
    guardian.AvatarRoamGuardian::Init();
    yawMode = AVATAR_YAW_RATE_ON_GROUND;
    thrown = 0;
    startWithoutControl = 0;
    speedMode = AVATAR_SPEED_FORWARD;
    goalYawRate = 0.0f;
    goalSpeed = 0.0f;
    int level = gWorld->setup->level;
    if (level != LEVEL_ST1RR1 && level != LEVEL_ST1RR2 && level != LEVEL_ST2RR3 && level != LEVEL_D_KUALIFIER
        && level != LEVEL_D_KRASHKOURSE) {
        CActor__FindBoneId(avatar, "toesleft", &toesLeftBone);
        CActor__FindBoneId(avatar, "toesright", &toesRightBone);
    }
    unk_2980 = 0;
    footLift = 0.0f;
    timeInAir = 0.0f;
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
    midAirDashDrag = avatar->tuning.Gravity / tuning.MinMidAirDashDescentSpeed;
}

extern "C" {
void AvatarModeRoam__UseDevice(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    CDevice__Use(UsedDevice(avatar), avatar);
}

void AvatarModeRoam__StartStandard(AvatarModeRoam* self) { SetNextState(self, &self->standard); }

void AvatarModeRoam__StartSheep(AvatarModeRoam* self)
{
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);
    PutAwayHandItem(self->avatar->inventory, 0);
    SetNextState(self, &self->sheep);
}

void AvatarModeRoam__StartCarry(AvatarModeRoam* self)
{
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);
    PutAwayHandItem(self->avatar->inventory, 0);
    SetNextState(self, &self->carry);
}

#ifdef WHOLE_UNIT
// A function that retail's linker dropped, only its constant 0 is left. Nothing starts the web state any more, so it can have
// been the one that did; the code is a guess after its two neighbours.
void AvatarModeRoam__Dropped(AvatarModeRoam* self)
{
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);
    PutAwayHandItem(self->avatar->inventory, 0);
    SetNextState(self, &self->web);
}
#endif

void AvatarModeRoam__StartFlea(AvatarModeRoam* self)
{
    if (!WearsAnyGuise(self->avatar->inventory)) SetNextState(self, &self->flea);
}

// The next functions start an interaction, which takes over from the roam mode.
int AvatarModeRoam__TakeTouched(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, AVATAR_INTERACT_TAKE_TOUCHED); }
int AvatarModeRoam__StartInteraction3(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 3); }
int AvatarModeRoam__StartUseShrine(AvatarModeRoam* self)
{
    return StartInteraction(&self->avatar->interactMode.state, AVATAR_INTERACT_USE_SHRINE);
}
int AvatarModeRoam__StartInteraction5(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 5); }
int AvatarModeRoam__StartInteraction11(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 11); }
int AvatarModeRoam__StartInteraction6(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 6); }

int AvatarModeRoam__TurnDevice(AvatarModeRoam* self)
{
    PutAwayHandItem(self->avatar->inventory, 0);
    return StartInteraction(&self->avatar->interactMode.state, AVATAR_INTERACT_TURN_DEVICE);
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

void AvatarModeRoam__StartInteraction15(AvatarModeRoam* self) { StartInteraction(&self->avatar->interactMode.state, 15); }

void AvatarModeRoam__StartAtPartner(AvatarModeRoam* self, CActor* partner)
{
    StartInteraction(&self->avatar->interactMode.state, AVATAR_INTERACT_AT_PARTNER);
    self->avatar->interactMode.partner = partner;
}

void AvatarModeRoam__StartOnNose(AvatarModeRoam* self, CActor* partner)
{
    StartInteraction(&self->avatar->interactMode.state, AVATAR_INTERACT_ON_NOSE);
    self->avatar->interactMode.partner = partner;
}

void AvatarModeRoam__StartCostumeChange(AvatarModeRoam* self)
{
    StartInteraction(&self->avatar->interactMode.state, AVATAR_INTERACT_CHANGE_COSTUME);
}
int AvatarModeRoam__StartInteraction8(AvatarModeRoam* self) { return StartInteraction(&self->avatar->interactMode.state, 8); }

// Steers the falling avatar to a goal if it can still get there.
void AvatarModeRoam__StartGoTo(AvatarModeRoam* self, Vec3f* goal, float minDrop, float speed, float slack)
{
    AvatarRoamGoTo* goTo = &self->goTo;
    if (AvatarRoamGoTo__CanReach(goTo, goal, minDrop, speed, slack)) {
        AvatarRoamGoTo__SetGoal(goTo, *goal, speed);
        SetNextState(self, goTo);
    }
}

void AvatarModeRoam__StartWallSplat(AvatarModeRoam* self) { SetNextState(self, &self->wallSplat); }

// Uses an animal totem: its id is the item that turns the avatar into the animal. The press after that only clears formButtonUsed.
void AvatarModeRoam__UseAnimalTotem(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    int wasUsed = avatar->formButtonUsed;
    avatar->formButtonUsed = 0;
    if (wasUsed) return;
    CAvatar* user = self->avatar;
    CDevice__Use(UsedDevice(user), user);
    CAvatar* owner = self->avatar;
    AvatarInventory__AddItem(owner->inventory, UsedDevice(owner)->id, 0, 1.0f);
    self->avatar->formButtonUsed = 1;
}

void AvatarModeRoam__ShowAlchemyCards(AvatarModeRoam* self) { CWorld__ShowAlchemyCards(gWorld, 1); }

// Chooses an animal: uses the device and changes the costume.
void AvatarModeRoam__UseChooseAnimal(AvatarModeRoam* self)
{
    CAvatar* avatar = self->avatar;
    CDevice__Use(UsedDevice(avatar), avatar);
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);
    AvatarModeRoam__StartCostumeChange(self);
}

void AvatarModeRoam__StartLook(AvatarModeRoam* self) { SetNextState(self, &self->look); }
}

int AvatarModeRoam::AcceptsStart(Vec3f* pos, float heading) { return 1; }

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
    trackFeet = 0;
    footLift = 0.0f;
    if (hit.surface != 0xFF && !(hit.normal.y < 1e-6f)) {
        AvatarModeRoam__SetGround(this, hit.actor);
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
        heightAboveGround = 0.0f;
    }
    smoothVerticalSpeed = avatar->vel.y;
    avatar->isOnGround->Set(&onGround);
    SetControl(avatar, 1);
    CAvatar__SetNoCollideActor(avatar, 0);
    AvatarGoal none;
    none.kind = AVATAR_GOAL_NONE;
    SetGoal(avatar->goal, none);
    CActor__SetAnimScriptVarInt((CAvatar*)avatar, "onGround", Bool(onGround), 0);
    AvatarSetScriptVarFloat(avatar, "turnRate", 0.0f, 0);
    AvatarSetScriptVarFloat(avatar, "longitudinalSpeed", 0.0f, 0);
    AvatarSetScriptVarFloat(avatar, "verticalSpeed", 0.0f, 0);
    CActor__SetAnimScriptVarInt((CAvatar*)avatar, "underControl", 1, 0);
    SetNextState(this, &standard);
    next->Place(pos, heading);
}

// The avatar appears. After the first time it stays hidden for a second behind an effect; UpdateAppear shows it then.
void AvatarModeRoam::Appear()
{
    CAvatar__StartAnimation(avatar, AVATAR_ANIM_STAND, 1, 1, 0, 1);
    avatar->forceAnimation = 1;
    if (avatar->timesAppeared > 0) {
        avatar->Hide(1);
        avatar->stunTime = 1.0f;
        CAvatar__EnableControl(avatar, 0);
        ParticleEffect__Spawn("TakAppear", &avatar->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        void* sound;
        if (AvatarModeRoam__GetStateId(this) == AVATAR_ROAM_GUARDIAN) {
            PlaySound_RoamMode("guardian_respawn", 1.0f, &sound, 0.0f);
            CAvatar__SetHealth(avatar, avatar->maxHealth);
        } else {
            PlaySound_RoamMode("tak_respawn", 1.0f, &sound, 0.0f);
        }
        Sound__SetHandleEffectSend((S32)sound, 1.0f, 1.0f);
        if (sound) VoiceHandle__Destroy((VoiceHandle*)sound, 3);
        PlayRespawnVoiceOver(avatar);
    }
    avatar->timesAppeared++;
}

// Ends the time in which the avatar is hidden, and protects it for three seconds.
void AvatarModeRoam::UpdateAppear()
{
    if (avatar->stunTime > 0.0f) {
        Approach(avatar->stunTime, 0.0f, gTime.dt);
        if (avatar->stunTime == 0.0f) {
            int player = avatar->playerIndex;
            avatar->Hide(0);
            SendEventToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0xA2, player, avatar);
            CAvatar__StartAnimation(avatar, AVATAR_ANIM_RESPAWNED, 1, 1, 0, 1);
            avatar->invulnerableTime = 3.0f;
        }
    }
}

#include "math/plain_calls_end.h"
