// CPickup, the things to collect: their setup from the table, bobbing, life and respawn, being taken, thrown and blown up.
#define OWNS_8009932C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/level.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

// More flags of the pickup table (PickupFlags).
enum {
    kPickupHeld = 0x8,                  // the avatar takes it into the hand
    kPickupMoves = 0x40,                // not stationary, and collides like any mover
    kPickupStaysMovable = 0x200,        // not made stationary when it lands
    kPickupRespawnOnReset = 0x400000,   // comes back at once when everything is reset
    kPickupHiddenAfterRespawn = 0x1000000, // comes back with alpha 0 and without a shadow
    kPickupWaitsForGo = 0x4000000,      // stationary until EVENT_GO sends it along its path
    kPickupBillboard = 0x10000000,
    kPickupHolographic = 0x20000000
};

enum {
    kPickupTypes = 54,                  // rows of the table, with "none"
    kPickupKinds = 24,
    kBobSamples = 200                   // of lbl_803A0A94
};

// Events without a name in EventId.
enum {
    kEventPickupTaken = 0xA0006,        // to the holder, also when it goes off
    kEventBlast = EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_TO_AVATARS | EVENT_BLAST,
    kEventPickupTouched = 0x30074,      // data: PickupTouch
    kEventPickupThrown = 0x2003D
};

// Data of kEventPickupTouched.
struct PickupTouch {
    GP(CPickup) pickup;
    Vec3f pos;
    Vec3f up;                           // 0x10
    S32 taken;                          // 0x1C, answer of the receiver
};

// A thing that can be unlocked, for the setting pickup_ID_String.
struct UnlockableId {
    GP(const char) name;
    GP(const char) title;
    S32 id;
};

// What Actor_v23 saves, followed by the record of CMover.
struct PickupRecord {
    Vec3f home;
    F32 bobTime;                        // 0x0C
    F32 lastSubmersion;                 // 0x10
    S32 id;                             // 0x14
    U8 unk_18;
    char unk_19[7];
    U32 holder;                         // 0x20, its saveKey, 0 for none
    unsigned taken : 1;                 // 0x24
    unsigned landed : 1;
    unsigned breakable : 1;
    unsigned fuseLit : 1;
    F32 fuseTime;                       // 0x28
    F32 takeDelay;                      // 0x2C
    F32 lifeLeft;                       // 0x30
    F32 blinkTime;                      // 0x34
    S32 unk_38;
    F32 respawnLeft;                    // 0x3C
};
SIZE_CHECK(PickupRecord, 0x40);

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_8040706C;                // CProtagonist::pushHint: 1
extern S32 lbl_803D6A94[];              // number of the frame that is drawn, compare InstanceInfo::drawnFrame
extern U32 lbl_80405708;                // event groups that are told about the removal of a thrower
extern Vec3f lbl_803D613C[];            // zero
extern char gAttrReader[];              // reader of the level settings
extern GP(const char) lbl_80405060[2];  // surface names: "pickup", "fish"
extern UnlockableId lbl_80375F20[30];
extern S32 lbl_80405068;                // lbl_803BF67C is filled
extern GP(const char) lbl_803BF67C[kPickupKinds];   // type name of each kind, 0 for none

