// The avatar as a whole: destructor and setup, what pickups do to it, its event handler, and access to its pad and goal.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/variables.h"
#include "game/water.h"
#include "game/world.h"
#include "game/inline/avatar_helpers.h"
#include "game/inline/helpers.h"

// Collectible that feeds the alchemy, by the name of its model.
struct AlchemyIngredient {
    GP(const char) model;
    S32 item;                           // not used; the vegetables have the kind of the pickup here
    F32 amount;
};

extern "C" {
extern char CAvatar__vtable[], lbl_8036A930[], lbl_8036A910[], lbl_8036A8E8[];    // of CAvatar and its three other bases
extern char ActorInterface__vtable[], WaterPoolFloater__vtable[];     // ActorInterface, WaterPoolFloater
extern GP(Skeleton) lbl_803C5550[];
extern Vec3f kUpVector;                              // up, the direction to an actor at the same place

int CreateEmitter_AvatarCore(const char* name, Vec3f* pos, Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int ScaleVolume(CAvatar* self, const char* bone, const Vec3f& scale) asm("CProtagonist__ScaleBoneVolume");
int MoveVolume(CAvatar* self, const char* bone, const Vec3f& offset) asm("CProtagonist__MoveBoneVolume");
void AddWaterFloater(CSplashMgr* splashes, AvatarInterface* floater) asm("Water__AddWakeActor");
void SendEvent_AvatarCore(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
}

// 10 animals, 10 minerals, 10 vegetables.
static AlchemyIngredient gAlchemyIngredients[30] = {
    { "ALCMY_A_red_butterfly", AVATAR_ITEM_ALCHEMY_ANIMAL, 50.0f },
    { "ALCMY_A_yellow_dragonfly", AVATAR_ITEM_ALCHEMY_ANIMAL, 25.0f },
    { "ALCMY_A_green_fly", AVATAR_ITEM_ALCHEMY_ANIMAL, 10.0f },
    { "ALCMY_A_blue_beetle", AVATAR_ITEM_ALCHEMY_ANIMAL, 5.0f },
    { "ALCMY_A_blue_butterfly", AVATAR_ITEM_ALCHEMY_ANIMAL, 5.0f },
    { "ALCMY_A_purple_grub", AVATAR_ITEM_ALCHEMY_ANIMAL, 1.0f },
    { "ALCMY_A_purple_fly", AVATAR_ITEM_ALCHEMY_ANIMAL, 1.0f },
    { "ALCMY_A_dream_fly", AVATAR_ITEM_ALCHEMY_ANIMAL, 5.0f },
    { "ALCMY_A_dream_slug", AVATAR_ITEM_ALCHEMY_ANIMAL, 1.0f },
    { "ALCMY_A_dream_slugbig", AVATAR_ITEM_ALCHEMY_ANIMAL, 50.0f },
    { "ALCMY_Mineral_Red", AVATAR_ITEM_ALCHEMY_MINERAL, 50.0f },
    { "ALCMY_Mineral_Yellow", AVATAR_ITEM_ALCHEMY_MINERAL, 25.0f },
    { "ALCMY_Mineral_Green", AVATAR_ITEM_ALCHEMY_MINERAL, 10.0f },
    { "ALCMY_Mineral_Blue", AVATAR_ITEM_ALCHEMY_MINERAL, 5.0f },
    { "ALCMY_Mineral_Purple", AVATAR_ITEM_ALCHEMY_MINERAL, 1.0f },
    { "ALCMY_Mineral_DR_Red", AVATAR_ITEM_ALCHEMY_MINERAL, 50.0f },
    { "ALCMY_Mineral_DR_Yellow", AVATAR_ITEM_ALCHEMY_MINERAL, 25.0f },
    { "ALCMY_Mineral_DR_Green", AVATAR_ITEM_ALCHEMY_MINERAL, 10.0f },
    { "ALCMY_Mineral_DR_Blue", AVATAR_ITEM_ALCHEMY_MINERAL, 5.0f },
    { "ALCMY_Mineral_DR_Purple", AVATAR_ITEM_ALCHEMY_MINERAL, 1.0f },
    { "ALCMY_V_Purple_Berry", PICKUP_ALCHEMY_VEGETABLE, 1.0f },
    { "ALCMY_V_blue_berry", PICKUP_ALCHEMY_VEGETABLE, 5.0f },
    { "ALCMY_V_green_pear", PICKUP_ALCHEMY_VEGETABLE, 10.0f },
    { "ALCMY_V_yellow_squash", PICKUP_ALCHEMY_VEGETABLE, 25.0f },
    { "ALCMY_V_red_melon", PICKUP_ALCHEMY_VEGETABLE, 50.0f },
    { "ALCMY_V_purple_pinecone", PICKUP_ALCHEMY_VEGETABLE, 1.0f },
    { "ALCMY_V_blue_pinecone", PICKUP_ALCHEMY_VEGETABLE, 5.0f },
    { "ALCMY_V_green_pinecone", PICKUP_ALCHEMY_VEGETABLE, 10.0f },
    { "ALCMY_V_yellow_pinecone", PICKUP_ALCHEMY_VEGETABLE, 25.0f },
    { "ALCMY_V_red_pinecone", PICKUP_ALCHEMY_VEGETABLE, 50.0f },
};

// The end of the inline destructors: a base gets its own vtable back.
static inline void DestroyFloater(AvatarInterface& floater) { OFF(char*, &floater, 0x18) = WaterPoolFloater__vtable; }

static inline void SetFrame_AvatarCore(ObbShape& box, Mtx33* rot, Vec3f* pos)
{
    box.rot = rot;
    box.pos = pos;
}
static inline void GetPath(const LoadContext* files, char* path) { strcpy(path, files->path); }
static inline int IsUnlocked(const char* name)
{
    int value = CPersistentData__GetInt(&gGame->persistentData, name);
    int unlocked = 1;
    if (!value) unlocked = 0;
    return unlocked;
}

extern "C" {
// Ends the transformations and the state, releases sounds and effects, then destroys the members and the bases.
// Only every other camera override is freed: the loop removes the first one while its index grows.
void CAvatar__dtor(CAvatar* self, int flags)
{
    OFF(char*, self, 0x190) = lbl_8036A930;
    OFF(char*, self, 0x1AC) = lbl_8036A910;
    OFF(char*, self, 0x1C8) = lbl_8036A8E8;
    OFF(char*, self, 0x30) = CAvatar__vtable;
    CAvatar__EndTransformations(self, 0);
    ItemDisplay__Destroy();
    self->held = 0;
    self->state->End();
    if (self->input && self->input->owned) delete self->input;
    Task__KillMatching(0x1B000000, 0xFF000000);
    if (self->powerSound) {
        SfxLoop__Stop(&self->powerSound);
        self->powerSound = 0;
    }
    if (self->tether) {
        SwooshStreak__Free(self->tether);
        self->tether = 0;
    }
    if (self->snowTrack) delete self->snowTrack;
    AvatarInventory__SetAvatar(self->inventory, 0);
    CAvatar__DestroyPowerEffect(self);
    JujuGauge__Destroy(self->playerIndex);
    if (gGame->guise) GuiseIcon__Destroy();
    if (self->ts->skeleton == lbl_803C5550[0]) self->ts->skeleton = 0;
    SfxLoop__Stop(&self->spiritSound.id);
    SfxLoop__Stop(&self->spiritRumble.id);
    SfxLoop__Stop(&self->scriptSound);
    for (int i = 0; i < self->cameraOverrides.Count(); i++) {
        AvatarCameraOverride* first = self->cameraOverrides[0];
        self->cameraOverrides.RemoveAt(0);
        delete first;
    }

    self->doorTimerText.TextItem::~TextItem();
    self->voice.AvatarVoice::~AvatarVoice();
    self->nearby.~Array();
    self->guises.~AvatarGuises();
    self->weapons.~AvatarWeapons();
    self->cameraOverrides.~Array();
    self->swimMode.~AvatarModeSwim();
    self->roamMode.~AvatarModeRoam();
    self->ziplineMode.~AvatarModeZipline();
    self->ropeMode.~AvatarModeRope();
    self->boardMode.~AvatarModeBoard();
    self->tuning.~AvatarTuning();
    DestroyFloater(*self);
    EventHandler__dtor((EventHandler*)((char*)self + 0x194), 0);
    OFF(char*, self, 0x190) = ActorInterface__vtable;
    CProtagonist__dtor(self, flags);
}
}

#define REGISTER_FUNCTION(name) AvatarRegisterScriptFunction(self, (void*)ScriptThunk_##name, #name, self, 0)

extern "C" {
// Sets the avatar up after its constructor: model, functions for its scripts, what the level needs, modes, bones, effects.
// The result is that of the base class.
int CAvatar__Init(CAvatar* self, const char* character, char* directory, ModelRef* model, int onLayer04000000, AvatarInput* input,
    int playerIndex, WeaponRegistry* weapons, CCameraMgr* camera)
{
    int result = CProtagonist__Init(self, model);
    strcpy(self->ts->actorInfo.name, "Avatar");
    self->category |= kLayerAvatars.Plus(kLayer01000000).Plus(kLayer02000000);
    int none = 0;                       // the literal in its place gives other code
    if (onLayer04000000) self->category |= kLayer04000000;
    self->includeMask = kLayerAll;
    self->input = input;
    self->playerIndex = playerIndex;
    self->nextCamera = none;
    self->camera = camera;
    self->cameraOverridden = none;
    char name[0x100];
    if (Level() > LEVEL_D_PHNX && Level() <= LEVEL_D_SNOWTRICK) strcpy(name, "snowdave");
    else strcpy(name, "dave");
    char alternative[0x100];
    if (strcasecmp(name, "dave") == 0) {
        strcpy(alternative, "dave");
        strcat(alternative, "2");
    } else {
        alternative[0] = 0;
    }
    OFF(CAvatar*, self->ts, 0x100) = self;          // ts_Actor::self
    REGISTER_FUNCTION(ShowBoneWeapon);
    REGISTER_FUNCTION(SetAnimationRate);
    REGISTER_FUNCTION(ShowSnowboard);
    REGISTER_FUNCTION(OffsetActor);
    REGISTER_FUNCTION(SetCamTarget);
    REGISTER_FUNCTION(AvatarTriggerEvent);
    REGISTER_FUNCTION(ClearTripTriggerFlag);
    REGISTER_FUNCTION(TempAvatarPlaySfx);
    REGISTER_FUNCTION(AvatarSay);
    REGISTER_FUNCTION(AvatarShowParticleEffect);
    REGISTER_FUNCTION(AvatarStopLoopSfx);
    REGISTER_FUNCTION(PlayIdleVoiceOver);
    REGISTER_FUNCTION(PlaySplatVoiceOver);
    REGISTER_FUNCTION(AvatarAdjustHealth);
    REGISTER_FUNCTION(AvatarCheckCamNoY);
    REGISTER_FUNCTION(AvatarOnSurface);
    REGISTER_FUNCTION(DebugSignal);
    AvatarWeapons__Init(&self->weapons, weapons);
    AvatarGuises__Init(&self->guises);
    ZeroVec(self->camTarget);
    self->unk_1E4 = 0.0f;
    self->snowTrack = 0;
    self->lookOn = 0;
    self->snowSprayEmitter = 0;
    self->turboTrailEmitter = 0;
    switch (Level()) {
    case LEVEL_D_SNOW: case LEVEL_D_SANDAIR: case LEVEL_D_SNOWTRICK:
        self->snowSprayEmitter = CreateEmitter_AvatarCore("SB_Snowboard_Spray", &self->pos, &self->vel, 0, 0, 0, 0, 0, -1);
        self->turboTrailEmitter = CreateEmitter_AvatarCore("TurboTrail", &self->pos, &self->vel, 0, 0, 0, 0, 0, -1);
        if (gTireTracks) {
            int set = TireTrackMgr__FindSet(gTireTracks, "miscobj\\snowtrak.dbl");
            if (set >= 0) {
                self->snowTrack = TireTrackMgr__CreateTrack(gTireTracks, set);
                if (self->snowTrack) self->snowTrack->SetWidth(0.25f);
            }
        }
        break;
    case LEVEL_ST2RR3: case LEVEL_ST1RR2: case LEVEL_D_KRASHKOURSE:
        CProtagonist__CreateVolumes(self, 2);
        CProtagonist__AddBoneVolumeByName(self, "kayak");
        CProtagonist__AddBoneVolumeByName(self, "pelvis");
        CProtagonist__EndVolumes(self);
        self->SetUseVolumes(1);
        ScaleVolume(self, "kayak", Vec3f(0.75f, 0.5f, 1.0f));
        MoveVolume(self, "kayak", Vec3f(0.0f, 0.125f, 0.0f));
        ScaleVolume(self, "pelvis", Vec3f(2.0f, 2.0f, 5.0f));
        MoveVolume(self, "pelvis", Vec3f(0.0f, 0.0f, 0.3f));
        break;
    case LEVEL_ST2RAA:
        self->leaveCatapultHint = 0;
        self->canLeaveCatapult = 1;
        break;
    }
    self->noCollideValue.Init(self, &CAvatar::ComputeNoCollide);
    self->noCollide = &self->noCollideValue;
    CAvatar__SetNoCollideActor(self, 0);
    self->mode = AVATAR_MODE_NONE;
    AvatarTuning__Register(&self->tuning, name, directory, self);
    CActor__LoadMotion(self, name, name, 0xFFFF, alternative, 0xFFFF);
    for (int i = 0; i < 12; i++) self->modes[i]->Init();
    AvatarTuning__Load(&self->tuning);
    CAvatar__TuningChanged(self);
    ZeroVec(self->pos);
    self->rot.SetIdentity();
    ZeroVec(self->vel);
    ZeroVec(self->angVel);
    self->feetOffset.Set(0.0f, 0.0f, 0.0f);
    self->avatarFlags = 0;
    self->tripFlags = 0;
    self->scriptSound = 0;
    self->yaw = 0.0f;
    AvatarSetScriptVarFloat(self, "currentTime", gTime.time, 0);
    self->forceAnimation = 1;
    SetFrame_AvatarCore(self->box, &self->rot, &self->worldCenter);
    CAvatar__ResetBounds(self);
    self->OnMoved();
    self->invulnerableTime = 0.0f;
    self->maxHealth = 1.0f;
    CAvatar__SetHealth(self, 1.0f);
    CActor__SetLightSource(self, 1);
    self->light.floor = 0.3f;
    self->light.baseAmbient = SceneLights__GetAmbientColor();
    EventHandler& handler = *self;
    CEventDispatcher__Register(&gEvents, &handler, EVENT_TO_AVATARS);
    self->rings = 10;
    self->minRadius = 0.25f;
    self->maxRadius = 2.0f;
    self->topSpeed = 4.0f;
    self->weight = -0.75f;
    AvatarInterface& floater = *self;
    AddWaterFloater(gSplashes, &floater);
    if (CActor__FindBoneId(self, "thwark", &self->thwarkBone)) CActor__ShowBone(self, self->thwarkBone, 1);
    if (CActor__FindBoneId(self, "snowboard", &self->snowboardBone)) CActor__ShowBone(self, self->snowboardBone, 0);
    if (CActor__FindBoneId(self, "barrel", &self->barrelBone)) CActor__ShowBone(self, self->barrelBone, 0);
    if (CActor__FindBoneId(self, "kayak", &self->kayakBone)) CActor__ShowBone(self, self->kayakBone, 0);
    if (CActor__FindBoneId(self, "dreamshaker", &self->dreamshakerBone)) CActor__ShowBone(self, self->dreamshakerBone, 0);
    if (CActor__FindBoneId(self, "thwark", &self->thwarkBone)) CActor__ShowBone(self, self->thwarkBone, 0);
    if (CActor__FindBoneId(self, "bolas", &self->bolasBone)) CActor__ShowBone(self, self->bolasBone, 0);
    if (CActor__FindBoneId(self, "claws", &self->clawsBone)) CActor__ShowBone(self, self->clawsBone, 0);
    CActor__FindBoneId(self, "bigf!2", &self->featherBone);
    self->unk_6334 = 1.0f;
    self->unk_6338 = 1.0f;
    if (CActor__FindBoneId(self, "spine1", &self->spineBone)) {
        self->feetOffset = CActor__GetBoneStartModelPos(self, self->spineBone);
        // A default if the bone is not where it should be.
        const Vec3f& offset = self->feetOffset;
        if (__builtin_fabsf(offset.x) >= 0.1f || __builtin_fabsf(offset.z) >= 0.1f || offset.y > 0.8f || offset.y < 0.2f)
            self->feetOffset.Set(0.0f, 0.39561f, -0.0186f);
    } else {
        self->spineBone = 0xFF;
        ZeroVec(self->feetOffset);
    }
    self->charge = 0.0f;
    self->tetherTarget = 0;
    self->tether = 0;
    self->grapnelPost = 0;
    CActor__FindBoneId(self, "head", &self->headBone);
    CActor__FindBoneId(self, "handright", &self->rightHandBone);
    CActor__FindBoneId(self, "footLeft", &self->leftFootBone);
    CActor__FindBoneId(self, "footRight", &self->rightFootBone);
    if (self->ts->textureAnim) self->ts->textureAnim->frameTime = -1;

    char path[0x78];
    LoadContext* files = &gDataPath;
    GetPath(files, path);
    LoadContext__SetBasePath(files, "miscobj\\");
    self->leftFootprint = GroundDecalMgr__LoadDecalModel(gGroundDecals, files, "lfoot");
    self->rightFootprint = GroundDecalMgr__LoadDecalModel(gGroundDecals, files, "rfoot");
    self->footprints = GroundDecalMgr__CreateSet(gGroundDecals, 0, 0);
    self->footprints->maxDecals = 10;
    self->footprints->flags = 1;
    self->footprints->SetTimes(5.0f, 1.0f);
    LoadContext__SetBasePath(files, path);
    void* bone = CActor__GetBoneById(self, self->leftFootBone);
    if (bone) {
        self->hotFootEffects[0] = Attacher__AttachEmitterToBone("hotfoot", self, (Bone*)bone, 0.0f, 0.0f);
        if (self->hotFootEffects[0]) Attacher__SetEnabled(self->hotFootEffects[0], 0);
    }
    bone = CActor__GetBoneById(self, self->rightFootBone);
    if (bone) {
        self->hotFootEffects[1] = Attacher__AttachEmitterToBone("hotfoot", self, (Bone*)bone, 0.0f, 0.0f);
        if (self->hotFootEffects[1]) Attacher__SetEnabled(self->hotFootEffects[1], 0);
    }
    self->ignoreActor = 0;
    self->ts->lightMask = 15;
    self->ts->lightScale = 1.0f;
    self->ts->flags2 |= kInstanceOverOverlay;
    AvatarInventory__RestoreHandItem(self->inventory);
    self->hasFeatherColor = IsUnlocked("UnlockableFeatherColor");
    self->hasStrongerMagnet = IsUnlocked("UnlockableStrongerMagnet");
    self->hasParticle = IsUnlocked("UnlockableParticle");

    // The juju powers and their gauges are off in most mini games and in the river levels.
    int powers = 1;
    int level = Level();
    if ((gLevels[level].flags & LEVEL_DINKY_GAME) || level == LEVEL_INTRO || level == LEVEL_D_TMPL || level == LEVEL_ST1RR1 ||
        level == LEVEL_ST1RR2)
        powers = 0;
    if (Level() == LEVEL_D_PULT || Level() == LEVEL_D_GLIDE || Level() == LEVEL_D_MUMMY || Level() == LEVEL_D_FRENZY ||
        Level() == LEVEL_D_HEAD || Level() == LEVEL_D_DART || Level() == LEVEL_D_TENNIS || Level() == LEVEL_D_ARENA)
        powers = 1;
    JujuGauge__Create(self->playerIndex, powers);
    if (gGame->guise) GuiseIcon__Create(powers, self);
    self->inventory->powersAllowed = powers;
    CAvatar__CreatePowerEffect(self, 1, powers);
    self->saveKey |= SAVE_GAME_STATE;
    return result;
}

// Creates the effect at the right hand that shows that a power can be used, hidden at first. `first`: there is no old one.
void CAvatar__CreatePowerEffect(CAvatar* self, int first, int show)
{
    if (first) self->powerEffect = 0;
    if (show) {
        CAvatar__DestroyPowerEffect(self);
        if (self->hasParticle)
            self->powerEffect = Attacher__AttachEmitterToBone("UnlockedJujuOn", self, (Bone*)CActor__GetBoneByName(self, "handright"), 0.0f, 0.0f);
        else
            self->powerEffect = Attacher__AttachEmitterToBone("JujuOn", self, (Bone*)CActor__GetBoneByName(self, "handright"), 0.0f, 0.0f);
        Attacher__SetEnabled(self->powerEffect, 0);
    }
    self->powerSoundVolume = 0.0f;
    self->powerSound = 0;
}

// Ends that effect. Declared with a result that it does not set.
int CAvatar__DestroyPowerEffect(CAvatar* self)
{
    if (self->powerEffect) Attacher__FreeById(self->powerEffect);
    self->powerEffect = 0;
}

// World position of the spine bone, or that of the avatar if the model has none.
Vec3f CAvatar__GetSpinePosition(CAvatar* self)
{
    int bone = self->spineBone;
    if (bone == 0xFF) return self->pos;
    return CActor__GetBoneStartPos(self, bone);
}
}

static inline bool Is(const CPickup* pickup, int kind) { return pickup->kind == kind; }
static inline int Has(const CPickup* pickup, int flags) { return pickup->info->flags & flags; }
static inline bool IsNear(float a, float b) { return __builtin_fabsf(a - b) < 1e-7f; }
static inline void Hold(CAvatar* self, CPickup* pickup)
{
    self->carried = pickup;
    if (pickup) self->carriedPos = pickup->CActor::pos;
}
static inline bool HasGuise_AvatarCore(const AvatarInventory* inventory) { return inventory->guise != 0; }
static inline bool HasFreeHand(const AvatarInventory* inventory) { return inventory->handItem == AVATAR_ITEM_NONE || inventory->handItem == AVATAR_ITEM_THWARK; }
static inline void Start(AvatarModeInteract* interact, int step) { AvatarInteractState__Start(&interact->state, step); }
static inline void SetPickupKind(AvatarModeInteract* interact, int kind)
{
    interact->kind = kind;
}
static inline void Follow(AvatarModeInteract* interact, CActor* leader)
{
    Start(interact, 13);
    interact->partner = leader;
}
static inline AvatarModeRoam* Roam(CAvatar* self) { return (AvatarModeRoam*)self->modes[AVATAR_MODE_ROAM]; }

extern "C" {
// Takes a pickup that the avatar touched: health, juju, feathers, alchemy ingredients, things for the hand. In the mini
// games the good and the bad pickups act on that game.
void CAvatar__TakePickup(CAvatar* self, PickupTouch* touch, CActor* sender)
{
    int done = 0;
    Vec3f pos;
    Vec3f vel;
    Vec3f ground;
    CQueryXZ query;
    CPickup* pickup;
    S32* taken;
    Pickup__GetHitResponseData(touch, &pickup, &pos, &vel, &taken);
    if (self->healthState >= AVATAR_HEALTH_DEAD) return;
    if (Is(pickup, PICKUP_SUN_SPRITE)) return;
    if (gLevels[Level()].flags & LEVEL_DINKY_GAME) {
        if (Is(pickup, PICKUP_DINKY_GOOD) || Is(pickup, PICKUP_DINKY_BAD) || Is(pickup, PICKUP_YELLOW_FEATHER) ||
            Is(pickup, PICKUP_FEATHER) || Is(pickup, PICKUP_DREAM_MANA) || Is(pickup, PICKUP_BLUE_FEATHER) ||
            pickup->kind == PICKUP_PURPLE_FEATHER || Is(pickup, PICKUP_MINI_SPAWN_FEATHER) || Is(pickup, PICKUP_MINI_DREAM_MANA) ||
            Is(pickup, PICKUP_SPAWN_FEATHER))
            SendEvent_AvatarCore(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0x6, (void*)pickup->kind, self, 0);
    }
    if (Is(pickup, PICKUP_DINKY_GOOD)) {
        *taken = 1;
        if (Level() == LEVEL_D_FRENZY) self->magnetTime = 3.0f;
        if (Level() == LEVEL_D_KUALIFIER) CAvatar__AdjustHealth(self, 0.4f);
        if (Level() == LEVEL_D_KRASHKOURSE) AvatarInventory__AddJuju(self->inventory, 1, 300.0f);
        if (Level() > LEVEL_D_PHNX && Level() <= LEVEL_D_SNOWTRICK) {
            self->boardMode.board.adrenaline += 0.5f;
            if (self->boardMode.board.adrenaline > 1.0f) self->boardMode.board.adrenaline = 1.0f;
        }
        if (Level() == LEVEL_D_PULT) AvatarInventory__AddJuju(self->inventory, 1, 2000.0f);
        if (Level() == LEVEL_D_GLIDE) AvatarInventory__AddJuju(self->inventory, 1, 300.0f);
        if (Level() == LEVEL_D_HEAD) {
            // The head shrinks by one step.
            done = 1;
            if (IsNear(self->headScaleRest, 2.0f)) {
                self->headScaleRest = 1.5f;
                CEventDispatcher__SendToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0x133, 0, self);
            } else if (IsNear(self->headScaleRest, 1.5f)) {
                self->headScaleRest = 1.0f;
                CEventDispatcher__SendToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0x133, 0, self);
            }
        }
    }
    if (Is(pickup, PICKUP_DINKY_BAD)) {
        *taken = 1;
        if (Level() == LEVEL_D_HEAD && self->mode == AVATAR_MODE_ROAM) AvatarModeRoam__HitByMagicSphere((AvatarModeRoam*)self->modes[AVATAR_MODE_ROAM]);
        if (Level() > LEVEL_D_PHNX && Level() <= LEVEL_D_SNOWTRICK) {
            self->boardMode.board.adrenaline -= 0.5f;
            if (self->boardMode.board.adrenaline < 0.0f) self->boardMode.board.adrenaline = 0.0f;
        }
        if (Level() == LEVEL_D_PULT) AvatarInventory__TakeJuju(self->inventory, self->inventory->slots[AVATAR_ITEM_JUJU].amount);
        if (Level() == LEVEL_D_FRENZY) self->magnetTime = 0.0f;
        if (Level() == LEVEL_D_KUALIFIER) CAvatar__AdjustHealth(self, -0.4f);
        if (Level() == LEVEL_D_KRASHKOURSE) AvatarInventory__TakeJuju(self->inventory, 300.0f);
        if (Level() == LEVEL_D_GLIDE) AvatarInventory__TakeJuju(self->inventory, 300.0f);
    }
    if (pickup->kind == PICKUP_YELLOW_FEATHER) {
        CAvatar__SetHealth(self, self->maxHealth * 0.1f);
        ParticleEffect__Spawn("HealthShrineOn", &self->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        *taken = 1;
    }
    if (Is(pickup, PICKUP_HEAD_SHRINKER)) {
        done = 1;
        if (IsNear(self->headScaleRest, 2.0f)) self->headScaleRest = 1.5f;
        else if (IsNear(self->headScaleRest, 1.5f)) self->headScaleRest = 1.0f;
        *taken = 1;
    }
    if (pickup->info->flags & kPickupTakenByTouch) {
        if (pickup->info->flags & kPickupNeedsGround) {
            S32 onGround;
            self->isOnGround->Get(&onGround);
            if (!onGround) return;
        }
        *taken = 1;
        if (Is(pickup, PICKUP_FEATHER) || Is(pickup, PICKUP_DREAM_MANA)) {
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_FEATHERS, 0, 3.0f);
            done = 1;
            AvatarInventory__AddJuju(self->inventory, 1, 150.0f);
            CAvatar__AdjustHealth(self, 0.05f);
        }
        if (Is(pickup, PICKUP_MINI_SPAWN_FEATHER) || Is(pickup, PICKUP_MINI_DREAM_MANA)) {
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_FEATHERS, 0, 1.0f);
            done = 1;
            AvatarInventory__AddJuju(self->inventory, 1, 25.0f);
            CAvatar__AdjustHealth(self, 0.005f);
        }
        if (Is(pickup, PICKUP_PURPLE_FEATHER) || Is(pickup, PICKUP_SPAWN_FEATHER)) {
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_FEATHERS, 0, 1.0f);
            done = 1;
            AvatarInventory__AddJuju(self->inventory, 1, 100.0f);
            CAvatar__AdjustHealth(self, 0.1f);
        }
        if (Is(pickup, PICKUP_BLUE_FEATHER)) {
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_FEATHERS, 0, 10.0f);
            done = 1;
            AvatarInventory__AddJuju(self->inventory, 1, 200.0f);
            CAvatar__AdjustHealth(self, 0.025f);
        }
        if (pickup->info->flags & kPickupWheelA) {
            done = 1;
            AvatarInventory__AddItemB(self->inventory, pickup->id);
        } else if (pickup->info->flags & kPickupWheelB) {
            done = 1;
            AvatarInventory__AddItemA(self->inventory, pickup->id);
        }
        switch (pickup->kind) {
        case PICKUP_ALCHEMY_LIVE_ANIMAL:
            for (int i = 0; i < 10; i++)
                if (strcasecmp(gAlchemyIngredients[i].model, pickup->modelName) == 0)
                    AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_ALCHEMY_ANIMAL, 0, gAlchemyIngredients[i].amount);
            return;
        case PICKUP_ALCHEMY_ANIMAL:
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_ALCHEMY_ANIMAL, 0, 10.0f);
            return;
        case PICKUP_ALCHEMY_MINERAL:
            for (int i = 10; i < 20; i++)
                if (strcasecmp(gAlchemyIngredients[i].model, pickup->modelName) == 0) {
                    AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_ALCHEMY_MINERAL, 0, gAlchemyIngredients[i].amount);
                    return;
                }
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_ALCHEMY_MINERAL, 0, 10.0f);
            return;
        case PICKUP_ALCHEMY_VEGETABLE:
            for (int i = 20; i < 30; i++)
                if (strcasecmp(gAlchemyIngredients[i].model, pickup->modelName) == 0) {
                    AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_ALCHEMY_VEGETABLE, 0, gAlchemyIngredients[i].amount);
                    return;
                }
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_ALCHEMY_VEGETABLE, 0, 10.0f);
            return;
        case PICKUP_ALCHEMY_SCROLL:
            done = 1;
            if (pickup->id <= 31) AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_SCROLLS_A, 1 << pickup->id, 1.0f);
            else AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_SCROLLS_B, 1 << (pickup->id - 32), 1.0f);
            return;
        case PICKUP_RIFT_PIECE:
            PersistentData__AddValue(&gGame->persistentData, "riftPieces", "", Level(), 1);
            SendEvent_AvatarCore(&gEvents, EVENT_TO_LEVEL | 0x11C, 0, 0, 0);
            AvatarInventory__AddItem(self->inventory, AVATAR_ITEM_RIFT_PIECE, 0, 1.0f);
            break;
        case PICKUP_TIKI:
        case PICKUP_BOLA_HEAD:
            // Not while it holds a sheep or is transformed.
            if ((self->mode == AVATAR_MODE_ROAM && AvatarModeRoam__GetStateId((AvatarModeRoam*)self->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_SHEEP) || HasGuise_AvatarCore(self->inventory)) {
                *taken = 0;
                return;
            }
            if (!Has(pickup, kPickupWheelA) && !Has(pickup, kPickupWheelB)) {
                if (!AvatarInventory__AddItem(self->inventory, pickup->info->inventoryId, pickup->id, 1.0f)) {
                    *taken = 0;
                    return;
                }
            }
            AvatarInventory__EmptyHand(self->inventory, 1);
            Hold(self, pickup);
            switch (pickup->kind) {
            case PICKUP_TIKI:
                PersistentData__AddValue(&gGame->persistentData, "tiki", "", Level(), 1);
                if (PersistentData__TallyDataByNameImpl(&gGame->persistentData, "tiki") == 1)
                    CActor__SetAnimScriptVarInt(self, "bPostPickupVO", 1, 0);
                break;
            case PICKUP_BOLA_HEAD:
                PersistentData__AddValue(&gGame->persistentData, "bolahead", "", Level(), 1);
                break;
            }
            Start(&self->interactMode, 1);
            SetPickupKind(&self->interactMode, pickup->kind);
            AvatarInventory__TakeCarried(self->inventory);
            self->nearestPickup = 0;
            if (self->mode == AVATAR_MODE_ROAM) {
                S32 onGround;
                self->isOnGround->Get(&onGround);
                if (onGround) {
                    ground = self->pos;
                    query.excludeMask = kLayer0A000000;
                    query.Above(ground, 0.5f);
                    if (CastQuery(&query)) ground.y = query.end.y;
                    SetY(self->pos, ground.y);
                }
            }
            return;
        default:
            if (!done) AvatarInventory__AddItem(self->inventory, pickup->info->inventoryId, pickup->id, pickup->info->amount);
            return;
        }
    } else if (pickup->info->flags & kPickupHeld) {
        int allowed = 1;
        if (self->mode == AVATAR_MODE_MOUNT) allowed = 0;
        if (self->mode == AVATAR_MODE_ROAM && AvatarModeRoam__GetStateId((AvatarModeRoam*)self->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_SHEEP) allowed = 0;
        if (!HasFreeHand(self->inventory)) allowed = 0;
        if (pickup->percentSubmerged > 0.5f && (pickup->info->flags & kPickupNotUnderWater)) allowed = 0;
        if (allowed) {
            AvatarInventory__EmptyHand(self->inventory, 1);
            Hold(self, pickup);
            CPickup__SetDeathTimer(pickup, 0.0f);
            if (pickup->unk_63C) CAvatar__ExpireOtherPickups(self, pickup);
            AvatarInventory__TakeCarried(self->inventory);
            *taken = 1;
            if (pickup->info->flags & kPickupRemove) self->carried = 0;
        }
    }
}
}

