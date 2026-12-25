// CTriggerBox: a box that sends an event when avatars, other actors or missiles touch it, enter it or leave it.
#define OWNS_800A98D8
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/level.h"
#include "game/missile.h"
#include "game/model.h"
#include "game/path.h"
#include "game/script.h"
#include "game/world.h"

// TriggerType::kind
enum TriggerKind {
    kTriggerKindVolume = 0,
    kTriggerKindPlate = 1,
    kTriggerKindCheckPoint = 2,
    kTriggerKindParticle = 3
};

// Bits of CTriggerBox::flags besides TriggerFlags.
enum {
    kTriggerNoContacts = 0x8000,        // collides with none of those that may fire it
    kTriggerAlwaysAwake = 0x10000,
    kTriggerWatchesPlayers = 0x40000,   // with more than one player: kTriggerWatchesActors
    kTriggerKeepsList = kTriggerVolumetric | kTriggerWatchesActors
};

enum {
    kMaxActorsInside = 16,              // CTriggerBox::actorsInside
    kSettingMissing = 0x7FFFFFFF        // result of Attr__ReadInt
};

// Events that a box with a list of the actors inside receives from an actor.
enum {
    EVENT_CHECK_TRIGGER = 0xE0,         // the sender may be inside now
    EVENT_LEAVE_TRIGGER = 0xE1          // the sender is not inside any more
};

// Which of the two events of a trigger is sent.
enum TriggerEvent {
    kEnterEvent = 0,
    kLeaveEvent = 1
};

// What a box adds to a saved game.
struct TriggerBoxRecord {
    F32 delay;
    F32 cameraTime;
    F32 cameraTimeLeft;
    U32 toucherKey;                     // 0x0C, CActor::saveKey, 0 for none
    S32 savedCameraMode;
    S32 protagonistsOn;
    unsigned enabled : 1;               // 0x18
    unsigned fired : 1;
    unsigned hasCamera : 1;
    unsigned occupied : 1;
    unsigned touchedNow : 1;
    unsigned checkpointOnce : 1;
};
SIZE_CHECK(TriggerBoxRecord, 0x1C);

extern "C" {
extern char gAttrReader[];              // reader of the level settings
extern Vec3f lbl_803D613C;              // zero
extern const char* lbl_8040509C[1];     // surface names for TriggerType::surface
extern char lbl_80344EA0[];             // vtable of PooledObject
extern char lbl_803736A8[];             // vtable of ObbObbPair

// Static local of ProtagonistOn with its guard.
extern Vec3f steppedOnNormal asm("lbl_803BF74C");
extern S32 steppedOnNormalIsSet asm("lbl_80405B94");

PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int groupMask) asm("PathManager__FindPath");
Vec3f* FindPoint(LoadContext* files, const char* name, int) asm("NamedPoint__FindByName");
Instance* FindInstance(LoadContext* files, const char* name, const char* kind, int searchActors) asm("LoadContext__FindInstanceByName");
float KnotDistance(Path* path, int knot) asm("SplinePath__GetSegmentStart");    // distance along the path
CActor* FindActorBySaveKey(U32 key) asm("CActorMgr__FindBySaveKey");
void SetCameraEye(GeneralCamera* camera, const Vec3f& eye) asm("GeneralCamera__SetEye");
void SetCameraLook(GeneralCamera* camera, const Vec3f& look) asm("GeneralCamera__SetLook");
int ShapesTouch(void* pair) asm("ObbObbPair__Test");
void RegisterHandler(CEventDispatcher* events, EventHandler& handler, int groups) asm("CEventDispatcher__Register");
void SendToHandler(CEventDispatcher* events, int id, const void* data, CActor* sender, EventHandler& to) asm("CEventDispatcher__Send");
void SendToActor(CEventDispatcher* events, int id, const void* data, CActor* sender, CActor* to) asm("CEventDispatcher__SendTo");
void SendToEveryone(CEventDispatcher* events, int id, const void* data, CActor* sender) asm("CEventDispatcher__SendToAll");