int FindActorType(const char* name) asm("ActorTypeIdFromName");
U32 CreateEmitter(const char* name, const Vec3f* pos, const Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
void SendToHandler(CEventDispatcher* events, int id, void* data, CActor* sender, EventHandler* to) asm("CEventDispatcher__Send");
void SendToActor(CEventDispatcher* events, int id, void* data, CActor* sender, CActor* to) asm("CEventDispatcher__SendTo");
void SendToAll(CEventDispatcher* events, int id, void* data, CActor* sender) asm("CEventDispatcher__SendToAll");
void ShakeCamera(float, float, float, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");
Model** FindModel(LoadContext* files, const char* name, int, int) asm("LoadContext__LoadModel");
CSimple* Simple__CreateFromType(const char* type, const char* model, const char* modelPath, const char* script, const Vec3f& pos, float yaw,
                     int visibilitySet);

void CPickup__InitMembers(CPickup* self);
int Pickup__FindTypeByKind(int kind);
int Pickup__FindTypeByName(const char* name);
void CPickup__SetTypeByName(CPickup* self, const char* name);
void CPickup__SetStationary(CPickup* self, int stationary);
void CPickup__OnTaken(CPickup* self, CActor* taker);
int CPickup__OfferTo(CPickup* self, CActor* other, const Vec3f& pos, const Vec3f& up);
void CPickup__UpdateBob(CPickup* self);
void CPickup__BlowUp(CPickup* self, int quiet);
void CPickup__SetEmitter(CPickup* self, const char* name);
void fn_8009C0C0(CPickup* self);
void CPickup__SetDeathTimer(CPickup* self, float seconds);
int CPickup__FindUnlockableId(CPickup* self, const char* name);
void CPickup__UsePurpleFeatherModel(CPickup* self);
CPickup* Pickup__CreateByKind(int kind, const Vec3f& pos, int visibilitySet);
int CPickup__GetRecordSize(CPickup* self);
}

#define SPAWN_EFFECT(self, name) \
    ParticleEffect__Spawn(name, &(self)->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0)

static inline Flags Not(const Flags& f) { Flags r(~f.v); return r; }
static inline Flags With(const Flags& f, U32 layer) { Flags r(0); r.v = f.v | layer; return r; }
static inline int Level() { return gWorld->setup->level; }
// About to be deleted, and nothing holds it back.
static inline bool IsDying(const CActor* actor)
{
    bool dying = false;
    if (actor->dying && actor->holdCount <= 0) dying = true;
    return dying;
}
static inline bool IsCarried(const CSimple* actor)
{
    bool carried = true;
    if (!actor->carrier) carried = false;
    return carried;
}
static inline void SetActive(CSimple* self, int active)
{
    if (!self->envActiveLocked) {
        self->envActive = active;
        CSimple__UpdateCollisionMask(self);
    }
}
static inline void StopIgnoring(CPickup* self)
{
    self->ignoreInterface = 0;
    self->ignoreActor = 0;
    self->ignoredActor = 0;
}

CPickup::CPickup() : CMover(*kClass_Pickup)
{
    kind = PICKUP_NONE;
    typeIndex = -1;
    CPickup__InitMembers(this);
}

// A pickup of a kind. A visibility set below 0 is left out.
CPickup::CPickup(int kind, Vec3f position, int visibilitySet) : CMover(*kClass_Pickup)
{
    this->kind = kind;
    CActor::pos = position;
    int row = Pickup__FindTypeByKind(kind);
    typeIndex = row;
    if (row >= 0) CSimple__SetName((char*)this, lbl_80358C2C[row].name);
    if (visibilitySet >= 0) this->visibilitySet = visibilitySet;
    CPickup__InitMembers(this);
}

// A pickup of a type of the table.
CPickup::CPickup(const char* name, Vec3f position) : CMover(*kClass_Pickup)
{
    typeIndex = -1;
    CPickup__SetTypeByName(this, name);
    CActor::pos = position;
    CSimple__SetName((char*)this, name);
    CPickup__InitMembers(this);
}

extern "C" {
// The common part of the constructors. A pickup that already knows its kind is set up at once.
void CPickup__InitMembers(CPickup* self)
{
    self->taken = 0;
    self->info = 0;
    self->emitter = 0;
    if (self->kind) {
        self->Simple_v45();
        self->actorType = FindActorType(self->name);
    }
    self->holder = 0;
    self->thrower = 0;
    self->throwerDistance = 0.65f;
    self->unk_620 = 0;
    self->unk_624.Zero();
    self->unk_63C = 0;
    self->respawnLeft = 0.0f;
    self->takes = 0;
    self->category |= kLayer00000004;
    self->pushHint = lbl_8040706C;
    self->excludeMask = self->excludeMask.Plus(kLayer00200000);
}
}

CPickup::~CPickup()
{
    if (emitter) ParticleEmitter__Kill((void*)emitter);
    if (holder) SendToActor(&gEvents, EVENT_ACTOR_REMOVED, this, this, holder);
}

struct ScaleMatrix : Mtx33 {
    ScaleMatrix(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
// Moves the collision box in model units.
static inline void MoveBox(CPickup* self, const Vec3f& offset)
{
    self->obbCenterLocal += offset * ScaleMatrix(self->scale);
    self->obbCenter = self->obbCenterLocal * self->rot + self->CActor::pos;
}
static inline const Vec3f& HalfSize(const CSimple* self) { return self->obbHalfSize; }
static inline float SizeX(const CSimple* self) { return HalfSize(self).x * 2.0f; }
static inline float SizeY(const CSimple* self) { return HalfSize(self).y * 2.0f; }
static inline float SizeZ(const CSimple* self) { return HalfSize(self).z * 2.0f; }
// The vegetables and living animals of the river levels are attracted without a delay.
static inline float MagnetDelay(int kind)
{
    if ((kind == PICKUP_ALCHEMY_LIVE_ANIMAL || kind == PICKUP_ALCHEMY_VEGETABLE) &&
        (Level() == LEVEL_ST1RR1 || Level() == LEVEL_ST1RR2 || Level() == LEVEL_ST2RR3))
        return 0.0f;
    int row = Pickup__FindTypeByKind(kind);
    return lbl_80358C2C[row].unk_58;
}

// Setup from the table and, for a pickup of the level, from the settings in pickup_info. The first pickup also computes
// the curve that they bob with: sin(x) + sin(2x), scaled to 1.
int CPickup::Simple_v45()
{
    char* emitterName = 0;
    int stationary = 0;
    if (!CMover::Simple_v45()) return 0;
    chainLayers = kLayer00000020;
    breakable = 0;
    fuseLit = 0;
    fuseTime = 0.0f;
    blinkTime = 0.0f;
    category |= kLayer02000000.Plus(kLayer00000020).Plus(kLayer00000004).Plus(kLayer00000400);
    category &= Not(kLayer01000000);
    taken = 0;
    unk_5E4 = 0;
    deathEvents |= EVENT_TO_AVATARS;
    allowDisplace = 0;
    id = -1;
    if (kind == PICKUP_NONE) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "pickup_info");
        char* text = Attr__ReadString(gAttrReader, "pickup_type", "type");
        if (!text) text = name;
        CPickup__SetTypeByName(this, text);
        unsigned bit = Attr__ReadInt(gAttrReader, "pickup_ID", "ID");
        if (bit < 32) id = 1 << bit;
        text = Attr__ReadString(gAttrReader, "pickup_ID_String", "ID_String");
        if (text) id = CPickup__FindUnlockableId(this, text);
        emitterName = Attr__ReadString(gAttrReader, "pickup_emitter", "emitter");
        stationary = Attr__ReadInt(gAttrReader, "pickup_stationary", "") == 1;
    }
    if (typeIndex != -1) {
        info = &lbl_80358C2C[typeIndex];
    } else {
        int i;
        info = 0;
        for (i = 0; !info && lbl_80358C2C[i].kind; i++)
            if (lbl_80358C2C[i].kind == kind) info = &lbl_80358C2C[i];
        if (!info) info = &lbl_80358C2C[i];
    }
    home = Pos();
    oldPos = Pos();
    if (kind == PICKUP_ALCHEMY_ANIMAL) {
        CActor__LoadMotionFrom(this, "environ\\pickups", "ALCMY_Animal.mdb", "ALCMY_Animal.sdb", 0, 0, 0xFFFF);
    } else if (kind == PICKUP_ALCHEMY_LIVE_ANIMAL) {
        char file[50];
        char base[50];
        strcpy(base, modelName);
        sprintf(file, "%s.mdb", base);
        CActor__LoadMotionFrom(this, "environ\\Alchemy", file, "", 0, 0, 0xFFFF);
    }
    emitter = 0;
    if (info->flags & kPickupEmitter) {
        if (emitterName && *emitterName) CPickup__SetEmitter(this, emitterName);
        else CPickup__SetEmitter(this, info->emitter);
    }
    float variation = info->spin * 0.1f;
    float change = RandRange(&lbl_80405F88, -variation, variation);
    CSimple__SetRotVelY(this, info->spin + change);
    CSimple__SetSurfaceTypeByName(this, lbl_80405060[info->surface], 0);
    CPickup__SetStationary(this, (info->flags & (kPickupWaitsForGo | kPickupMoves)) != kPickupMoves || stationary);
    density = info->unk_30;
    bobTime = 0.0f;
    landed = 0;
    takeDelay = 0.5f;
    lifeLeft = 0.0f;
    if (kind == PICKUP_ALCHEMY_MINERAL) {
        if (Level() == LEVEL_ST2RWA || Level() == LEVEL_ST2RWB || Level() == LEVEL_ST2RWC) {
            CSimple__SetBoxSizeX(this, SizeX(this) * 4.0f);
            CSimple__SetBoxSizeY(this, info->scale.y * SizeY(this));
            CSimple__SetBoxSizeZ(this, SizeZ(this) * 4.0f);
        } else {
            CSimple__SetBoxSizeX(this, info->scale.x * SizeX(this));
            CSimple__SetBoxSizeY(this, info->scale.y * SizeY(this));
            CSimple__SetBoxSizeZ(this, info->scale.z * SizeZ(this));
        }
    } else {
        CSimple__SetBoxSizeX(this, info->scale.x * SizeX(this));
        CSimple__SetBoxSizeY(this, info->scale.y * SizeY(this));
        CSimple__SetBoxSizeZ(this, info->scale.z * SizeZ(this));
    }
    if (kind == PICKUP_ALCHEMY_MINERAL) CMover__SetStepUpHeight(this, 0.1f);
    if (info->flags & kPickupGroundOffset) {
        Model* model = (Model*)Database__GetReferencedObject(ts, 0);
        Vec3f offset(0.0f, -model->box.lo.y, 0.0f);
        CSimple__SetModelOffset((char*)this, &offset, 0);
        MoveBox(this, offset);
    }
    if (info->flags & kPickupShadow) {
        CSimple__AddShadow(this, info->shadowWidth, info->shadowLength);
        CSimple__SetShadowAlpha((char*)this, info->unk_3C);
    }
    if (info->flags & kPickupBillboard) ts->flags |= kInstanceBillboard;
    if (info->flags & kPickupHolographic) Instance__SetHolographic(ts, 1);
    lastSubmersion = 0.0f;
    if (lbl_803A0A94[0] == -1.0f) {
        float start = -lbl_80406F68;
        float step = lbl_80406F6C * 0.005f;
        float top = 0.0f;
        int i;
        for (i = 0; i < kBobSamples; i++) {
            float x = (float)i * step + start;
            float height = sinf(x);
            height += sinf(x * 2.0f);
            lbl_803A0A94[i] = height;
            float size = Abs(height);
            if (size > top) top = size;
        }
        for (i = 0; i < kBobSamples; i++) lbl_803A0A94[i] /= top;
    }
    if (info->flags & (kPickupMoves | kPickupHeld)) SceneMgr__ReattachInstance(ts, 0);
    breakable = (info->flags >> 16) & 1;    // kPickupBreakable
    if (breakable) CEventDispatcher__Register((char*)&gEvents, (char*)(EventHandler*)this, EVENT_TO_ACTORS);
    if (info && info->loopSound && *info->loopSound) sounds->PlaySoundNoOffset(info->loopSound);
    respawn = MagnetDelay(kind);
    return 1;
}

extern "C" {
// First row of the table for a kind, -1 if there is none.
int Pickup__FindTypeByKind(int kind)
{
    for (int i = 0; i < kPickupTypes; i++)
        if (lbl_80358C2C[i].kind == kind) return i;
    return -1;
}

// Row of the table by name, -1 if there is none.
int Pickup__FindTypeByName(const char* name)
{
    if (name && *name) {
        int count = kPickupTypes;
        for (int i = 0; i < count; i++)
            if (!strcasecmp(lbl_80358C2C[i].name, name)) return i;
    }
    return -1;
}

// Sets the type by name if it is not known yet, and the kind.
void CPickup__SetTypeByName(CPickup* self, const char* name)
{
    if (self->typeIndex == -1) self->typeIndex = Pickup__FindTypeByName(name);
    int row = self->typeIndex;
    if (row >= 0) self->kind = lbl_80358C2C[row].kind;
}

// A pickup that is not stationary falls until it lands.
void CPickup__SetStationary(CPickup* self, int stationary)
{
    CFloater__SetStationary(self, stationary);
    if (stationary) self->gravity = 0.0f;
    else {
        float gravity = self->defaultGravity;
        self->onGround = stationary;
        self->gravity = gravity;
        self->ts->scriptFlags &= ~0x10000000;
    }
}
}

// Timers of one frame: life, respawn, fuse, blinking before the end. Also bobbing, landing and the splash in water.
void CPickup::Actor_v14()
{
    CMover::Actor_v14();
    if (lifeLeft > 0.0f) {
        lifeLeft -= gTime.dt;
        if (lifeLeft <= 0.0f) {
            if (info && info->takenEffect && *info->takenEffect) SPAWN_EFFECT(this, info->takenEffect);
            if (unk_63C) fn_8009C0C0(this);
            CActor__MarkForDeath(this, 0.0f);
        }
    }
    if (respawnLeft != 0.0f) {
        respawnLeft -= gTime.dt;
        if (respawnLeft > 0.0f) {
            SetActive(this, 0);
        } else {
            respawnLeft = 0.0f;
            Actor_v11(0);
            CSimple__HideShadow(this, 0);
            CProtagonist__EnableCollision(this);
            CFloater__SetMovingToPos(this, 0);
            if (info->flags & kPickupBob) CPickup__UpdateBob(this);
            if (info->flags & kPickupHiddenAfterRespawn) {
                CSimple__SetAlpha(this, 0.0f);
                CSimple__HideShadow(this, 1);
            }
            if (info->takenEffect && *info->takenEffect) SPAWN_EFFECT(this, info->takenEffect);
            if (info->kind == PICKUP_FEATHER && !(gLevels[Level()].flags & LEVEL_DINKY_GAME)) CPickup__UsePurpleFeatherModel(this);
        }
    }
    if (!envActive) return;
    if (fuseLit) {
        if (fuseTime <= 0.0f) CPickup__BlowUp(this, 0);
        else fuseTime -= gTime.dt;
    }
    if (takeDelay > 0.0f) takeDelay -= gTime.dt;
    if (blinkTime > 0.0f) {
        blinkTime -= gTime.dt;
        if (blinkTime <= 0.0f) {
            if (ts->flags & kInstanceHidden) {
                blinkTime = lifeLeft * 0.25f;
                Actor_v11(0);
            } else {
                blinkTime = RandRange(&lbl_80405F88, 0.1f, 0.25f);
                Actor_v11(1);
            }
        }
    }
    if (thrower) {
        if ((CActor::pos - thrower->pos).Length() > throwerDistance) {
            StopIgnoring(this);
            thrower = 0;
        }
    }
    if (landed || (onGround && LenSq(vel) == 0.0f)) {
        vel = lbl_803D613C[0];
        if (!(info->flags & kPickupStaysMovable)) CFloater__SetStationary(this, 1);
        if (!thrower) StopIgnoring(this);
    }
    if ((info->flags & kPickupBob) && !fuseLit) {
        if (forceFirstFrame) {
            bobTime += RandRange(&lbl_80405F88, 0.0f, 1.0f);
            CPickup__UpdateBob(this);
        }
        if (ts->info->drawnFrame == lbl_803D6A94[0]) {
            bobTime += gTime.dt;
            CPickup__UpdateBob(this);
        }
    }
    if (Simple_v54()) return;
    if (info->flags & kPickupNoSplash) return;
    if (percentSubmerged > 0.0f && lastSubmersion == 0.0f) {
        SPAWN_EFFECT(this, "OneHand_Object_splash");
        Sfx__Play3DAtPos("water_splash", &this->CActor::pos, 0);
    }
    lastSubmersion = percentSubmerged;
}

void CPickup::Actor_v12() { CMover::Actor_v12(); }

// Stays awake while its fuse burns or somebody has just thrown it.
void CPickup::Simple_v50()
{
    if (fuseLit || thrower) {
        SetActive(this, 1);
    } else
        CMover::Simple_v50();
}

extern "C" {
// It was taken: sends the event of the table, plays the effects, and removes it or hides it until it comes back.
void CPickup__OnTaken(CPickup* self, CActor* taker)
{
    if (self->info->flags & (kPickupSendEvent | kPickupSendEventToTaker)) {
        if (self->info->flags & kPickupSendEvent)
            SendToHandler(&gEvents, self->info->event, (void*)self->info->eventData, self, 0);
        if (self->info->flags & kPickupSendEventToTaker)
            self->CSimple::HandleEvent(self->info->event, (void*)self->info->eventData, taker);
    }
    if (self->info->flags & kPickupRemove) CActor__MarkForDeath(self, 0.0f);
    if (self->emitter) {
        ParticleEmitter__Kill((void*)self->emitter);
        self->emitter = 0;
    }
    if (self->info && self->info->loopSound && *self->info->loopSound) self->sounds->Stop(self->info->loopSound);
    if (self->info && self->info->takenEffect && *self->info->takenEffect)
        SPAWN_EFFECT(self, self->info->takenEffect);
    if (self->info && self->info->takenSound && *self->info->takenSound)
        Sfx__Play3DAtPos(self->info->takenSound, &self->CActor::pos, 0);
    if (self->info && self->info->respawnTime != 0.0f) {
        self->respawnLeft = self->info->respawnTime;
        self->takes++;
        if (self->info->flags & kPickupRespawnAtHome) self->CActor::pos = self->home;
        if (self->info->maxTakes && self->takes > self->info->maxTakes) CActor__MarkForDeath(self, 0.0f);
        self->Actor_v11(1);
        CSimple__HideShadow(self, 1);
        CProtagonist__DisableCollision(self);
        if (self->info->flags & kPickupThrownAhead) self->CActor::pos += taker->vel * self->respawnLeft;
    }
}
}

// Touched: whoever answers kEventPickupTouched takes it. On a teeter a pickup that stays in place goes off.
void CPickup::Protagonist_v33(CActor* other, Contact* contact)
{
    if (takeDelay > 0.0f) return;
    if (!IsType(other, kClass_Protagonist)) return;
    if (IsDying(this)) return;
    if (ts->flags & kInstanceHidden) return;
    if (taken) return;
    if (!(info->flags & kPickupMoves) && other && IsType(other, kClass_Simple) && ((CSimple*)other)->actorType == ACTOR_TEETER) {
        CPickup__BlowUp(this, 1);
        return;
    }
    if (thrower && other == thrower) return;
    Vec3f up(0.0f, 1.0f, 0.0f);
    if (CPickup__OfferTo(this, other, CActor::pos, up) == 1) {
        CMover::Protagonist_v33(other, contact);
        CPickup__OnTaken(this, other);
    }
}

extern "C" {
// Offers the pickup to an actor, or to the rider if that is a mount or a catapult. Not zero if it was taken.
int CPickup__OfferTo(CPickup* self, CActor* other, const Vec3f& pos, const Vec3f& up)
{
    PickupTouch touch;
    PickupTouch* data = &touch;
    touch.pickup = self;
    touch.pos = pos;
    touch.up = up;
    touch.taken = 0;
    SendToActor(&gEvents, kEventPickupTouched, data, self, other);
    if (!touch.taken) {
        if (IsType(other, kClass_Mover)) {
            if (((CMover*)other)->rider) SendToActor(&gEvents, kEventPickupTouched, data, self, ((CMover*)other)->rider);
        } else if (IsType(other, kClass_Catapult)) {
            if (((CCatapult*)other)->rider) SendToActor(&gEvents, kEventPickupTouched, data, self, ((CCatapult*)other)->rider);
        }
    }
    return touch.taken;
}

// The parts of the event data. The receiver stores its answer through *taken.
void Pickup__GetHitResponseData(PickupTouch* touch, CPickup** pickup, Vec3f* pos, Vec3f* up, S32** taken)
{
    *pickup = touch->pickup;
    *pos = touch->pos;
    *up = touch->up;
    *taken = &touch->taken;
}

// Height above home, 0.25 to 0.75, from the bob curve with a period of 4 seconds. Not while it moves to a point.
void CPickup__UpdateBob(CPickup* self)
{
    if (self->movingToPos) return;
    int i = (int)floorf(fmodf(self->bobTime * 0.25f, 1.0f) * 200.0f);
    CFloater__SetHeight((char*)self, self->home.y + (lbl_803A0A94[i] * 0.25f + 0.5f));
}
}

// No collision while it is hidden, taken or carried.
int CPickup::Simple_v55()
{
    int bits = collisionParticipating;
    if (bits != -1) return bits;
    if (!envActive) return 0;
    if (ts->flags & kInstanceHidden) return 0;
    if (taken) return 0;
    if (info && !(info->flags & kPickupMoves)) return 5;
    if (ballistic.active) return 2;
    if (IsCarried(this)) return 0;
    if (Simple_v54()) return 5;
    return 7;
}

extern "C" {
// It is taken or destroyed: it does not move any more, and the holder is told.
void CPickup__NotifyTaken(CPickup* self)
{
    CActor* holder = self->holder;
    self->landed = 1;
    if (holder) SendToActor(&gEvents, kEventPickupTaken, self, self, holder);
}

// Without effect, for Pickup__SpawnedByJar.
void CPickup__SpawnedByJar(CPickup* self) {}

// Lets go of a pickup that was taken. It does not collide with the thrower until it is throwerDistance away.
void CPickup__Release(CPickup* self, CActor* thrower)
{
    if (self->taken) {
        self->unk_5E4 = 0;
        self->taken = 0;
        self->landed = 0;
        self->Actor_v11(0);
        CPickup__SetStationary(self, 0);
        EventHandler& handler = *self;
        SendToHandler(&gEvents, kEventPickupThrown, self, self, &handler);
    }
    self->thrower = thrower;
    ActorInterface* collision = (ActorInterface*)thrower->collision;
    self->ignoreInterface = collision;
    if (collision) {
        self->ignoreActor = collision->ActorInterface_v05();
        CActor* ignored = self->ignoreInterface->ActorInterface_v05();
        U32 groups = lbl_80405708;
        self->ignoredActor = ignored;
        if (groups) ignored->deathEvents |= groups;
    } else {
        self->ignoreActor = (CActor*)collision;
        self->ignoredActor = (CActor*)collision;
    }
}

// Kind of the pickup that gives an inventory item, PICKUP_NONE if there is none. Only looks at the first 24 rows.
int Pickup__KindFromInventoryId(int inventoryId)
{
    for (int i = 0; i < kPickupKinds; i++)
        if (inventoryId == lbl_80358C2C[i].inventoryId) return lbl_80358C2C[i].kind;
    return PICKUP_NONE;
}
}

static inline bool IsLevel(const GameSetup* setup, int level) { return setup->level == level; }

// A blast lights the fuse of a breakable pickup, 0.2 seconds for each unit of distance. Two events reset the pickups:
// in the river levels and three mini games they return home. EVENT_GO starts a pickup on its path.
void CPickup::HandleEvent(int id, void* data, CActor* sender)
{
    CMover::HandleEvent(id, data, sender);
    if (id == kEventBlast && breakable && !IsDying(this) && (ts->flags & kInstanceHidden) == 0) {
        BlastEvent* blast = (BlastEvent*)data;
        float distSq = LenSq(CActor::pos - blast->pos);
        if (distSq < blast->innerRadius * blast->innerRadius) {
            float delay = sqrtf(distSq) * 0.2f;
            if (fuseLit) {
                if (delay < fuseTime) fuseTime = delay;
            } else {
                fuseLit = 1;
                fuseTime = delay;
            }
        }
    }
    if (id == 0xC0039 || id == 0xA014E) {
        GameSetup* setup = gWorld->setup;
        if (IsLevel(setup, LEVEL_ST1RR1) || IsLevel(setup, LEVEL_ST1RR2) || IsLevel(setup, LEVEL_ST2RR3) ||
            IsLevel(setup, LEVEL_D_KUALIFIER) || IsLevel(setup, LEVEL_D_KRASHKOURSE) || IsLevel(setup, LEVEL_D_GLIDE))
            CActor::pos = home;
        if (info && (info->flags & kPickupRespawnOnReset) && respawnLeft != 0.0f) respawnLeft = 0.001f;
    }
    if (id == (EVENT_TO_ACTORS | EVENT_GO) && (info->flags & kPickupWaitsForGo) && path) {
        followingPath = 1;
        CPickup__SetStationary(this, 0);
    }
}

extern "C" {
// Goes off. With a projectile weapon in its table row it sends the blast of that weapon; quiet leaves out the blast and
// the shaking of the camera. It is removed after 2 seconds.
void CPickup__BlowUp(CPickup* self, int quiet)
{
    if (self->info && self->info->weaponType != -1) {
        WeaponDef* weapon = (WeaponDef*)WeaponRegistry__Find(&gWorld->weapons, self->info->weaponType);
        if (weapon && weapon->GetKind() == kWeaponProjectile) {
            MissileDef* def = &((ProjectileWeaponDef*)weapon)->missile;
            if (!quiet) ShakeCamera(0.5f, 0.4f, 20.0f, 5.0f, 15.0f, gCameraMgr, self->CActor::pos);
            Sfx__Play3DAtPos(def->hitSound, &self->CActor::pos, 0);
            SPAWN_EFFECT(self, def->hitEffect);
            SPAWN_EFFECT(self, "napefire");
            SPAWN_EFFECT(self, "napejar_explode");
            BlastEvent blast;
            blast.kind = 5;
            blast.owner = self->kind;
            blast.pos = self->CActor::pos;
            blast.innerRadius = def->force * 0.5f;
            blast.radius = def->force;
            blast.power = def->damage;
            blast.knockUp = 1;
            if (!quiet) {
                SendToAll(&gEvents, kEventBlast, &blast, self);
                ShakeCamera(0.5f, 0.25f, 20.0f, 5.0f, 15.0f, gCameraMgr, self->CActor::pos);
            }
        }
    }
    self->fuseLit = 0;
    self->fuseTime = 0.0f;
    SendToHandler(&gEvents, EVENT_TO_AVATARS | EVENT_ACTOR_REMOVED, 0, self, 0);
    if (self->holder) SendToActor(&gEvents, kEventPickupTaken, self, self, self->holder);
    self->Actor_v11(1);
    CActor__MarkForDeath(self, 2.0f);
}

// Replaces the emitter, which follows the pickup.
void CPickup__SetEmitter(CPickup* self, const char* name)
{
    if (self->emitter) {
        ParticleEmitter__Kill((void*)self->emitter);
        self->emitter = 0;
    }
    self->emitter = CreateEmitter(name, &self->CActor::pos, &self->vel, 0, 0, 0, 0, 0, -1);
}

// Takes the pickup out of play. It is still drawn with this alpha, or hidden if that is 0.
void CPickup__Disable(CPickup* self, float alpha)
{
    if (self->emitter) Emitter__Deactivate((void*)self->emitter);
    CProtagonist__DisableCollision(self);
    Instance__SetHolographic(self->ts, 1);
    if (alpha == 0.0f) {
        self->Actor_v11(1);
        CSimple__HideShadow(self, 1);
    } else
        self->ts->alpha = alpha;
}

// Brings back a pickup after CPickup__Disable.
void CPickup__Enable(CPickup* self)
{
    if (self->emitter) Emitter__Activate((void*)self->emitter);
    CProtagonist__EnableCollision(self);
    Instance__SetHolographic(self->ts, 0);
    self->Actor_v11(0);
    CSimple__HideShadow(self, 0);
    self->ts->alpha = 1.0f;
}

// Launches a feather: 0 yellow, 1 purple, 2 blue, 3 plain. With -1 it is purple, or yellow by a chance that grows as the
// health of the first player goes down. It disappears after `life` seconds.
void Pickup__SpawnFeather(const Vec3f& pos, const Vec3f& vel, int visibilitySet, int feather, float life)
{
    CAvatar* player = gWorld->GetPlayer(0);
    if (feather == -1) {
        float chance;
        if (player->health < 0.25f) chance = 0.2f;
        else if (player->health < 0.5f) chance = 0.15f;
        else if (player->health < 0.74f) chance = 0.1f;
        else chance = 0.0f;
        float random = RandRange(&lbl_80405F88, 0.0f, 1.0f);
        feather = 1;
        if (random < chance) feather = chance == 0.0f;
    }
    int kind;
    switch (feather) {
    case 0: kind = PICKUP_YELLOW_FEATHER; break;
    case 1: kind = PICKUP_PURPLE_FEATHER; break;
    case 2: kind = PICKUP_BLUE_FEATHER; break;
    case 3: kind = PICKUP_FEATHER; break;
    default: return;
    }
    CPickup* pickup = Pickup__CreateByKind(kind, pos, visibilitySet);
    if (pickup) {
        pickup->vel = vel;
        CPickup__SetDeathTimer(pickup, life);
        CPickup__SetStationary(pickup, 0);
        CActor__ClearSaveState(pickup);
        CMover__SetStepUpHeight(pickup, 0.1f);
    }
}

// Called at the end of the life when unk_63C is set, does nothing.
void fn_8009C0C0(CPickup* self) {}

// Limits the life to so many seconds; a shorter limit stays. It blinks in the last fifth or so.
void CPickup__SetDeathTimer(CPickup* self, float seconds)
{
    float left = self->lifeLeft;
    if (left != 0.0f && seconds > left) return;
    self->lifeLeft = seconds;
    float part = RandRange(&lbl_80405F88, 0.75f, 0.85f);
    self->blinkTime = self->lifeLeft * part;
}

// Number of an unlockable by name, -1 if there is none.
int CPickup__FindUnlockableId(CPickup* self, const char* name)
{
    UnlockableId* entry = lbl_80375F20;
    UnlockableId* last = &lbl_80375F20[29];
    do {
        if (strcmp(entry->name, name) == 0) goto found;
        entry++;
    } while (entry <= last);
    return -1;
found:
    return entry->id;
}
}

const char* CPickup::GetTypeName() { return "Pickup"; }

extern "C" {
// How often it was taken, from a saved game. A feather that was taken before looks like a purple one.
void CPickup__SetTakes(CPickup* self, int takes)
{
    const PickupType* info = self->info;
    self->takes = takes;
    if (!info && self->typeIndex != -1) self->info = &lbl_80358C2C[self->typeIndex];
    if (self->info->kind == PICKUP_FEATHER && self->takes > 0) CPickup__UsePurpleFeatherModel(self);
}

// Gives it the model of the purple feather, if that is loaded.
void CPickup__UsePurpleFeatherModel(CPickup* self)
{
    Model** model = FindModel(&gDataPath, "replace\\purplefeather", 0, 0);
    if (model) self->ts->model = *model;
}

// Creates a pickup of a kind at a place, 0 if that fails. It does not collide with missiles and other pickups.
CPickup* Pickup__CreateByKind(int kind, const Vec3f& pos, int visibilitySet)
{
    if (!lbl_80405068) {
        for (int i = 0; i < kPickupKinds; i++) {
            int row = Pickup__FindTypeByKind(i);
            if (row != -1) lbl_803BF67C[i] = lbl_80358C2C[row].name;
            else lbl_803BF67C[i] = 0;
        }
        lbl_80405068 = 1;
    }
    if (kind < kPickupKinds) {
        if (!lbl_803BF67C[kind]) return 0;
        CPickup* pickup = (CPickup*)Simple__CreateFromType(lbl_803BF67C[kind], lbl_803BF67C[kind], "", "", pos, 0.0f, visibilitySet);
        pickup->excludeMask = With(With(pickup->excludeMask, kLayer00000001.v), kLayer00000020.v);
        return pickup;
    }
    return 0;
}

int CPickup__GetRecordSize(CPickup* self) { return sizeof(PickupRecord); }
}

int CPickup::Actor_v22() { return CPickup__GetRecordSize(this) + CMover::Actor_v22(); }

int CPickup::Actor_v23(void* data, int save)
{
    PickupRecord* record = (PickupRecord*)data;
    if (save) {
        record->home = home;
        record->bobTime = bobTime;
        record->lastSubmersion = lastSubmersion;
        record->id = id;
        record->unk_18 = unk_5E8;
        record->taken = taken;
        record->landed = landed;
        record->holder = 0;
        record->breakable = breakable;
        record->fuseLit = fuseLit;
        record->fuseTime = fuseTime;
        record->takeDelay = takeDelay;
        record->lifeLeft = lifeLeft;
        record->blinkTime = blinkTime;
        record->unk_38 = unk_63C;
        record->respawnLeft = respawnLeft;
        if (holder) record->holder = holder->saveKey;
    } else {
        home = record->home;
        bobTime = record->bobTime;
        lastSubmersion = record->lastSubmersion;
        id = record->id;
        unk_5E8 = record->unk_18;
        taken = record->taken;
        landed = record->landed;
        holder = 0;
        breakable = record->breakable;
        fuseLit = record->fuseLit;
        fuseTime = record->fuseTime;
        takeDelay = record->takeDelay;
        lifeLeft = record->lifeLeft;
        blinkTime = record->blinkTime;
        unk_63C = record->unk_38;
        respawnLeft = record->respawnLeft;
        if (record->holder) holder = (CActor*)CActorMgr__FindBySaveKey(record->holder);
    }
    CMover::Actor_v23((char*)record + CPickup__GetRecordSize(this), save);
    return CPickup::Actor_v22();
}