static inline void SetRay(Vec3f& start, Vec3f& dir, const Vec3f& p)
{
    start.y = p.y;
    dir.Set(0.0f, -1.0f, 0.0f);
    start.x = p.x;
    start.z = p.z;
}

// Direction from the avatar to an actor, a fixed one if they are at the same place.
#define DIRECTION_TO(actor)                         \
    Vec3f dir = (actor)->Pos() - *box.pos;          \
    if (!Normalize(dir)) dir = kUpVector

void CAvatar::HandleEvent(int id, void* data, CActor* sender)
{
    switch ((unsigned)(U16)id) {
    case 0x74:
        CAvatar__TakePickup(this, (PickupTouch*)data, sender);
        break;
    case EVENT_FIND_NEAREST_AVATAR: {
        FindNearestEvent* find = (FindNearestEvent*)data;
        float distance = DistSq(pos, find->pos);
        if (!find->found || distance < find->range) {
            find->found = this;
            find->range = distance;
        }
        break;
    }
    case 0x10:
        CAvatar__TuningChanged(this);
        OnMoved();
        break;
    case 0x1:
        linkCameraRequests++;
        cameraRequest = 1;
        break;
    case 0x2:
        linkCameraRequests--;
        cameraRequest = 1;
        break;
    case EVENT_BLAST: {
        BlastEvent* blast = (BlastEvent*)data;
        float distance;
        {
            Vec3f d = pos - blast->pos;
            Vec3f unused;               // has its place on the stack
            distance = (d * d).Ref().Sum();
        }
        if (distance < blast->innerRadius * blast->innerRadius) {
            float power = blast->power;
            float up = 7.0f;
            // Never true, probably meant for the two radii of the event.
            if (distance > blast->innerRadius * blast->innerRadius) {
                up = 3.0f;
                power *= 0.5f;
            }
            if (blast->owner == 0x67 && Y(blast->pos) + 0.5f < Y(pos)) break;
            if (!blast->knockUp) up = 0.0f;
            Vec3f dir = blast->pos - *box.pos;
            if (!Normalize(dir)) dir = kUpVector;
            CurrentMode()->Hit(blast->pos, dir, 0x44, -1, 0, up, power);
        }
        break;
    }
    case 0xAD: {                        // the sender takes the sheep that the avatar carries on its nose
        DIRECTION_TO(sender);
        if (mode == AVATAR_MODE_ROAM && AvatarModeRoam__GetStateId((AvatarModeRoam*)modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_SHEEP) {
            state->HandleEvent(EVENT_TO_AVATARS | 0x2B, held, this);
            CFloater__SetStationary((CFloater*)held, 0);
            U8 bone;
            CActor__FindBoneId(sender, "nose", &bone);
            CSimple__SetCarrier((CSimple*)held, sender, bone, 0.5f);
            SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0x2A, 0, sender, Handler(held));
            SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0xF0, 0, held, Handler(sender));
        } else if (mode == AVATAR_MODE_ROAM) {
            AvatarModeRoam__StartOnNose((AvatarModeRoam*)modes[AVATAR_MODE_ROAM], sender);
            SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0xF0, 0, this, Handler(sender));
        }
        break;
    }
    case 0xC1: {
        DIRECTION_TO(sender);
        CurrentMode()->Hit(sender->pos, dir, -1, -1, 0, 0.0f, 0.1f);
        break;
    }
    case 0xCF: {                        // the direction is not used
        DIRECTION_TO(sender);
        CAvatar__AdjustHealth(this, -0.2f);
        break;
    }
    case 0x17:
        mountShape->Set(&data);
        break;
    case EVENT_FALL_DEATH: {
        bool removed = false;
        if (dying && holdCount <= 0) removed = true;
        if (!removed) {
            CAvatar__Say(this, "fall_to_death", 1.0f);
            CActor__SetAnimScriptVarInt(this, "falling_to_death", 1, 0);
        }
        if (held) state->HandleEvent(id, held, sender);
        else state->HandleEvent(id, 0, sender);
        if (data) CActor__MarkForDeath(this, *(F32*)data);
        else CActor__MarkForDeath(this, 0.5f);
        CAvatar__UseGlideCamera(this, 0);
        break;
    }
    case 0x22:
        tripFlags |= 1;
        break;
    case EVENT_ACTOR_REMOVED:
        if (sender == carried) {
            carried = 0;
            AvatarInventory__ClearHand(inventory, 0);
        }
        if (sender == held) {
            state->HandleEvent(EVENT_TO_AVATARS | 0x2B, sender, this);
            held = 0;
        }
        if (IsType(sender, kClass_Exploder) && ((CSimple*)sender)->actorType == ACTOR_EXPLODINGBARREL)
            AvatarRoamBoomDust__ForgetBarrel(&Roam(this)->carry, sender);
        if (sender == ignoreActor) ignoreActor = 0;
        if (sender == CAvatar__GetNoCollideActor(this)) CAvatar__SetNoCollideActor(this, 0);
        state->HandleEvent(id, data, sender);
        break;
    case 0xF3:
        canLeaveCatapult = data != 0;
        break;
    case 0x56:
        CAvatar__SetSafePlaceHere(this);
        break;
    case EVENT_SET_START:
        if (data) {
            Instance* start = *(Instance**)data;
            Vec3f from;
            F32 heading;
            CAvatar__GetStart(this, &from, &heading);
            CmdCon__PrintNotify(gConsole, "StartCoord: %f, %f, %f Heading %f", from.x, Y(from), Z(from), heading);
            if (start) {
                Vec3f goal;
                goal = start->mtx.Pos();
                float degrees = 0.0f;
                degrees = Atan2N(start->mtx.m[2][0], start->mtx.m[2][2]) * kRadToDeg;
                CmdCon__PrintNotify(gConsole, "Destination: %f, %f, %f Heading %f", goal.x, goal.y, goal.z, degrees);
                safeUsed[0] = 1;
                safePos[0] = goal;
                safeYaw[0] = degrees * kDegToRad;
                switch (Level()) {
                case LEVEL_ST2RAA: case LEVEL_ST2RWA: case LEVEL_ST2RAB: case LEVEL_ST2RWB: case LEVEL_ST2RWC: case LEVEL_ST2RR3:
                case LEVEL_HOLOJON:
                    SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0x5D, &goal, this, 0);
                    break;
                }
            }
        }
        break;
    case EVENT_AVATAR_TRIGGER_CHECKPOINT:
        CmdCon__PrintNotify(gConsole, "EVENT_AVATAR_TRIGGER_CHECKPOINT");
        if (safeUsed[0] == 1) {
            CWorld__RespawnPlayer(CWorld__GetInstance(), playerIndex);
            switch (Level()) {
            case LEVEL_ST2RAA: case LEVEL_ST2RWA: case LEVEL_ST2RAB: case LEVEL_ST2RWB: case LEVEL_ST2RWC: case LEVEL_ST2RR3:
            case LEVEL_HOLOJON:
                SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0xEF, 0, 0, 0);
                break;
            }
            FollowCamera__Reset((FollowCamera*)CameraStack__Find(&camera->stack, kFollowCam));
        }
        break;
    case 0x57:
        Start(&interactMode, 10);
        CAvatar__StartAnimation(this, 0x102, 1, 1, 0, 1);
        break;
    case 0x8D: {                        // stands where the actor `data` is and follows it
        CActor* leader = (CActor*)data;
        float y = Y(pos);
        pos = leader->pos;
        SetY(pos, y);
        Follow(&interactMode, leader);
        break;
    }
    case 0x75:                          // walks to the point `data`
        interactMode.goal = *(Vec3f*)data;
        interactMode.goalSpeed = 6.0f;
        Start(&interactMode, 12);
        CAvatar__StartAnimation(this, 0x2800, 1, 1, 0, 1);
        break;
    case EVENT_GAIN_HEALTH: {
        CAvatar__SetHealth(this, maxHealth);
        AvatarInventory__AddJuju(inventory, 0, -10.0f);
        char* effect = (char*)CreateEmitter_AvatarCore("GainHealth", &pos, &vel, 0, 0, 0, 0, 0, -1);
        if (effect) Emitter__SetLife((U32)effect, 2.0f);
        break;
    }
    case 0x70:
        headScaleRest = 1.0f;
        BoneChainSet__ActivateAll(chains);
        break;
    case 0xA7: case 0xA8: case 0xA9: case 0xAA: case 0xAB:
        if (mode == AVATAR_MODE_ROAM) {
            AvatarState* trampoline = &Roam(this)->trampoline;
            trampoline->HandleEvent(id, data, sender);
        }
        break;
    case 0xCA:
        tetherTarget = (CActor*)data;
        break;
    case 0xCC:
        CAvatar__StartAnimation(this, 0x4304, 1, 1, 0, 1);
        break;
    case 0x68:
        if (CWorld__GetInstance()->setup->level > LEVEL_D_PHNX && CWorld__GetInstance()->setup->level <= LEVEL_D_SNOWTRICK)
            state->HandleEvent(id, data, sender);
        break;
    case 0xD5:                          // stops beside the sender, within 1.5 units, once it stands on the same ground
        if (mode == AVATAR_MODE_ROAM) {
            AvatarModeRoam* roam = Roam(this);
            if (AvatarModeRoam__GetStateId(roam) == AVATAR_ROAM_STANDARD) {
                Vec3f d = Pos() - sender->Pos();
                if (LenSqXZ(d) < 2.25f) {
                    int stop = 1;
                    if (!roam->onGround) {
                        stop = 0;
                        CQueryXZ query;
                        Vec3f& start = query.ray.start;
                        Vec3f& down = query.ray.dir;
                        query.includeMask = kLayerWorld;
                        SetRay(start, down, pos);
                        if (CastQuery(&query)) {
                            if (__builtin_fabsf(query.end.y - Y(sender->pos)) < 0.2f) {
                                SetY(pos, query.end.y);
                                stop = 1;
                                roam->onGround = 1;
                            }
                        }
                    }
                    if (stop) {
                        ZeroVec(vel);
                        ZeroVec(angVel);
                        SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0xD6, 0, this, Handler(sender));
                        AvatarModeRoam__StartInteraction15((AvatarModeRoam*)modes[AVATAR_MODE_ROAM]);
                    }
                }
            }
        }
        break;
    case 0xDA:
        AvatarModeRoam__StartAtPartner((AvatarModeRoam*)modes[AVATAR_MODE_ROAM], sender);
        break;
    case 0xD9: {                        // hit by the sender, `data` is the change of the health
        DIRECTION_TO(sender);
        float amount = *(F32*)data;
        CAvatar__AdjustHealth(this, amount);
        CurrentMode()->Hit(sender->pos, dir, -1, -1, 0, 0.0f, amount);
        break;
    }
    case 0xF9:
        if (data) {
            CAvatar__StartAnimation(this, 0x2300, 0, 1, 0, 1);
            CAvatar__AdjustHealth(this, -0.05f);
        } else if ((S16)ts_GetCurrentScript(ts, 0) == 0x2300) {
            CAvatar__StartAnimation(this, 0x101, 0, 1, 0, 1);
        }
        break;
    case EVENT_FIND_TARGET:
        if (sender != (CActor*)(void*)ts) {
            FindTargetEvent* find = (FindTargetEvent*)data;
            if (FindTargetEvent__TestActor(find, this)) find->found = this;
        }
        break;
    case 0xFE:
        if (inventory->guise == AVATAR_ITEM_SQUIRREL) CAvatar__UseGlideCamera(this, 1);
        break;
    case 0x102:
        goReceiver = sender;
        break;
    case 0x103:
        goReceiver = 0;
        gWorld->hud->HideHelpIcon();
        break;
    case 0x2B: case 0x2C: case 0x77: case 0x82: case 0xB3: case 0xB4: case 0xB5: case 0xB7: case 0xBD: case 0xFD:
    case 0x110: case 0x111: case 0x130: case 0x131: case 0x15E: case 0x15F:
        state->HandleEvent(id, data, sender);
        break;
    case EVENT_AVATAR_SHUT_OFF:
        DebugPrintf("avatar shut off message\n");
        state->HandleEvent(id, data, sender);
        break;
    case 0x12A:
        powerLevel = (int)data;
        break;
    case 0x146:
        CAvatar__RaisePowerLevel(this);
        if (powerLevel == 5) maxHealth = 1.5f;
        break;
    case 0x147:
        CAvatar__SetPowerLevel(this, gLevels[Level()].avatarLevel);
        break;
    case 0x12B:                         // leaves the boar with a jump to the point that the sender names
        if (mode == AVATAR_MODE_MOUNT) {
            CSimple* mounted = CAvatar__GetMount((AvatarModeMount*)(AvatarMode*)modes[AVATAR_MODE_MOUNT]);
            if (mounted && mounted->actorType == ACTOR_BOAR) {
                state->HandleEvent(EVENT_TO_AVATARS | 0x2C, data, sender);
                int owned;
                char* name = ScriptGetVariableString(sender->ts, 3, "TargetNamedPoint", &owned);
                if (name && *name) {
                    Vec3f* point = &NamedPoint__FindByName(&gDataPath, name, 0)->pos;
                    if (point) {
                        CAvatar__JumpToAboveGoal(this, *point, 1.5f);
                        SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0x12C, 0, this, 0);
                    }
                }
                if (owned && name) Heap_DeleteArray(name);
            }
        }
        break;
    case 0x95:                          // in the cutscene of the shaman: explains the new power level
        if (strcasecmp(gGame->cutscenePlayer->name, "shamanlevel") == 0) {
            static const char* gPowerLevelVoiceOvers[9] = { "DY1_1120", "DY2_910", "DY2_970", "DY3_1050", "DY3_960", "DY3_1100", "PL2_310", "ANT_630" };
            int power = powerLevel;
            int hint = 0;
            switch (power) {
            case 1: hint = 54; break;
            case 2: hint = 55; break;
            case 3: hint = 56; break;
            case 4: hint = 57; break;
            case 5: hint = 58; break;
            case 6: hint = 59; break;
            case 7: hint = 60; break;
            case 8: hint = 61; break;
            }
            HintTable__Clear(&gGame->hints);
            HintTable__Show(&gGame->hints, hint, 6.0f, 1);
            if (power >= 1 && power <= 8) {
                VoiceOverDB__Play(&gVoiceOver, gPowerLevelVoiceOvers[power - 1], 1);
                Start(&interactMode, 22);
            }
        }
        break;
    case EVENT_REFRESH_UNLOCKABLES:
        hasFeatherColor = CPersistentData__GetInt(&gGame->persistentData, "UnlockableFeatherColor") != 0;
        hasStrongerMagnet = CPersistentData__GetInt(&gGame->persistentData, "UnlockableStrongerMagnet") != 0;
        hasParticle = CPersistentData__GetInt(&gGame->persistentData, "UnlockableParticle") != 0;
        CAvatar__CreatePowerEffect(this, 0, 1);
        break;
    case 0x152:
        if (mode == AVATAR_MODE_SWIM) SendEvent_AvatarCore(&gEvents, EVENT_TO_ACTORS | 0xC3, 0, this, Handler(sender));
        break;
    case 0x159:
        JujuGauge__SetEnabled(playerIndex, 0);
        break;
    case 0x15A:
        JujuGauge__SetEnabled(playerIndex, 1);
        break;
    }
}