int CTriggerBox__GetKind(CTriggerBox* self);
int CTriggerBox__GetEnterEvent(CTriggerBox* self);
int CTriggerBox__GetLeaveEvent(CTriggerBox* self);
int CTriggerBox__GetActorType(CTriggerBox* self);
const void* CTriggerBox__GetEventData(CTriggerBox* self);
int CTriggerBox__GetSurface(CTriggerBox* self);
void CTriggerBox__CheckAvatars(CTriggerBox* self, int fire, int stopAtFirst);
void CTriggerBox__CheckActors(CTriggerBox* self, int fire, int stopAtFirst);
void CTriggerBox__CheckActor(CTriggerBox* self, CSimple* other);
void CTriggerBox__Touch(CTriggerBox* self, CActor* other, const Vec3f& normal, int force);
void CTriggerBox__Fire(CTriggerBox* self);
void CTriggerBox__SendEvent(CTriggerBox* self, int which);
int CTriggerBox__RecordSize(CTriggerBox* self);
}

// ObbObbPair with an inline destructor.
struct BoxPairBase {
    GP(MarkPool) pool;
    S32 link[3];
    GP(char) vtable;                    // 0x10
    BoxPairBase(MarkPool* p) : pool(p) {}
    ~BoxPairBase() { vtable = lbl_80344EA0; }
};
struct BoxPairShapes : BoxPairBase {
    S32 kind;                           // 0x14, CollisionPairKind
    GP(ObbShape) a;
    GP(ObbShape) b;
    BoxPairShapes(MarkPool* p, int k, ObbShape* x, ObbShape* y) : BoxPairBase(p) { kind = k; vtable = lbl_803736A8; a = x; b = y; }
};
struct BoxPair : BoxPairShapes {
    U32 done;                           // 0x20
    char unk_24[0x154];
    Vec3f points[48];                   // 0x178
    char unk_3B8[0x28];
    BoxPair(ObbShape* x, ObbShape* y) : BoxPairShapes(0, kPairObbObb, x, y) { done = 0; }
    int Test() { return ShapesTouch(this); }
};
SIZE_CHECK(BoxPair, sizeof(ObbObbPair));

template <class T> static inline ObbShape* BoxOf(T* actor) { return (ObbShape*)actor->ActorInterface_v14(); }
static inline bool IsInBox(const ObbShape* box, const Vec3f& point)
{
    Vec3f p = ObbShape::Rows(point - *box->pos, *box->rot);
    return box->box.Contains(p);
}
static inline int IsNull(const void* p) { return p == 0; }
static inline int IsFalse(int n) { return n == 0; }
static inline int HasFlags(CTriggerBox* self, U32 flags) { return (self->flags & flags) == flags; }
static inline Vec3f CenterOf(const CSimple* actor) { return actor->obbCenter; }
static inline int NumPlayers(CWorld* world) { return world->setup->numPlayers; }
static inline int KindOf(CTriggerBox* self) { return lbl_803A0E18[self->typeIndex].kind; }
static inline void SwitchCamera(CCameraMgr* mgr, int type) { if (mgr->stack.SetCurrent(type)) mgr->BlendFromHere(); }
static inline char* Setting(const char* key) { return Attr__ReadString(gAttrReader, key, key); }

// Takes an actor off the list of those inside. Always 0.
static inline int RemoveInside(CTriggerBox* self, CActor* actor)
{
    for (int i = 0; self->actorsInside[i]; i++) {
        if (self->actorsInside[i] == actor) {
            do {
                self->actorsInside[i] = self->actorsInside[i + 1];
                i++;
            } while (self->actorsInside[i]);
            return 0;
        }
    }
    return 0;
}

// Puts an actor on the list; 0 if it is there already. A full list takes no more, but the result is still 1.
static inline int AddInside(CTriggerBox* self, CActor* actor)
{
    int n;
    for (n = 0; self->actorsInside[n]; n++)
        if (self->actorsInside[n] == actor) return 0;
    if (n < kMaxActorsInside) {
        self->actorsInside[n] = actor;
        actor->deathEvents |= EVENT_TO_ACTORS;
    }
    return 1;
}

CTriggerBox::CTriggerBox() : CFloater(kClass_TriggerBox[0])
{
    enabled = 1;
    eventData = 0;
    toucher = 0;
    checkpointOnce = 0;
    flags = 0;
    actorsInside = 0;
}

CTriggerBox::~CTriggerBox()
{
    if (actorsInside) MemFree(actorsInside);
}

