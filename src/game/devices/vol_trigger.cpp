// CVolTrigger: volumes that act on the avatar inside. Updrafts, water geysers, and messages to the script or the level.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/script.h"
#include "game/world.h"
#include "game/inline/helpers.h"

// Event numbers for an avatar that enters or leaves a volume.
enum {
    kEventVolumeEntered = 0x01E,
    kEventVolumeLeft = 0x01F
};

extern "C" {

U32 CreateEmitter_VolTrigger(const char* name, Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int KillEmitter_VolTrigger(U32 emitter) asm("ParticleEmitter__Kill");
int StartEmitter(U32 emitter) asm("Emitter__Activate");
int StopEmitter(U32 emitter) asm("Emitter__Deactivate");
}

static inline float BoxTop(CVolTrigger* self) { float y = BoxOf(self)->pos->y; return y + BoxOf(self)->box.hi.y; }
static inline float BoxBottom(CVolTrigger* self) { float y = BoxOf(self)->pos->y; return y + BoxOf(self)->box.lo.y; }

static inline void EmitterOn(U32& emitter) { if (emitter && !Emitter__IsActive(emitter)) StartEmitter(emitter); }
static inline void EmitterOff(U32& emitter) { if (emitter && Emitter__IsActive(emitter)) StopEmitter(emitter); }

VolTriggerActionName kVolTriggerActions[] = {
    { "Updraft", VOLTRIGGER_UPDRAFT },
    { "WaterGeyser", VOLTRIGGER_WATER_GEYSER },
    { "NotifyScript", VOLTRIGGER_NOTIFY_SCRIPT },
    { "NotifyLevel", VOLTRIGGER_NOTIFY_LEVEL },
    { "", 0 }
};

CVolTrigger::CVolTrigger() : CSimple(*kClass_VolTrigger) {}

CVolTrigger::~CVolTrigger()
{
    SfxLoop__Stop(&sound);
    if (topEmitter) KillEmitter_VolTrigger(topEmitter);
    if (bottomEmitter) KillEmitter_VolTrigger(bottomEmitter);
    if (swooshes) SwooshGenerator__Remove(swooshes);
}

// Reads the settings of the section voltrigger_info.
int CVolTrigger::Setup()
{
    char* text = 0;
    if (!CSimple::Setup()) return 0;
    sound = 0;
    topEmitter = 0;
    bottomEmitter = 0;
    bottomOffset = 0.0f;
    swooshes = 0;
    if (hasAttributes) {
        PropertyStream__OnRead(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "voltrigger_info");
        char* effect = Attr__ReadString(&gAttrReader, "topemitter", "topemitter");
        if (effect && effect[0]) {
            topPosition.Set(0.0f, 0.0f, 0.0f);
            topEmitter = CreateEmitter_VolTrigger(effect, &topPosition, 0, 0, 0, 0, 0, 0, -1);
        }
        effect = Attr__ReadString(&gAttrReader, "bottomemitter", "bottomemitter");
        if (effect && effect[0]) {
            bottomPosition = pos;
            bottomEmitter = CreateEmitter_VolTrigger(effect, &bottomPosition, 0, 0, 0, 0, 0, 0, -1);
        }
        char* typeName = Attr__ReadString(&gAttrReader, "triggertype", "triggertype");
        triggerType = -1;
        if (typeName) {
            if (!strcasecmp(typeName, "AABB")) triggerType = 0;
            else if (!strcasecmp(typeName, "Path")) triggerType = 3;
        }
        text = Attr__ReadString(&gAttrReader, "triggeraction", "triggeraction");
        action = -1;
        if (text) {
            for (int i = 0; kVolTriggerActions[i].action; i++) {
                if (!strcasecmp(text, kVolTriggerActions[i].name)) action = kVolTriggerActions[i].action;
            }
            CVolTrigger__ReadActionSettings(this);
        }
    }
    entered = 0;
    enabled = 1;
    float x = BoxOf(this)->box.hi.x;
    float radius = Min(x, BoxOf(this)->box.hi.z);
    radiusSq = radius * radius;
    CProtagonist__DisableCollision(this);
    Hide(1);
    activeLOD = 5;
    CEventDispatcher__Register(&gEvents, this, EVENT_TO_ACTORS);
    avatarIndex = -1;
    return 1;
}

// Draws the box while the volume is enabled.
void CVolTrigger::DebugDrawInRect(const F32* rect)
{
    if (!enabled) return;
    InstanceRect bounds(ts);
    if (((const RectXZ*)rect)->Overlaps(&bounds)) OrientedBox__DebugDraw(BoxOf(this), 4);
}

// Moves the effects with the volume and finds out which avatar is inside. Only one avatar counts at a time.
void CVolTrigger::PreUpdate()
{
    CSimple::PreUpdate();
    if (!envActive) return;
    Vec3f& place = pos;
    Vec3f& top = topPosition;
    top = place;
    float y = top.y;
    float hi = BoxOf(this)->box.hi.y;
    float lo = BoxOf(this)->box.lo.y;
    top.y = y + hi - lo;
    Vec3f& bottom = bottomPosition;
    bottom = place;
    bottom.y = bottom.y + bottomOffset;
    if (!enabled) return;
    for (int i = 0; i < (int)gWorld->setup->numPlayers; i++) {
        CAvatar* avatar = gWorld->GetPlayer(i);
        if (!avatar) break;
        if (triggerType != 0) continue;
        if ((avatarIndex == -1 || avatarIndex == i) && CVolTrigger__Contains(this, avatar)) {
            CVolTrigger__AvatarInside(this, avatar);
            avatarIndex = i;
        } else if (entered && avatarIndex == i) {
            CVolTrigger__AvatarLeft(this, avatar);
            avatarIndex = -1;
        }
    }
}

void CVolTrigger::Move(F32 dt)
{
    CSimple::Move(dt);
    if (envActive) CVolTrigger__StepAction(this, dt);
}

extern "C" {
// In every frame with an avatar inside.
void CVolTrigger__AvatarInside(CVolTrigger* self, CAvatar* avatar)
{
    switch (self->action) {
    case VOLTRIGGER_UPDRAFT:
        CVolTrigger__UpdraftInside(self, avatar);
        break;
    case VOLTRIGGER_WATER_GEYSER:
        CVolTrigger__GeyserInside(self, avatar);
        break;
    case VOLTRIGGER_NOTIFY_SCRIPT:
        CVolTrigger__NotifyScriptEntered(self, avatar);
        break;
    case VOLTRIGGER_NOTIFY_LEVEL:
        CVolTrigger__NotifyLevelEntered(self, avatar);
        break;
    }
    self->entered = 1;
}

// The avatar has left.
void CVolTrigger__AvatarLeft(CVolTrigger* self, CAvatar* avatar)
{
    int action = self->action;
    self->entered = 0;
    switch (action) {
    case VOLTRIGGER_UPDRAFT:
        CVolTrigger__UpdraftLeft(self, avatar);
        break;
    case VOLTRIGGER_NOTIFY_SCRIPT:
        CVolTrigger__NotifyScriptLeft(self, avatar);
        break;
    case VOLTRIGGER_NOTIFY_LEVEL:
        CVolTrigger__NotifyLevelLeft(self, avatar);
        break;
    }
}

// Reads the settings of the action.
void CVolTrigger__ReadActionSettings(CVolTrigger* self)
{
    switch (self->action) {
    case VOLTRIGGER_UPDRAFT:
        CVolTrigger__InitUpdraft(self);
        break;
    case VOLTRIGGER_WATER_GEYSER:
        CVolTrigger__InitGeyser(self);
        break;
    case VOLTRIGGER_NOTIFY_LEVEL:
        CVolTrigger__InitNotifyLevel(self);
        break;
    }
}

void CVolTrigger__StepAction(CVolTrigger* self, float dt)
{
    if (self->action == VOLTRIGGER_WATER_GEYSER) CVolTrigger__StepGeyser(self, dt);
}

#ifdef WHOLE_UNIT
// Retail has only the constants of this function, before those of CVolTrigger__Contains: nothing calls it, so the linker dropped
// it. What it did is a guess.
void CVolTrigger__Dropped(CVolTrigger* self)
{
    float updraft = Attr__ReadFloat(&gAttrReader, "updraft", "updraft");
    if (updraft == kNoSetting) updraft = 0.5f;
    self->maxUpdraft = updraft;
    self->updraftRate = 0.0f;
}
#endif

// Whether the avatar is inside: an updraft is an upright cylinder that ends 1 above its box, the others are boxes.
int CVolTrigger__Contains(CVolTrigger* self, CAvatar* avatar)
{
    if (self->action == VOLTRIGGER_UPDRAFT) {
        float lo = BoxBottom(self);
        float hi = BoxOf(self)->pos->y;
        hi += BoxOf(self)->box.hi.y;
        hi += 1.0f;
        if (BoxOf(avatar)->pos->y < lo || BoxOf(avatar)->pos->y > hi) return 0;
        Vec3f d = *BoxOf(avatar)->pos - *BoxOf(self)->pos;
        return LenSqXZ(d) <= self->radiusSq;
    }
    ObbShape* box = BoxOf(self);
    StackObbObbPair pair(box, BoxOf(avatar));
    StackObbObbPair* p = &pair;
    return p->Test();
}

// Settings of an updraft. The effect at the bottom is made for a height of 20: in a lower box it starts further down.
void CVolTrigger__InitUpdraft(CVolTrigger* self)
{
    float top = BoxOf(self)->box.hi.y;
    float height = top - BoxOf(self)->box.lo.y;
    float falloff = 1.0f;
    if (self->hasAttributes) {
        PropertyStream__OnRead(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "voltrigger_info");
        self->maxUpdraft = Attr__ReadFloat(&gAttrReader, "maxupdraft", "maxupdraft");
        falloff = Attr__ReadFloat(&gAttrReader, "falloff", "falloff");
    }
    if (IsZero(falloff, self->maxUpdraft)) self->updraftRate = kNoSetting;
    else self->updraftRate = self->maxUpdraft / falloff;
    if (height < 20.0f) self->bottomOffset = height - 20.0f;
}

// Lifts an avatar in the chicken suit, less near the top of the volume.
void CVolTrigger__UpdraftInside(CVolTrigger* self, CAvatar* avatar)
{
    if (!avatar->inventory->Has(AVATAR_ITEM_CHICKEN_SUIT)) return;
    if (!self->sound) Sfx__Play3D("airgeyser2_L", self, 0.3f, 0.0f, &self->sound);
    Vec3f& p = avatar->pos;
    float top = BoxTop(self);
    float lift = (top - p.y) * self->updraftRate;
    if (lift <= 0.0f) return;
    if (lift > self->maxUpdraft) lift = self->maxUpdraft;
    float bottom = BoxBottom(self);
    Vec3f& place = self->pos;
    CAvatar__SetUpdraft(avatar, lift, p.y - bottom, top - place.y, &place);
}

// The avatar has left the updraft: a lift of -1 ends it.
void CVolTrigger__UpdraftLeft(CVolTrigger* self, CAvatar* avatar)
{
    Vec3f none;
    ZeroVec(none);
    SfxLoop__Stop(&self->sound);
    CAvatar__SetUpdraft(avatar, -1.0f, 0.0f, 0.0f, &none);
}

// Settings of a water geyser. It starts below the ground, by the height of its box. The effect at the bottom is made for
// a height of 21: in a lower box it starts further down.
void CVolTrigger__InitGeyser(CVolTrigger* self)
{
    float top = BoxOf(self)->box.hi.y;
    float height = top - BoxOf(self)->box.lo.y;
    if (self->hasAttributes) {
        PropertyStream__OnRead(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "voltrigger_info");
        self->triggerDelay = Attr__ReadFloat(&gAttrReader, "triggerdelay", "triggerdelay");
        self->maxRiseSpeed = Attr__ReadFloat(&gAttrReader, "maxrisespeed", "maxrisespeed");
        self->acceleration = Attr__ReadFloat(&gAttrReader, "acceleration", "acceleration");
        self->activeTime = Attr__ReadFloat(&gAttrReader, "activetime", "activetime");
        Vec3f& place = self->pos;
        float rise = self->obbHalfSize.y + self->obbHalfSize.y;
        self->riseHeight = rise;
        self->topHeight = place.y;
        self->phase = kGeyserBottom;
        self->riseSpeed = self->phaseTime = 0.0f;
        place.y -= rise;
        if (height < 21.0f) self->bottomOffset = height - 21.0f;
    }
}

// Throws the avatar away from the geyser.
void CVolTrigger__GeyserInside(CVolTrigger* self, CAvatar* avatar)
{
    Vec3f v, d;
    Mtx33 turn;
    turn.SetIdentity();
    d = self->pos - *BoxOf(avatar)->pos;
    turn.SetRotY(Yaw(d));
    v.Set(0.0f, 3.0f, -10.0f);
    d = v * turn;
    avatar->vel = d;
}

static inline void Accelerate(CVolTrigger* self, float dt)
{
    if (self->riseSpeed < self->maxRiseSpeed) self->riseSpeed += self->acceleration * dt;
    else self->riseSpeed = self->maxRiseSpeed;
}

// Moves a geyser: it waits below for triggerDelay seconds, rises, stays up for activeTime seconds and sinks. A disabled
// one stays below.
void CVolTrigger__StepGeyser(CVolTrigger* self, float dt)
{
    self->phaseTime += dt;
    if (!self->enabled) {
        self->phase = kGeyserBottom;
        self->pos.y = self->topHeight - self->riseHeight;
        self->phaseTime = 0.0f;
    }
    switch (self->phase) {
    case kGeyserBottom:
        SfxLoop__Stop(&self->sound);
        EmitterOff(self->topEmitter);
        EmitterOff(self->bottomEmitter);
        if (self->phaseTime >= self->triggerDelay) {
            self->phase = kGeyserRising;
            self->phaseTime = 0.0f;
            self->riseSpeed = 0.0f;
        }
        break;
    case kGeyserRising: {
        if (!self->sound) Sfx__Play3D("wtrgeyser1_L", self, 1.0f, 0.0f, &self->sound);
        EmitterOn(self->topEmitter);
        EmitterOn(self->bottomEmitter);
        Accelerate(self, dt);
        Vec3f& place = self->pos;
        if (place.y < self->topHeight) {
            place.y += self->riseSpeed * dt;
        } else {
            self->phase = kGeyserTop;
            place.y = self->topHeight;
            self->phaseTime = 0.0f;
        }
        break;
    }
    case kGeyserTop:
        EmitterOff(self->topEmitter);
        if (self->phaseTime >= self->activeTime) {
            self->phase = kGeyserSinking;
            self->phaseTime = 0.0f;
            self->riseSpeed = 0.0f;
        }
        break;
    case kGeyserSinking: {
        Accelerate(self, dt);
        Vec3f& place = self->pos;
        float bottom = self->topHeight - self->riseHeight;
        if (place.y > bottom) {
            place.y -= self->riseSpeed * dt;
        } else {
            self->phase = kGeyserBottom;
            place.y = bottom;
            self->phaseTime = 0.0f;
        }
        break;
    }
    }
}

// The messages to the script go to the volume itself, those to the level carry the number of the volume.
void CVolTrigger__NotifyScriptEntered(CVolTrigger* self, CAvatar* avatar)
{
    if (!self->entered) {
        EventHandler& script = *self;
        CEventDispatcher__Send(&gEvents, EVENT_TO_ACTORS | kEventVolumeEntered, 0, avatar, &script);
    }
}

void CVolTrigger__NotifyScriptLeft(CVolTrigger* self, CAvatar* avatar)
{
    EventHandler& script = *self;
    CEventDispatcher__Send(&gEvents, EVENT_TO_ACTORS | kEventVolumeLeft, 0, avatar, &script);
}

// Settings of a volume that tells the level.
void CVolTrigger__InitNotifyLevel(CVolTrigger* self)
{
    if (self->hasAttributes) {
        PropertyStream__OnRead(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "voltrigger_info");
        self->id = Attr__ReadInt(&gAttrReader, "id", "id");
    }
}

void CVolTrigger__NotifyLevelEntered(CVolTrigger* self, CAvatar* avatar)
{
    if (!self->entered)
        CEventDispatcher__Send(&gEvents, EVENT_TO_LEVEL | kEventVolumeEntered, &self->id, avatar, 0);
}

void CVolTrigger__NotifyLevelLeft(CVolTrigger* self, CAvatar* avatar)
{
    CEventDispatcher__Send(&gEvents, EVENT_TO_LEVEL | kEventVolumeLeft, &self->id, avatar, 0);
}
}

// Stop and go switch the volume and its effects. With an AI script the script gets the events instead.
void CVolTrigger::HandleEvent(int id, void* data, CActor* sender)
{
    if (ts->threads[TS_THREAD_AI]) {
        CSimple::HandleEvent(id, data, sender);
        return;
    }
    if (id == (EVENT_TO_ACTORS | EVENT_STOP)) {
        if (enabled) {
            enabled = 0;
            entered = 0;
            EmitterOff(topEmitter);
            EmitterOff(bottomEmitter);
            if (swooshes) SwooshGenerator__Deactivate(swooshes);
        }
    } else if (id == (EVENT_TO_ACTORS | EVENT_GO)) {
        if (!enabled) {
            enabled = 1;
            entered = 0;
            EmitterOn(topEmitter);
            EmitterOn(bottomEmitter);
            if (swooshes) SwooshGenerator__Activate(swooshes);
        }
    }
}

const char* CVolTrigger::GetTypeName() { return "VolTrigger"; }