extern "C" {
// Lets the player control the avatar or not; no effect while a script has disabled the input. When the control ends, the
// handlers of the buttons that are held are called.
void CAvatar__EnableControl(CAvatar* self, int enable)
{
    if (gWorld->inputDisabled) return;
    AvatarInput* input = self->input;
    if (!input) return;
    int wasEnabled = input->enabled;
    int enabled = 0;
    if (enable && input->pad) enabled = 1;
    input->enabled = enabled;
    input->cameraEnabled = enabled;
    if (wasEnabled && !enable) AvatarInput__ReleaseAll(self->input);
}

// Does the player control the avatar?
int CAvatar__IsControlEnabled(CAvatar* self)
{
    AvatarInput* input = self->input;
    int enabled = 0;
    if (input) enabled = input->enabled;
    return enabled;
}

// Sets what the buttons and the stick do, 0 for nothing.
void CAvatar__SetInputMap(CAvatar* self, AvatarInputMap* map)
{
    AvatarInput* input = self->input;
    if (input) input->map = map;
}

// Is the button of one of the 19 inputs held?
int CAvatar__IsInputHeld(CAvatar* self, int input)
{
    AvatarInput* avatarInput = self->input;
    if (avatarInput) return AvatarInput__IsHeld(avatarInput, input);
    return 0;
}

// Is action 7 of the controller map held?
int CAvatar__IsShiftHeld(CAvatar* self)
{
    AvatarInput* input = self->input;
    if (input) return AvatarInput__IsShiftHeld(input);
    return 0;
}

// Position of the stick.
void CAvatar__GetStick(CAvatar* self, F32* x, F32* y)
{
    AvatarInput* input = self->input;
    if (input) {
        AvatarInput__GetStick(input, x, y);
    } else {
        *x = 0.0f;
        *y = 0.0f;
    }
}

// The controller map of the player.
ControllerMap* CAvatar__GetControllerMap(CAvatar* self)
{
    AvatarInput* input = self->input;
    if (!input) return 0;
    return input->pad;
}

// The settings were read again.
void CAvatar__TuningChanged(CAvatar* self)
{
    AvatarTuning__Changed(&self->tuning);
    for (int i = 0; i < 12; i++) self->modes[i]->TuningChanged();
}

// Puts the avatar into a column of rising air; a negative strength for none.
void CAvatar__SetUpdraft(CAvatar* self, float strength, float bottom, float top, Vec3f* pos)
{
    AvatarUpdraft updraft;
    updraft.strength = strength;
    updraft.bottom = bottom;
    updraft.top = top;
    updraft.pos = *pos;
    self->updraft->Set(&updraft);
}

// Jumps to a point, with this vertical speed at the start.
void CAvatar__JumpToWithSpeed(CAvatar* self, const Vec3f& pos, float speed)
{
    AvatarGoal goal;
    goal.pos = pos;
    goal.kind = AVATAR_GOAL_SPEED;
    goal.height = speed;
    goal.steerable = 0;
    self->goal->Set(&goal);
}

// Jumps to a point, this high above the place it starts from.
void CAvatar__JumpToWithHeight(CAvatar* self, const Vec3f& pos, float height)
{
    AvatarGoal goal;
    goal.pos = pos;
    goal.kind = AVATAR_GOAL_HEIGHT;
    goal.height = height;
    goal.steerable = 0;
    self->goal->Set(&goal);
}

// Jumps to a point, this high above the point.
void CAvatar__JumpToAboveGoal(CAvatar* self, const Vec3f& pos, float height)
{
    AvatarGoal goal;
    goal.pos = pos;
    goal.kind = AVATAR_GOAL_ABOVE_GOAL;
    goal.height = height;
    goal.steerable = 0;
    self->goal->Set(&goal);
}

// Jumps to a point, this high above the start or the point, whichever is higher.
void CAvatar__JumpToAboveBoth(CAvatar* self, const Vec3f& pos, float height)
{
    AvatarGoal goal;
    goal.pos = pos;
    goal.kind = AVATAR_GOAL_ABOVE_BOTH;
    goal.height = height;
    goal.steerable = 0;
    self->goal->Set(&goal);
}

// The actor that the avatar does not collide with until their boxes are apart.
CActor* CAvatar__GetNoCollideActor(CAvatar* self)
{
    CActor* other;
    self->noCollide->Get(&other);
    return other;
}

// Sets that actor, 0 for none. The avatar will be told when it is removed.
void CAvatar__SetNoCollideActor(CAvatar* self, CActor* other)
{
    LazyValueBase* noCollide = self->noCollide;
    CActor* value = other;
    noCollide->Set(&value);
    if (value) value->deathEvents |= EVENT_TO_AVATARS;
}
}