// A setting with the given text sets the flag, any other text clears it; without the setting nothing changes.
#define SET_FLAG_IF(key, text, flag)                    \
    {                                                   \
        char* s = Setting(key);                         \
        if (s) {                                        \
            if (strcasecmp(text, s) == 0) flags |= flag; \
            else flags &= ~flag;                        \
        }                                               \
    }
// The reverse.
#define CLEAR_FLAG_IF(key, text, flag)                  \
    {                                                   \
        char* s = Setting(key);                         \
        if (s) {                                        \
            if (strcasecmp(text, s) == 0) flags &= ~flag; \
            else flags |= flag;                         \
        }                                               \
    }
// Position of the named point or instance. If there is none, the box does without its camera.
#define READ_PLACE(typeKey, nameKey, place)                                 \
    {                                                                       \
        char* kind = Setting(typeKey);                                      \
        char* name = Setting(nameKey);                                      \
        if (kind && *kind && name && *name) {                               \
            if (strcasecmp(kind, "point") == 0) {                           \
                Vec3f* point = FindPoint(&gDataPath, name, 0);              \
                if (point) place = *point;                                  \
                else hasCamera = 0;                                         \
            } else if (strcasecmp(kind, "instance") == 0) {                 \
                Instance* instance = FindInstance(&gDataPath, name, 0, 0);  \
                if (instance) place = instance->mtx.Pos();                  \
                else hasCamera = 0;                                         \
            }                                                               \
        } else                                                              \
            hasCamera = 0;                                                  \
    }

static inline Flags Not(const Flags& layers) { Flags r(~layers.v); return r; }
static inline void SetCollisionLayers(CSimple* self, Flags layers)
{
    self->collisionLayers = layers.Only(kLayer1FBFFFFF.Plus(kLayer00400000));
}

// Setup from the settings trigger_info: the type gives the flags, which other settings change.
int CTriggerBox::Simple_v45()
{
    if (!CFloater::Simple_v45()) return 0;
    category |= kLayer00000004;
    enabled = 1;
    CSimple__UpdateCollisionMask(this);
    fired = 0;
    occupied = 0;
    activeLOD = 3;
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "trigger_info");
    typeIndex = -1;
    char* type = Attr__ReadString(gAttrReader, "trigger_type", "type");
    if (type) {
        for (int i = 0; strlen(lbl_803A0E18[i].name); i++) {
            if (strcasecmp(type, lbl_803A0E18[i].name) == 0) {
                typeIndex = i;
                break;
            }
        }
    }
    flags = lbl_803A0E18[typeIndex].flags;
    if (NumPlayers(gWorld) > 1 && (flags & kTriggerWatchesPlayers)) flags |= kTriggerWatchesActors;
    if (gWorld->setup->level == LEVEL_ST1D3 && strcmp(lbl_803A0E18[typeIndex].name, "pressure plate") == 0)
        flags |= kTriggerPressurePlate;
    int hidden = Attr__ReadInt(gAttrReader, "trigger_hidden", "hidden");
    if (hidden != kSettingMissing && hidden) Actor_v11(1);
    char* path = Setting("spline_path");
    splinePath = 0;
    if (path) {
        splinePath = FindPath(GetPathManager(), path, PathManager::kAllGroups);
        if (!splinePath) splinePath = GetPathManager()->circuit;
    }
    CLEAR_FLAG_IF("TRIGGER_ONLY_ONCE", "false", kTriggerOnce)
    if (KindOf(this) == kTriggerKindPlate) CLEAR_FLAG_IF("Disable_Env_Actors", "true", kTriggerEnvActor)
    if (KindOf(this) == kTriggerKindVolume) {
        CLEAR_FLAG_IF("ALLOW_TRIGGER_AVATAR", "false", kTriggerAvatar)
        CLEAR_FLAG_IF("ALLOW_ENV_AVATAR", "false", kTriggerEnvActor)
        CLEAR_FLAG_IF("SET_TRIGGER_DISABLED", "false", kTriggerStartsDisabled)
    }
    if (KindOf(this) == kTriggerKindParticle) {
        SET_FLAG_IF("ALLOW_TRIGGER_AVATAR", "true", kTriggerAvatar)
        SET_FLAG_IF("ALLOW_ENV_AVATAR", "true", kTriggerEnvActor)
        SET_FLAG_IF("TRIGGER_VOLUMETRIC", "true", kTriggerVolumetric)
        SET_FLAG_IF("TRIGGER_STEPPED_ON", "true", kTriggerSteppedOn)
        SET_FLAG_IF("TRIGGER_ONCE", "true", kTriggerOnce)
    }
    if (KindOf(this) == kTriggerKindCheckPoint) {
        char* once = Setting("Checkpoint_Trigger_Once");
        if (once && strcasecmp("true", once) == 0) checkpointOnce = 1;
    }
    char* camera = Setting("trigger_camera");
    if (camera && strcmp(camera, "True") == 0) {
        hasCamera = 1;
        READ_PLACE("trigger_camera_loc", "trigger_camera_loc_name", cameraLocation)
        READ_PLACE("trigger_camera_focus", "trigger_camera_focus_name", cameraFocus)
        cameraTime = Attr__ReadFloat(gAttrReader, "trigger_camera_time", "trigger_camera_time");
        if (cameraTime == 3.39e38f) cameraTime = 5.0f;      // the setting is missing
    } else {
        hasCamera = 0;
    }
    if (flags & kTriggerRemove) category |= kLayer02000000;
    if (flags & kTriggerListens) RegisterHandler(&gEvents, *this, EVENT_TO_ACTORS);
    if (flags & kTriggerVolumetric) {
        CProtagonist__DisableCollision(this);
        if (flags & kTriggerWatchesActors) {
            actorsInside = (CActor**)MemAlloc((kMaxActorsInside + 1) * sizeof(CActor*), 8);
            memset(actorsInside, 0, (kMaxActorsInside + 1) * sizeof(CActor*));
        }
    }
    if (CTriggerBox__GetSurface(this) != -1) CSimple__SetSurfaceTypeByName(this, lbl_8040509C[CTriggerBox__GetSurface(this)], 0);
    Flags layers = kLayer00400000;
    if (!(flags & kTriggerNoContacts)) {
        if (flags & kTriggerAvatar) layers |= kLayer04000000;
        if (flags & kTriggerEnvActor) layers |= kLayer01000000;
        if (flags & kTriggerMissile) layers |= kLayer00000001;
    }
    SetCollisionLayers(this, layers);
    int none = 0;       // set before the call
    CSimple__UpdateCollisionMask(this);
    unk_534 = none;
    if (flags & kTriggerStartsDisabled) {
        enabled = 0;
        CSimple__UpdateCollisionMask(this);
    }
    if (flags & kTriggerSteppedOn) category &= Not(kLayer00000004);
    delay = 0.0f;
    cameraTimeLeft = 0.0f;
    return 1;
}

