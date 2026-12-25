// CVolTrigger: volumes that act on the avatar inside. Updrafts, water geysers, and messages to the script or the level.
#define OWNS_800AC0BC
#include "game/functions.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/script.h"
#include "game/world.h"

// Event numbers for an avatar that enters or leaves a volume.
enum {
    kEventVolumeEntered = 0x01E,
    kEventVolumeLeft = 0x01F
};

extern "C" {
extern char gAttrReader[];              // reader of the level settings
extern char lbl_80344EA0[];             // vtable of PooledObject
extern char lbl_803736A8[];             // vtable of ObbObbPair

U32 CreateEmitter(const char* name, Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int KillEmitter(U32 emitter) asm("ParticleEmitter__Kill");
int StartEmitter(U32 emitter) asm("Emitter__Activate");
int StopEmitter(U32 emitter) asm("Emitter__Deactivate");
int IsEmitterActive(U32 emitter) asm("Emitter__IsActive");

void CVolTrigger__AvatarInside(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__AvatarLeft(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__ReadActionSettings(CVolTrigger* self);
void CVolTrigger__StepAction(CVolTrigger* self, float dt);
int CVolTrigger__Contains(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__InitUpdraft(CVolTrigger* self);
void CVolTrigger__UpdraftInside(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__UpdraftLeft(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__InitGeyser(CVolTrigger* self);
void CVolTrigger__GeyserInside(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__StepGeyser(CVolTrigger* self, float dt);
void CVolTrigger__NotifyScriptEntered(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__NotifyScriptLeft(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__InitNotifyLevel(CVolTrigger* self);
void CVolTrigger__NotifyLevelEntered(CVolTrigger* self, CAvatar* avatar);
void CVolTrigger__NotifyLevelLeft(CVolTrigger* self, CAvatar* avatar);
}

// The box of an actor.
template <class T> static inline ObbShape* Box(T* actor) { return (ObbShape*)actor->ActorInterface_v14(); }
static inline float BoxTop(CVolTrigger* self) { float y = Box(self)->pos->y; return y + Box(self)->box.hi.y; }
static inline float BoxBottom(CVolTrigger* self) { float y = Box(self)->pos->y; return y + Box(self)->box.lo.y; }

static inline void EmitterOn(U32& emitter) { if (emitter && !IsEmitterActive(emitter)) StartEmitter(emitter); }
static inline void EmitterOff(U32& emitter) { if (emitter && IsEmitterActive(emitter)) StopEmitter(emitter); }

// ObbObbPair with an inline destructor, for a test on the stack.
struct LocalPooled {
    GP(void) pool;
    S32 links[3];
    GP(char) vtable;
    LocalPooled(void* p) { pool = p; }
    ~LocalPooled() { vtable = lbl_80344EA0; }
};
struct LocalPair : LocalPooled {
    S32 kind;
    GP(ObbShape) a;
    GP(ObbShape) b;
    LocalPair(void* p, int k, ObbShape* x, ObbShape* y) : LocalPooled(p) { kind = k; vtable = lbl_803736A8; a = x; b = y; }
};
struct LocalObbPair : LocalPair {
    U32 done;
    char results[0x154];
    Vec3f points[48];
    char result[0x28];
    LocalObbPair(ObbShape* x, ObbShape* y) : LocalPair(0, kPairObbObb, x, y) { done = 0; }
    int Test() { return ObbObbPair__Test(this); }
};
SIZE_CHECK(LocalObbPair, 0x3E0);

// Rectangle on the ground plane around the box of a model.
struct GroundRect {
    F32 minX, minZ, maxX, maxZ;
    GroundRect(const Instance* model)
    {
        minX = model->box.lo.x;
        minZ = model->box.lo.z;
        maxX = model->box.hi.x;
        maxZ = model->box.hi.z;
    }
    bool Overlaps(const F32* rect) const { return rect[2] >= minX && rect[0] <= maxX && rect[1] <= maxZ && rect[3] >= minZ; }
};

CVolTrigger::CVolTrigger() : CSimple(*kClass_VolTrigger) {}

CVolTrigger::~CVolTrigger()
{
    SfxLoop__Stop(&sound);
    if (topEmitter) KillEmitter(topEmitter);
    if (bottomEmitter) KillEmitter(bottomEmitter);
    if (unk_428) SwooshGenerator__Remove(unk_428);
}

// Reads the settings of the section voltrigger_info.
int CVolTrigger::Simple_v45()
{
    char* text = 0;
    if (!CSimple::Simple_v45()) return 0;
    sound = 0;
    topEmitter = 0;
    bottomEmitter = 0;
    bottomOffset = 0.0f;
    unk_428 = 0;
    if (hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "voltrigger_info");
        char* effect = Attr__ReadString(gAttrReader, "topemitter", "topemitter");
        if (effect && effect[0]) {
            topPosition.Set(0.0f, 0.0f, 0.0f);
            topEmitter = CreateEmitter(effect, &topPosition, 0, 0, 0, 0, 0, 0, -1);
        }
        effect = Attr__ReadString(gAttrReader, "bottomemitter", "bottomemitter");
        if (effect && effect[0]) {
            bottomPosition = pos;
            bottomEmitter = CreateEmitter(effect, &bottomPosition, 0, 0, 0, 0, 0, 0, -1);
        }
        char* typeName = Attr__ReadString(gAttrReader, "triggertype", "triggertype");
        triggerType = -1;
        if (typeName) {
            if (!strcasecmp(typeName, "AABB")) triggerType = 0;
            else if (!strcasecmp(typeName, "Path")) triggerType = 3;
        }
        text = Attr__ReadString(gAttrReader, "triggeraction", "triggeraction");
        action = -1;
        if (text) {
            for (int i = 0; lbl_803A1338[i].action; i++) {
                if (!strcasecmp(text, lbl_803A1338[i].name)) action = lbl_803A1338[i].action;
            }
            CVolTrigger__ReadActionSettings(this);
        }
    }
    entered = 0;
    enabled = 1;
    float x = Box(this)->box.hi.x;
    float radius = Min(x, Box(this)->box.hi.z);
    radiusSq = radius * radius;
    CProtagonist__DisableCollision(this);
    Actor_v11(1);
    activeLOD = 5;
    CEventDispatcher__Register((char*)&gEvents, (char*)(EventHandler*)this, EVENT_TO_ACTORS);
    avatarIndex = -1;
    return 1;
}

// Draws the box while the volume is enabled.
void CVolTrigger::Actor_v19(const F32* rect)
{
    if (!enabled) return;
    GroundRect bounds(ts);
    if (bounds.Overlaps(rect)) OrientedBox__DebugDraw(Box(this), 4);
}

// Moves the effects with the volume and finds out which avatar is inside. Only one avatar counts at a time.
void CVolTrigger::Actor_v14()
{
    CSimple::Actor_v14();
    if (!envActive) return;
    Vec3f& place = pos;
    Vec3f& top = topPosition;
    top = place;
    float y = top.y;
    float hi = Box(this)->box.hi.y;
    float lo = Box(this)->box.lo.y;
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

void CVolTrigger::Protagonist_v26(F32 dt)
{
    CSimple::Protagonist_v26(dt);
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

// Whether the avatar is inside: an updraft is an upright cylinder that ends 1 above its box, the others are boxes.
int CVolTrigger__Contains(CVolTrigger* self, CAvatar* avatar)
{
    if (self->action == VOLTRIGGER_UPDRAFT) {
        float lo = BoxBottom(self);
        float hi = Box(self)->pos->y;
        hi += Box(self)->box.hi.y;
        hi += 1.0f;
        if (Box(avatar)->pos->y < lo || Box(avatar)->pos->y > hi) return 0;
        Vec3f d = *Box(avatar)->pos - *Box(self)->pos;
        return LenSqXZ(d) <= self->radiusSq;
    }
    ObbShape* box = Box(self);
    LocalObbPair pair(box, Box(avatar));
    LocalObbPair* p = &pair;
    return p->Test();
}

// Settings of an updraft. The effect at the bottom is made for a height of 20: in a lower box it starts further down.
void CVolTrigger__InitUpdraft(CVolTrigger* self)
{
    float top = Box(self)->box.hi.y;
    float height = top - Box(self)->box.lo.y;
    float falloff = 1.0f;
    if (self->hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "voltrigger_info");
        self->maxUpdraft = Attr__ReadFloat(gAttrReader, "maxupdraft", "maxupdraft");
        falloff = Attr__ReadFloat(gAttrReader, "falloff", "falloff");
    }
    if (IsZero(falloff, self->maxUpdraft)) self->updraftRate = 3.39e38f;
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
    CAvatar__SetUpdraft((char*)avatar, lift, p.y - bottom, top - place.y, &place);
}

// The avatar has left the updraft: a lift of -1 ends it.
void CVolTrigger__UpdraftLeft(CVolTrigger* self, CAvatar* avatar)
{
    Vec3f none;
    ZeroVec(none);
    SfxLoop__Stop(&self->sound);
    CAvatar__SetUpdraft((char*)avatar, -1.0f, 0.0f, 0.0f, &none);
}

// Settings of a water geyser. It starts below the ground, by the height of its box. The effect at the bottom is made for
// a height of 21: in a lower box it starts further down.
void CVolTrigger__InitGeyser(CVolTrigger* self)
{
    float top = Box(self)->box.hi.y;
    float height = top - Box(self)->box.lo.y;
    if (self->hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "voltrigger_info");
        self->triggerDelay = Attr__ReadFloat(gAttrReader, "triggerdelay", "triggerdelay");
        self->maxRiseSpeed = Attr__ReadFloat(gAttrReader, "maxrisespeed", "maxrisespeed");
        self->acceleration = Attr__ReadFloat(gAttrReader, "acceleration", "acceleration");
        self->activeTime = Attr__ReadFloat(gAttrReader, "activetime", "activetime");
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
    d = self->pos - *Box(avatar)->pos;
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
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | kEventVolumeEntered, 0, avatar, &script);
    }
}

void CVolTrigger__NotifyScriptLeft(CVolTrigger* self, CAvatar* avatar)
{
    EventHandler& script = *self;
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | kEventVolumeLeft, 0, avatar, &script);
}

// Settings of a volume that tells the level.
void CVolTrigger__InitNotifyLevel(CVolTrigger* self)
{
    if (self->hasAttributes) {
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, "voltrigger_info");
        self->id = Attr__ReadInt(gAttrReader, "id", "id");
    }
}

void CVolTrigger__NotifyLevelEntered(CVolTrigger* self, CAvatar* avatar)
{
    if (!self->entered)
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | kEventVolumeEntered, (int)&self->id, avatar, 0);
}

void CVolTrigger__NotifyLevelLeft(CVolTrigger* self, CAvatar* avatar)
{
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | kEventVolumeLeft, (int)&self->id, avatar, 0);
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
            if (unk_428) SwooshGenerator__Deactivate(unk_428);
        }
    } else if (id == (EVENT_TO_ACTORS | EVENT_GO)) {
        if (!enabled) {
            enabled = 1;
            entered = 0;
            EmitterOn(topEmitter);
            EmitterOn(bottomEmitter);
            if (unk_428) SwooshGenerator__Activate((char*)(void*)unk_428);
        }
    }
}

const char* CVolTrigger::GetTypeName() { return "VolTrigger"; }