extern "C" {

int CTriggerBox__GetKind(CTriggerBox* self) { return lbl_803A0E18[self->typeIndex].kind; }
int CTriggerBox__GetEnterEvent(CTriggerBox* self) { return lbl_803A0E18[self->typeIndex].enterEvent; }
int CTriggerBox__GetLeaveEvent(CTriggerBox* self) { return lbl_803A0E18[self->typeIndex].leaveEvent; }
int CTriggerBox__GetActorType(CTriggerBox* self) { return lbl_803A0E18[self->typeIndex].actorType; }

// Data of the events: the actor that fired the trigger, or the address of the data in the table.
const void* CTriggerBox__GetEventData(CTriggerBox* self)
{
    if (lbl_803A0E18[self->typeIndex].eventData == -1) return self->toucher;
    return &lbl_803A0E18[self->typeIndex].eventData;
}

int CTriggerBox__GetSurface(CTriggerBox* self) { return lbl_803A0E18[self->typeIndex].surface; }

// Lets the trigger fire again.
void CTriggerBox__Reset(CTriggerBox* self)
{
    self->fired = 0;
    if (self->flags & kTriggerVolumetric) self->occupied = 0;
}

static inline void SetOccupied(CTriggerBox* self, int occupied) { self->occupied = occupied; }
static inline void SetTouched(CTriggerBox* self, int touched) { self->touchedNow = touched; }
static inline int IsBehind(const Vec3f& a, const Vec3f& b) { return Y(Cross(a, b)) <= 0.0f; }

// Tests the avatars. With a list only those that have just come in count. fire: they fire the trigger;
// stopAtFirst: sets touchedNow at the first one and stops.
void CTriggerBox__CheckAvatars(CTriggerBox* self, int fire, int stopAtFirst)
{
    if (!self->enabled) return;
    for (int i = 0; i < NumPlayers(gWorld); i++) {
        CAvatar* avatar = gWorld->GetPlayer(i);
        if (IsNull(avatar)) break;
        int inside = 0;
        if (HasFlags(self, kTriggerBehindPath)) {
            // In the water and on one side of the path, looked at from above.
            S32 inWater;
            avatar->inWater->Get(&inWater);
            if (IsFalse(inWater)) {
                inside = 0;
            } else {
                Vec3f from, to;
                Vec3f pos = avatar->Pos();
                int count = ((SplinePath*)self->splinePath)->pointCount;
                if (count > 0) {
                    float best;
                    int nearest;
                    for (int j = 0; j < count; j++) {
                        Vec3f knot, previous;
                        knot = ((SplinePath*)self->splinePath)->points[j];
                        if (j > 0) {
                            previous = ((SplinePath*)self->splinePath)->points[j - 1];
                            SetY(previous, 0.1f);
                            SetY(knot, 0.1f);
                        }
                        knot = knot - pos;
                        if (j == 0) {
                            nearest = 0;
                            best = LenSqXZ(knot);
                        } else {
                            float d = LenSqXZ(knot);
                            if (d < best) {
                                best = d;
                                nearest = j;
                            }
                        }
                    }
                    best = KnotDistance(self->splinePath, nearest) + 0.1f;
                    from = ((SplinePath*)self->splinePath)->points[nearest];
                    to = self->splinePath->EvaluateAtDistance(best);
                    SetY(from, 0.1f);
                    SetY(to, 0.1f);
                    SetY(pos, 0.1f);
                    Vec3f a = from - pos, b = to - pos;
                    inside = IsBehind(a, b);
                }
            }
        } else if (self->flags & kTriggerInsideBox) {
            inside = IsInBox(BoxOf(self), avatar->Pos());
        } else {
            ObbShape* box = BoxOf(self);
            BoxPair pair(box, BoxOf(avatar));
            BoxPair* p = &pair;     // a direct call gives other code
            inside = p->Test();
        }
        if (!IsNull(self->actorsInside)) {
            // Not zero from here on if the actor has just come in.
            if (!inside) {
                if (self->actorsInside[0] && (self->actorsInside[0] == avatar || self->actorsInside[1])) inside = RemoveInside(self, avatar);
            } else {
                inside = AddInside(self, avatar);
            }
        }
        if (inside) {
            if (fire) {
                CTriggerBox__Touch(self, avatar, lbl_803D613C, 0);
                SetOccupied(self, 1);
            }
            if (stopAtFirst) {
                SetTouched(self, 1);
                return;
            }
        }
    }
}

// The same for the other actors: those of the wanted type that are awake and can move, by the center of their box.
void CTriggerBox__CheckActors(CTriggerBox* self, int fire, int stopAtFirst)
{
    if (!self->enabled) return;
    int wanted = CTriggerBox__GetActorType(self);
    ActorListNode* node = gActorMgr->protagonists.head;
    while (node) {
        CSimple* actor = (CSimple*)node->actor;
        node = gActorMgr->protagonists.Next(node);
        if (!IsType(actor, kClass_Simple)) continue;
        if (actor->Simple_v54()) continue;
        if (!actor->envActive) continue;
        if (wanted != -1 && actor->actorType != wanted) continue;
        {
            float reach = self->ts->radius + actor->ts->radius;
            Vec3f d = self->Pos() - actor->Pos();
            if (LenSq(d) > reach * reach) continue;
        }
        ObbShape* box = BoxOf(self);
        int inside = IsInBox(box, CenterOf(actor));
        if (self->actorsInside) {
            // Not zero from here on if the actor has just come in.
            if (!inside) {
                if (self->actorsInside[0] && (self->actorsInside[0] == actor || self->actorsInside[1])) inside = RemoveInside(self, actor);
            } else {
                inside = AddInside(self, actor);
            }
        }
        if (inside) {
            if (fire) {
                CTriggerBox__Touch(self, actor, lbl_803D613C, 0);
                self->occupied = 1;
            }
            if (stopAtFirst) {
                self->touchedNow = 1;
                return;
            }
        }
    }
}

// Tests one actor, which fires the trigger if it is inside, whatever its class. With a list only if it has just come in.
void CTriggerBox__CheckActor(CTriggerBox* self, CSimple* other)
{
    int inside = 0;
    if (self->flags & kTriggerInsideBox) {
        inside = IsInBox(BoxOf(self), other->Pos());
    } else {
        ObbShape* box = BoxOf(self);
        BoxPair pair(box, BoxOf(other));
        BoxPair* p = &pair;     // a direct call gives other code
        inside = p->Test();
    }
    if (self->actorsInside) {
        // Not zero from here on if the actor has just come in.
        if (!inside) {
            if (self->actorsInside[0] && (self->actorsInside[0] == other || self->actorsInside[1])) inside = RemoveInside(self, other);
        } else {
            inside = AddInside(self, other);
        }
    }
    if (inside) {
        CTriggerBox__Touch(self, other, lbl_803D613C, 1);
        self->occupied = 1;
    }
}

static inline int WantsType(CTriggerBox* self, int type) { return type == CTriggerBox__GetActorType(self); }

// Something touches the box. Fires the trigger if the actor is of a class that may do it, or always with force. A box
// with a camera shows its place first and sends the event a second later.
void CTriggerBox__Touch(CTriggerBox* self, CActor* other, const Vec3f& normal, int force)
{
    if (self->eventData) lbl_803A0E18[self->typeIndex].eventData = self->eventData;
    int ok = force;
    if ((self->flags & kTriggerAvatar) && IsType(other, kClass_Avatar)) ok = 1;
    if ((self->flags & kTriggerEnvActor) && IsType(other, kClass_Simple)) {
        if (CTriggerBox__GetActorType(self) == -1 || WantsType(self, ((CSimple*)other)->actorType)) ok = 1;
    }
    if ((self->flags & kTriggerMissile) && IsType(other, kClass_Missile)) {
        if (CTriggerBox__GetActorType(self) == -1 || WantsType(self, ((CMissile*)other)->weapon->def->type)) ok = 1;
    }
    if (!ok) return;
    if ((self->flags & kTriggerOnce) && self->fired) return;
    if (self->checkpointOnce && self->fired) return;
    if ((self->flags & kTriggerSteppedOn) && normal.y > -0.9f) return;
    if (self->delay > 0.0f) return;
    self->fired = 1;
    self->toucher = other;
    if (self->hasCamera) {
        self->savedCameraMode = gCameraMgr->stack.CurrentId();
        CCameraMgr__SetBlendTime(gCameraMgr, 1.0f);
        SwitchCamera(gCameraMgr, kGeneralCam);
        GeneralCamera* camera = (GeneralCamera*)gCameraMgr->stack.cur;
        SetCameraEye(camera, self->cameraLocation);
        SetCameraLook(camera, self->cameraFocus);
        CWorld__SetPlayerControl(gWorld, 0);
        self->delay = 1.0f;
        if (self->flags & kTriggerSendToToucher) {
            int id = CTriggerBox__GetEnterEvent(self);
            SendToActor(&gEvents, id, CTriggerBox__GetEventData(self), self, other);
        }
    } else {
        CTriggerBox__Fire(self);
    }
}

// Sends the event of a trigger that has fired; one that is not needed any more goes away.
void CTriggerBox__Fire(CTriggerBox* self)
{
    CTriggerBox__SendEvent(self, kEnterEvent);
    if ((self->flags & kTriggerRemove) && !self->hasCamera) CActor__MarkForDeath(self, 0.0f);
    self->toucher = 0;
}

// Sends one of the two events (TriggerEvent) of the trigger to those that the flags name.
void CTriggerBox__SendEvent(CTriggerBox* self, int which)
{
    if (!(self->flags & (kTriggerSendToAll | kTriggerSend | kTriggerSendToToucher))) return;
    int id;
    switch (which) {
    case kEnterEvent: id = CTriggerBox__GetEnterEvent(self); break;
    case kLeaveEvent: id = CTriggerBox__GetLeaveEvent(self); break;
    default: id = 0; break;
    }
    if (!id) return;
    if (self->flags & kTriggerSend) SendToHandler(&gEvents, id, CTriggerBox__GetEventData(self), self->toucher, *self);
    else if (self->flags & kTriggerSendToToucher) SendToActor(&gEvents, id, CTriggerBox__GetEventData(self), self, self->toucher);
    if (self->flags & kTriggerSendToAll) SendToEveryone(&gEvents, id, CTriggerBox__GetEventData(self), self);
}

}

// With kTriggerPressurePlate only those that may fire the box count.
static inline int CanPress(CTriggerBox* self, U32 flags, CActor* who)
{
    int ok = 0;
    if (flags & kTriggerAvatar) ok = IsType(who, kClass_Avatar);
    if (flags & kTriggerEnvActor) {
        if (IsType(who, kClass_Simple)) {
            if (CTriggerBox__GetActorType(self) == -1 || WantsType(self, ((CSimple*)who)->actorType)) ok = 1;
        }
    }
    return ok;
}

// The first one that gets onto the box fires the trigger.
void CTriggerBox::ProtagonistOn(CActor* who)
{
    if (flags & kTriggerPressurePlate) {
        if (!CanPress(this, flags, who)) return;
    }
    if (++unk_534 == 1) {
        if (!steppedOnNormalIsSet) {
            steppedOnNormal.Set(0.0f, -1.0f, 0.0f);
            steppedOnNormalIsSet = 1;
        }
        CTriggerBox__Touch(this, who, steppedOnNormal, 0);
    }
    CSimple::ProtagonistOn(who);
}

// When the last one gets off, the box sends itself the event for leaving.
void CTriggerBox::ProtagonistOff(CActor* who)
{
    if (flags & kTriggerPressurePlate) {
        if (!CanPress(this, flags, who)) return;
    }
    if (--unk_534 <= 0) {
        if ((flags & kTriggerSteppedOn) && CTriggerBox__GetLeaveEvent(this)) SendToHandler(&gEvents, CTriggerBox__GetLeaveEvent(this), 0, who, *this);
        unk_534 = 0;
    }
    CSimple::ProtagonistOff(who);
}

static inline void SetAwake(CTriggerBox* self, int awake)
{
    if (!self->envActiveLocked) {
        self->envActive = awake;
        CSimple__UpdateCollisionMask(self);
    }
}

// Stays awake while a time runs or somebody is inside.
void CTriggerBox::Simple_v50()
{
    if (cameraTimeLeft > 0.0f || delay > 0.0f) SetAwake(this, 1);
    else if ((flags & kTriggerVolumetric) && occupied) SetAwake(this, 1);
    else if (flags & kTriggerAlwaysAwake) SetAwake(this, 1);
    else CSimple::Simple_v50();
}

// Bounds of an instance on the ground plane.
struct InstanceRect : RectXZ {
    InstanceRect(const Instance* instance)
    {
        minX = instance->box.lo.x;
        minZ = instance->box.lo.z;
        maxX = instance->box.hi.x;
        maxZ = instance->box.hi.z;
    }
};

// Draws the box.
void CTriggerBox::Actor_v19(const F32* rect)
{
    InstanceRect bounds(ts);
    if (((const RectXZ*)rect)->Overlaps(&bounds)) OrientedBox__DebugDraw(BoxOf(this), 4);
}

// Counts down the times and, for a box that watches its volume, looks who is inside. The event for leaving is sent
// when nobody is left.
void CTriggerBox::Actor_v14()
{
    CSimple::Actor_v14();
    if (!envActive) return;
    if (cameraTimeLeft > 0.0f) {
        cameraTimeLeft -= gTime.dt;
        if (cameraTimeLeft <= 0.0f) {
            cameraTimeLeft = 0.0f;
            CCameraMgr__SetBlendTime(gCameraMgr, 1.0f);
            if (savedCameraMode == kFollowCam) FollowCamera__Reset(CameraList__Find(&gCameraMgr->stack, kFollowCam));
            SwitchCamera(gCameraMgr, savedCameraMode);
            CWorld__SetPlayerControl(gWorld, 1);
            if (flags & kTriggerRemove) CActor__MarkForDeath(this, 0.0f);
        }
    }
    if (delay > 0.0f) {
        delay -= gTime.dt;
        if (delay <= 0.0f) {
            CTriggerBox__Fire(this);
            delay = 0.0f;
            if (hasCamera) cameraTimeLeft = cameraTime;
        }
    }
    if (flags & kTriggerVolumetric) {
        if (!(flags & kTriggerWatchesActors)) {
            touchedNow = 0;
            if (flags & kTriggerAvatar) CTriggerBox__CheckAvatars(this, occupied == 0, 1);
            if (!touchedNow && (flags & kTriggerEnvActor)) CTriggerBox__CheckActors(this, occupied == 0, 1);
            if (occupied && !touchedNow) {
                CTriggerBox__SendEvent(this, kLeaveEvent);
                occupied = 0;
            }
        } else {
            if (flags & kTriggerAvatar) CTriggerBox__CheckAvatars(this, 1, 0);
            if (flags & kTriggerEnvActor) CTriggerBox__CheckActors(this, 1, 0);
            if (occupied && !actorsInside[0]) {
                CTriggerBox__SendEvent(this, kLeaveEvent);
                occupied = 0;
            }
        }
    }
}

// Every protagonist passes through, except that a plate is solid.
int CTriggerBox::Protagonist_v30(CActor* other, Contact* contact, U32* mine, U32* theirs)
{
    if (enabled && IsType(other, kClass_Protagonist) && CTriggerBox__GetKind(this) != kTriggerKindPlate) return 1;
    return 0;
}

void CTriggerBox::Protagonist_v33(CActor* other, Contact* contact)
{
    if (enabled && IsType(other, kClass_Protagonist)) {
        PORT_TEMP0(Vec3f, point);
        PORT_TEMP0(Vec3f, normal);
        if (Contact__GetPlane(contact, &point, &normal)) CTriggerBox__Touch(this, other, normal, 0);
    }
}

static inline bool IsCarried(CSimple* self)
{
    bool carried = true;
    if (!self->carrier) carried = false;
    return carried;
}

int CTriggerBox::Simple_v55()
{
    if (collisionParticipating != -1) return collisionParticipating;
    if (!envActive) return 0;
    if (!enabled) return 0;
    if (IsCarried(this)) return 0;
    return 5;
}

// Written into the switch directly, the cast gives other code.
static inline unsigned EventNumber(int id) { return (U16)id; }

// A box that keeps a list of the actors inside hears of those that come, go or are removed.
void CTriggerBox::HandleEvent(int id, void* data, CActor* sender)
{
    switch (EventNumber(id)) {
    case EVENT_ACTOR_REMOVED:
    case EVENT_LEAVE_TRIGGER:
        if ((flags & kTriggerKeepsList) == kTriggerKeepsList) {
            if (actorsInside && actorsInside[0] && (actorsInside[0] == sender || actorsInside[1])) RemoveInside(this, sender);
        }
        break;
    case EVENT_CHECK_TRIGGER:
        if ((flags & kTriggerKeepsList) == kTriggerKeepsList) CTriggerBox__CheckActor(this, (CSimple*)sender);
        break;
    }
    CSimple::HandleEvent(id, data, sender);
}

const char* CTriggerBox::GetTypeName() { return "TriggerBox"; }

// Size of the TriggerBoxRecord in a saved game, rounded up.
extern "C" int CTriggerBox__RecordSize(CTriggerBox* self) { return 32; }

int CTriggerBox::Actor_v22() { return CTriggerBox__RecordSize(this) + CFloater::Actor_v22(); }

int CTriggerBox::Actor_v23(void* record, int save)
{
    TriggerBoxRecord* r = (TriggerBoxRecord*)record;
    if (save) {
        r->delay = delay;
        r->cameraTime = cameraTime;
        r->cameraTimeLeft = cameraTimeLeft;
        r->toucherKey = 0;
        r->savedCameraMode = savedCameraMode;
        r->protagonistsOn = unk_534;
        r->enabled = enabled;
        r->fired = fired;
        r->hasCamera = hasCamera;
        r->occupied = occupied;
        r->touchedNow = touchedNow;
        r->checkpointOnce = checkpointOnce;
        if (toucher) r->toucherKey = toucher->saveKey;
    } else {
        delay = r->delay;
        cameraTime = r->cameraTime;
        cameraTimeLeft = r->cameraTimeLeft;
        savedCameraMode = r->savedCameraMode;
        unk_534 = r->protagonistsOn;
        enabled = r->enabled;
        fired = r->fired;
        hasCamera = r->hasCamera;
        occupied = r->occupied;
        touchedNow = r->touchedNow;
        checkpointOnce = r->checkpointOnce;
        if (r->toucherKey) toucher = FindActorBySaveKey(r->toucherKey);
    }
    CFloater::Actor_v23((char*)record + CTriggerBox__RecordSize(this), save);
    return CTriggerBox::Actor_v22();
}
