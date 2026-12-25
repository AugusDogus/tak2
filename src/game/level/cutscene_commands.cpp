// Commands of a cutscene script: one record for each actor, camera, light or effect that takes part. How a record is set up,
// read from the script and released.
#define OWNS_80033B20
#include "game/functions.h"
#include "math/geom.h"
#include "math/quat.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/script.h"
#include "game/simple.h"

// CutsceneCommand::type; the comments are the keywords of the script (table lbl_80373EF4).
enum CutsceneCommandType {
    kCutsceneFile = 1,              // file
    kCutsceneActor = 2,             // MainCharacter, EnvironmentalActor
    kCutsceneInstance = 3,          // no keyword
    kCutsceneCamera = 4,            // Camera
    kCutsceneEmitter = 5,           // ParticleEmitter
    kCutsceneParticles = 6,         // ParticleEffect
    kCutsceneLight = 7,             // light
    kCutsceneDistortion = 8,        // distortion
    kCutsceneMotionBlur = 9,        // MotionBlur
    kCutsceneSound = 10,            // sound
    kCutsceneDummyParent = 11,      // DummyParent
    kCutsceneTrigger = 12,          // Trigger
    kCutsceneFade = 13,             // FadeDuringCutScene
    kCutsceneActorLink = 14         // ActorLink
};

// Kinds of the script tokens, with the names of the table lbl_80373BB4.
enum CutsceneToken {
    kTokenType = 0,
    kTokenName = 0xD,
    kTokenIndex = 0x13,
    kTokenParent = 0x14,
    kTokenCurveCount = 0x15,
    kTokenLightType = 0x24
};

// CutsceneCommand::flags
enum {
    kCommandQuaternion = 0x8,       // rot is a quaternion, otherwise three angles in radians
    kCommandOwnsActor = 0x10,       // the script created the actor
    kCommandWasStationary = 0x20,   // state of the actor before the cutscene
    kCommandWasProtagonist = 0x40,
    kCommandWasEnvActive = 0x80,
    kCommandPooled = 0x100,         // one of CutscenePlayer::free
    kCommandFree = 0x200,           // not in use
    kCommandPointLight = 0x2000,
    kCommandRestorePose = 0x4000,   // restore_to_base_pose
    kCommandRestoreStart = 0x10000, // restore_to_start_pos
    kCommandShowThwark = 0x400000,
    kCommandShowBolas = 0x800000,
    kCommandShowDreamshaker = 0x1000000,
    kCommandAtPlayer = 0x8000000,   // positions are relative to the player
    kCommandHasPos = 0x40000000,    // the script gave a position
    kCommandHasRot = 0x80000000     // the script gave a rotation
};

// CutscenePlayer::flags
enum {
    kCutsceneAtPlayerPos = 0x400000,    // moved so that the avatar starts at playerPos
    kCutsceneAtPlayerYaw = 0x800000,    // turned so that the avatar starts with playerYaw
    kCutscenePlayAtPlayer = 0x8000000
};

// Low half of the id of the event an actor gets when a cutscene lets go of it.
enum { EVENT_CUTSCENE_RELEASED = 0x095 };

// What a track animates.
enum CutsceneChannel {
    kChannelPosX = 1,
    kChannelPosY = 2,
    kChannelPosZ = 3,
    kChannelRotX = 4,
    kChannelRotY = 5,
    kChannelRotZ = 6,
    kChannelRotW = 7,
    kChannelFocalLength = 12
};

// A value of a command that follows a curve.
struct CutsceneTrack {
    S32 channel;                    // CutsceneChannel
    KeyCurveReader reader;          // 0x04

    ~CutsceneTrack() {}
};
SIZE_CHECK(CutsceneTrack, 0x3C);

// Wave of the screen distortion.
struct DistortionWave {
    enum Kind { kNone = 0, kSine = 1, kCosine = 2, kNoise = 3, kTable = 4, kSmoothTable = 5 };

    S32 kind;
    F32 frequency;
    F32 amplitude;
    GP(F32) table;                  // for the last two kinds
    F32 tableMax;

    DistortionWave(int kind, float frequency, float amplitude) {
        table = 0;
        DistortionWave__Init(this, kind, frequency, amplitude);
    }
};
SIZE_CHECK(DistortionWave, 0x14);

struct CutsceneCommand {
    S32 unk_00;
    GP(CutsceneCommand) next;       // 0x04
    GP(CutscenePlayer) player;      // 0x08
    S32 id;                         // 0x0C, -1 for none
    S32 parentId;                   // 0x10, -1 for none
    GP(CutsceneCommand) parent;     // 0x14
    S32 type;                       // 0x18, CutsceneCommandType
    GP(const char) typeName;        // 0x1C
    GP(const char) text;            // 0x20, next token of the script
    GP(const char) textEnd;         // 0x24
    GP(CActor) actor;               // 0x28
    GP(Instance) instance;          // 0x2C, of a kCutsceneInstance
    GP(PathCamera) pathCamera;      // 0x30
    GP(GeneralCamera) generalCamera; // 0x34
    GP(FollowCamera) followCamera;  // 0x38
    S32 emitter;                    // 0x3C, id of an Emitter, or the light of a kCutsceneLight
    GP(DistortionWave) waves[2];    // 0x40, of a kCutsceneDistortion
    char unk_48[8];
    GP(CutsceneCommand) linkChild;  // 0x50, of a kCutsceneActorLink
    GP(CutsceneCommand) linkParent; // 0x54, the command whose bone this one follows
    U8 linkBone;                    // 0x58, 0xFF for none
    Vec3f linkOffset;               // 0x5C
    Vec3f pos;                      // 0x68
    Quat rot;                       // 0x74, see kCommandQuaternion
    Vec3f scale;                    // 0x84, x is the strength of a distortion or motion blur
    Vec3f startPos;                 // 0x90
    Quat startRot;                  // 0x9C
    Vec3f startAngles;              // 0xAC, radians
    F32 alpha;                      // 0xB8
    F32 focalLength;                // 0xBC
    F32 verticalAperture;           // 0xC0
    F32 horizontalAperture;         // 0xC4
    Vec3f color;                    // 0xC8
    Mtx44 world;                    // 0xD4
    F32 nextTime;                   // 0x114, of the next event, kNever after the last one
    S32 oldLightSource;             // 0x118, of the actor
    Vec4f oldFadeColor;             // 0x11C, of the scene, for kCutsceneFade
    S32 oldFadeMode;                // 0x12C
    U32 flags;                      // 0x130
    char tokenName[100];            // 0x134
    S32 tokenKind;                  // 0x198
    S32 tokenValueType;             // 0x19C, 0 int, 1 float, 2 string
    S32 tokenInt;                   // 0x1A0
    F32 tokenFloat;                 // 0x1A4
    char tokenString[100];          // 0x1A8
    S32 eventType;                  // 0x20C
    S32 radiusOverridden;           // 0x210
    GP(CutsceneTrack) tracks;       // 0x214
    S32 maxTracks;                  // 0x218
    S32 numTracks;                  // 0x21C
};
SIZE_CHECK(CutsceneCommand, 0x220);
OFFSET_CHECK(CutsceneCommand, linkOffset, 0x5C);
OFFSET_CHECK(CutsceneCommand, startPos, 0x90);
OFFSET_CHECK(CutsceneCommand, nextTime, 0x114);
OFFSET_CHECK(CutsceneCommand, tokenKind, 0x198);
OFFSET_CHECK(CutsceneCommand, tracks, 0x214);

struct CutsceneKeyword {
    GP(const char) name;
    S32 type;                       // CutsceneCommandType
};

#define kNever 3.39e38f

extern "C" {
extern F32 lbl_80406F8C;                    // 180 / pi
extern CutsceneKeyword lbl_80373EF4[];
extern S32 lbl_80404E6C;                    // number of keywords
extern S32 lbl_80404E74;                    // animation table of the running cutscene
extern ts_Actor lbl_803C5544;               // the Tak of the loading screen
extern char lbl_803E0370[];                 // motion blur and shake of the picture

int KillEmitter(int id) asm("ParticleEmitter__Kill");
int DeactivateEmitter(int id) asm("Emitter__Deactivate");
int SpawnParticles(const char* name, const Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");
void SetEmitterMatrix(const Mtx44* m) asm("ParticleMgr__SetNextEmitterMatrix");  // for the emitters created next
void SendEvent(CEventDispatcher* to, int id, void* data, CActor* sender, CActor* receiver) asm("CEventDispatcher__SendTo");
float tanf(float);

// The readers of the script. Those that return an int return 0 on an error.
int ReadTokenOf(CutsceneCommand* self, int kindA, int kindB, int kindC) asm("CutsceneCommand__ExpectToken");    // one of three kinds, -1 for none
int ReadEventType(CutsceneCommand* self) asm("CutsceneCommand__ReadEventType");
int ReadNextTime(CutsceneCommand* self) asm("CutsceneCommand__ReadNextTime");
int ReadRotationType(CutsceneCommand* self) asm("CutsceneCommand__ReadRotationType");
int ReadPos(CutsceneCommand* self) asm("CutsceneCommand__ReadPosition");
int ReadRot(CutsceneCommand* self) asm("CutsceneCommand__ReadRotation");
int ReadColor(CutsceneCommand* self) asm("CutsceneCommand__ReadColor");
CActor* ReadActor(CutsceneCommand* self) asm("CutsceneCommand__AcquireActor");
void SetRotFromAngles(CutsceneCommand* self, const Vec3f* angles) asm("CutsceneCommand__SetRotation");

void CutsceneCommand__Reset(CutsceneCommand* self, int full);
int CutsceneCommand__ReadActor(CutsceneCommand* self);
int CutsceneCommand__ReadInstance(CutsceneCommand* self);
int CutsceneCommand__ReadCamera(CutsceneCommand* self);
int CutsceneCommand__ReadEmitter(CutsceneCommand* self);
int CutsceneCommand__ReadParticleEffect(CutsceneCommand* self);
int CutsceneCommand__ReadLight(CutsceneCommand* self);
int CutsceneCommand__ReadDistortion(CutsceneCommand* self);
int CutsceneCommand__ReadMotionBlur(CutsceneCommand* self);
}

static inline int ReadToken(CutsceneCommand* self, int kind) { return ReadTokenOf(self, kind, -1, -1); }

static inline float Pitch(const Vec3f& dir) { return Atan2(-dir.y, LenXZ(dir)); }

// Moves and turns the whole cutscene.
static inline Mtx44& World(CutscenePlayer* player) { return OFF(Mtx44, player, 0xBC); }

// Reads the vector before it writes the matrix.
static inline void SetTranslation(Mtx44& m, const Vec3f& v)
{
    float x = v.x, y = v.y, z = v.z;
    m.SetPos(x, y, z);
}

static inline void SetEnvActive(CSimple* simple, int active)
{
    if (!simple->envActiveLocked) {
        simple->envActive = active;
        CSimple__UpdateCollisionMask(simple);
    }
}

extern "C" {

// Constructor
CutsceneCommand* CutsceneCommand__ctor(CutsceneCommand* self)
{
    CutsceneCommand__Reset(self, 1);
    return self;
}

// Destructor
void CutsceneCommand__dtor(CutsceneCommand* self, int flags)
{
    CutsceneTrack* tracks = self->tracks;
    if (tracks) {
        int n = self->maxTracks;
        for (int i = 0; i < n; i++) tracks[i].~CutsceneTrack();
        MemFree(tracks);
        self->tracks = 0;
    }
    if (flags & 1) delete self;
}

// Makes the record empty. A pooled one keeps its tracks unless full is set.
void CutsceneCommand__Reset(CutsceneCommand* self, int full)
{
    self->text = 0;
    self->next = 0;
    self->type = 0;
    self->id = -1;
    self->parent = 0;
    self->typeName = 0;
    self->maxTracks = 0;
    self->radiusOverridden = 0;
    self->parentId = -1;
    self->linkChild = 0;
    self->linkParent = 0;
    self->linkBone = 0xFF;
    self->nextTime = kNever;
    self->linkOffset.Zero();
    if (full || !(self->flags & kCommandPooled)) {
        self->tracks = 0;
        self->flags = 0;
    } else {
        self->flags &= kCommandPooled | kCommandFree;
    }
}

// Makes the record one of the pool, with room for 20 tracks.
void CutsceneCommand__InitPooled(CutsceneCommand* self)
{
    self->flags |= kCommandPooled | kCommandFree;
    self->tracks = (CutsceneTrack*)MemAlloc(20 * sizeof(CutsceneTrack), 8);
}

// Ends the command: gives up what it holds. An actor that the script created is deleted, any other gets back the state it
// had before; if the script moved it, it goes to its start or stays where the cutscene has put it.
void CutsceneCommand__Release(CutsceneCommand* self)
{
    switch (self->type) {
    case kCutsceneEmitter:
        if (self->emitter) KillEmitter(self->emitter);
        break;
    case kCutsceneDistortion:
        ScreenRipples__Stop();
        self->waves[0] = 0;
        self->waves[1] = 0;
        break;
    case kCutsceneMotionBlur:
        DisplayShake__Reset(lbl_803E0370);
        break;
    case kCutsceneFade: {
        Vec4f color = self->oldFadeColor;
        Scene__SetFadeColor(SceneMgr__FindSceneByType(kSceneScreen), &color, self->oldFadeMode);
        break;
    }
    case kCutsceneActor: {
        CActor* actor = self->actor;
        if (!actor) break;
        if (IsType(actor, kClass_Avatar)) {
            CAvatar* avatar = (CAvatar*)actor;
            ((AvatarMode_36B3A0*)(AvatarMode*)avatar->modes[AVATAR_MODE_1])->active = 0;
            if (self->flags & kCommandShowThwark) CActor__ShowBone((char*)avatar, avatar->thwarkBone, 0);
            if (self->flags & kCommandShowBolas) CActor__ShowBone((char*)avatar, avatar->bolasBone, 0);
            if (self->flags & kCommandShowDreamshaker) CActor__ShowBone((char*)avatar, avatar->dreamshakerBone, 0);
        }
        U32 flags = self->flags;
        if (flags & kCommandOwnsActor) {
            delete self->actor;
            self->actor = 0;
            break;
        }
        if (flags & (kCommandHasPos | kCommandHasRot)) {
            if (IsType(self->actor, kClass_Avatar)) {
                if (flags & kCommandRestoreStart) {
                    CAvatar__PlaceAt(self->actor, &self->startPos, self->startAngles.y);
                } else {
                    Vec3f dir = self->actor->ts->mtx.Fwd();
                    float yaw = Yaw(dir);
                    Vec3f pos = self->actor->ts->mtx.Pos();
                    CAvatar__PlaceAt(self->actor, &pos, yaw);
                }
            } else if (flags & kCommandRestoreStart) {
                self->actor->pos = self->startPos;
                CSimple__SetAngles((char*)self->actor, &self->startAngles.x);
            } else {
                Vec3f v = self->actor->ts->mtx.Pos();
                self->actor->pos = v;
                self->actor->ts->mtx.GetRot(self->actor->rot);
                Matrix3__ToEulerAngles(&self->actor->rot, &v);
                CSimple__SetAngles((char*)self->actor, &v.x);
            }
        }
        self->actor->Actor_v11(0);
        Instance__SelectAnimationSlot(self->actor->ts, 0);
        Instance__ClearAnimationSlot((char*)(ts_Actor*)self->actor->ts, 1);
        CActor__StopAnimationById(self->actor, -1, 0);
        if (self->actor->ts->skeleton) {
            Bone__ResetTransform(CActor__GetBoneById(self->actor, 0));
            if (IsType(self->actor, kClass_Avatar)) {
                void* bone = CActor__GetBoneByName(self->actor, "main");
                if (bone) Bone__ResetTransform(bone);
            }
        }
        if ((self->flags & kCommandRestorePose) && self->actor->ts->skeleton) Bone__ResetHierarchyAndUpdate(CActor__GetBoneById(self->actor, 0));
        Instance__SetScriptPaused(self->actor->ts, 0, -1);
        SendEvent(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_CUTSCENE_RELEASED, 0, 0, self->actor);
        if (self->flags & kCommandWasProtagonist) CProtagonist__EnableCollision(self->actor);
        CSimple* simple = (CSimple*)(CActor*)self->actor;
        if (IsType(simple, kClass_Simple)) {
            simple->envActiveLocked = 0;
            SetEnvActive((CSimple*)(CActor*)self->actor, (self->flags >> 7) & 1);
            if (IsType(self->actor, kClass_Floater)) CFloater__SetStationary(self->actor, (self->flags >> 5) & 1);
            CMover* mover = (CMover*)(CActor*)self->actor;
            if (IsType(mover, kClass_Mover)) {
                mover->onGround = 0;
                mover->ts->scriptFlags &= ~0x10000000;
            }
        }
        CActor__SetLightSource(self->actor, self->oldLightSource);
        if (self->actor->chains) BoneChainSet__ResetAll(self->actor->chains);
        break;
    }
    }
}

// Reads the command at text: the keyword, its number, the number of its parent, the number of curves, and what the type
// needs. Returns 0 on an error.
int CutsceneCommand__Read(CutsceneCommand* self, const char* text, const char* textEnd, CutsceneCommand* next, CutscenePlayer* player, int)
{
    self->text = text;
    self->textEnd = textEnd;
    self->next = next;
    self->player = player;
    self->pos.Zero();
    self->rot.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    if (!ReadToken(self, kTokenType)) return 0;
    int i;
    for (i = 0; i < lbl_80404E6C; i++)
        if (!strcasecmp(lbl_80373EF4[i].name, self->tokenString)) break;
    if (i == lbl_80404E6C) return 0;
    const char* name = lbl_80373EF4[i].name;
    int type = lbl_80373EF4[i].type;
    self->typeName = name;
    self->type = type;
    if (type == kCutsceneFile) return 1;
    if (!ReadToken(self, kTokenIndex)) return 0;
    self->id = self->tokenInt;
    if (!ReadToken(self, kTokenParent)) return 0;
    self->parentId = self->tokenInt;
    if (!ReadToken(self, kTokenCurveCount)) return 0;
    int n = self->tokenInt;
    self->maxTracks = n;
    if (n > 0 && !self->tracks) self->tracks = (CutsceneTrack*)MemAlloc(n * sizeof(CutsceneTrack), 8);
    self->numTracks = 0;
    switch (self->type) {
    case kCutsceneActor: if (!CutsceneCommand__ReadActor(self)) return 0; break;
    case kCutsceneInstance: if (!CutsceneCommand__ReadInstance(self)) return 0; break;
    case kCutsceneCamera: if (!CutsceneCommand__ReadCamera(self)) return 0; break;
    case kCutsceneEmitter: if (!CutsceneCommand__ReadEmitter(self)) return 0; break;
    case kCutsceneParticles: if (!CutsceneCommand__ReadParticleEffect(self)) return 0; break;
    case kCutsceneLight: if (!CutsceneCommand__ReadLight(self)) return 0; break;
    case kCutsceneDistortion: if (!CutsceneCommand__ReadDistortion(self)) return 0; break;
    case kCutsceneMotionBlur: if (!CutsceneCommand__ReadMotionBlur(self)) return 0; break;
    case kCutsceneSound: if (!CutsceneCommand__ReadSound((char*)self)) return 0; break;
    case kCutsceneTrigger: if (!CutsceneCommand__ReadTrigger((char*)self)) return 0; break;
    case kCutsceneDummyParent: if (!CutsceneCommand__ReadDummyParent((char*)self)) return 0; break;
    case kCutsceneFade: if (!CutsceneCommand__ReadFade((char*)self)) return 0; break;
    case kCutsceneActorLink: if (!CutsceneCommand__ReadActorLink((char*)self)) return 0; break;
    default: return 0;
    }
    return 1;
}

// Reads an actor. It starts where it stands. If the cutscene has a fixed place or heading, the first position and rotation
// given to the avatar decide how the whole cutscene is moved and turned.
int CutsceneCommand__ReadActor(CutsceneCommand* self)
{
    if (!ReadToken(self, kTokenName)) return 0;
    self->actor = ReadActor(self);
    if (!self->actor) return 0;
    if (lbl_80404E74) AnimationTable__BindAnimation(lbl_80404E74, self->actor->ts, 1);
    if (!ReadRotationType(self)) return 0;
    Vec3f angles;
    self->pos = self->actor->pos;
    if (IsType(self->actor, kClass_Simple)) {
        angles = ((CSimple*)(CActor*)self->actor)->angles;
        self->scale = ((CSimple*)(CActor*)self->actor)->scale;
    } else {
        Matrix3__ToEulerAngles(&self->actor->rot, &angles);
        self->scale.Set(1.0f, 1.0f, 1.0f);
    }
    SetRotFromAngles(self, &angles);
    self->startPos = self->pos;
    self->startRot = self->rot;
    self->startAngles = angles;
    if (IsType(self->actor, kClass_Avatar) && (self->player->flags & (kCutsceneAtPlayerPos | kCutsceneAtPlayerYaw))) {
        ReadNextTime(self);
        ReadEventType(self);
        ReadPos(self);
        ReadNextTime(self);
        ReadEventType(self);
        ReadRot(self);
        float yaw = self->rot.V().Y();
        if (self->flags & kCommandQuaternion) {
            Mtx44 m;
            Quat__ToMatrix(&self->rot, &m);
            yaw = Yaw(m.Fwd());
        }
        Mtx44 toOrigin;
        Mtx44 toPlace;
        Mtx44 turn;
        toOrigin.SetIdentity();
        toPlace.SetIdentity();
        turn.SetIdentity();
        if (self->player->flags & kCutsceneAtPlayerPos) {
            SetTranslation(toOrigin, -self->pos);
            SetTranslation(toPlace, self->player->playerPos);
        }
        if (self->player->flags & kCutsceneAtPlayerYaw) turn.SetRotY(self->player->playerYaw - yaw);
        World(self->player) = toOrigin;
        World(self->player).Mul(World(self->player), turn);
        World(self->player).Mul(World(self->player), toPlace);
    }
    self->alpha = 1.0f;
    return ReadNextTime(self);
}

// Reads a model instance. The only one it can name is "tak", the one of the loading screen.
int CutsceneCommand__ReadInstance(CutsceneCommand* self)
{
    if (!ReadToken(self, kTokenName)) return 0;
    self->instance = 0;
    if (!strcasecmp(self->tokenString, "tak")) self->instance = &lbl_803C5544;
    if (!self->instance) return 0;
    if (!ReadRotationType(self)) return 0;
    Vec3f v = self->instance->mtx.Pos();
    self->pos = v;
    Matrix__ToEulerAngles(&self->instance->mtx, &v);
    SetRotFromAngles(self, &v);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    return ReadNextTime(self);
}

// Reads a camera. It starts from the current view of the player.
int CutsceneCommand__ReadCamera(CutsceneCommand* self)
{
    self->pos = gCameraMgr[self->player->unk_64].pos;
    Vec3f dir = gCameraMgr[self->player->unk_64].rot.Fwd();
    dir *= -1.0f;
    Vec3f angles;
    angles.x = Pitch(dir);
    angles.y = Yaw(dir);
    SetZ(angles, 0.0f);
    SetRotFromAngles(self, &angles);
    self->actor = 0;
    self->generalCamera = (GeneralCamera*)CameraList__Find(&gCameraMgr[self->player->unk_64].GetStack(), kGeneralCam);
    self->pathCamera = (PathCamera*)CameraList__Find(&gCameraMgr[self->player->unk_64].GetStack(), kPathCam);
    self->followCamera = (FollowCamera*)CameraList__Find(&gCameraMgr[self->player->unk_64].GetStack(), kFollowCam);
    self->startPos = self->pos;
    self->startRot = self->rot;
    self->startAngles = angles;
    return ReadNextTime(self);
}

}

// A key or a control point of a KeyCurve.
struct CurvePoint {
    F32 time, value;

    CurvePoint() {}
    CurvePoint operator-(const CurvePoint& o) const { CurvePoint r; r.time = time - o.time; r.value = value - o.value; return r; }
    CurvePoint operator+(const CurvePoint& o) const { CurvePoint r; r.time = time + o.time; r.value = value + o.value; return r; }
    CurvePoint operator*(float s) const { CurvePoint r; r.time = time * s; r.value = value * s; return r; }
    CurvePoint operator/(float s) const { float k = 1.0f / s; CurvePoint r; r.time = time * k; r.value = value * k; return r; }
    float Value() const { return value; }
    void SetValue(float v) { value = v; }
};

// A KeyCurve as a row of points.
struct CurvePoints {
    char unk_00[0x1C];
    CurvePoint points[1];

    CurvePoint* Get(int i) { return &points[i]; }
};
static inline CurvePoints* Points(CutsceneTrack* track) { return (CurvePoints*)(KeyCurve*)track->reader.curve; }
static inline int LastKey(CutsceneTrack* track) { return track->reader.curve ? (int)track->reader.curve->lastKey : 0; }
// Point i of the curve; every third one is a key.
static inline CurvePoint* GetPoint(CutsceneTrack* track, int i) { return track->reader.curve ? Points(track)->Get(i) : 0; }
static inline void SetPoint(CutsceneTrack* track, int i, const CurvePoint& p)
{
    if (track->reader.curve) Points(track)->points[i] = p;
}
static inline void SetZW(Quat& q, float z, float w) { q.z = z; q.w = w; }

// Joins a curve of the camera to the camera of the game: the first key gets the value from the start of the cutscene, or
// (start 0) the last key the value that the follow camera would have now. The segment there becomes a straight line.
extern "C" void CutsceneCommand__JoinCurveToGameCamera(CutsceneCommand* self, CutsceneTrack* track, int start)
{
    if (!LastKey(track)) return;
    int first;
    if (start) first = 0;
    else first = (LastKey(track) - 1) * 3;
    CurvePoint points[4];
    points[0] = *GetPoint(track, first);
    points[3] = *GetPoint(track, first + 3);
    Vec3f pos;
    Quat rot;
    int changed, other;
    if (start) {
        changed = 0;
        other = 3;
        pos = self->startPos;
        rot = self->startRot;
    } else {
        changed = 3;
        other = 0;
        FollowCamera__Reset(self->followCamera);
        pos = self->followCamera->eye;
        switch (track->channel) {
        case kChannelRotX: case kChannelRotY: case kChannelRotZ: case kChannelRotW: {
            Vec3f dir = self->followCamera->focus - pos;
            rot.x = Pitch(dir);
            rot.y = Yaw(dir);
            SetZW(rot, 0.0f, 0.0f);
            if (self->flags & kCommandQuaternion)
                Quat__FromEulerDegrees(&rot, rot.x * lbl_80406F8C, rot.y * lbl_80406F8C, rot.z * lbl_80406F8C);
            break;
        }
        }
    }
    switch (track->channel) {
    case kChannelPosX: points[changed].SetValue(pos.x); break;
    case kChannelPosY: points[changed].SetValue(pos.y); break;
    case kChannelPosZ: points[changed].SetValue(pos.z); break;
    case kChannelRotX: case kChannelRotY: case kChannelRotZ: case kChannelRotW: {
        float value;
        switch (track->channel) {
        case kChannelRotX: value = rot.x; break;
        case kChannelRotY: value = rot.y; break;
        case kChannelRotZ: value = rot.z; break;
        case kChannelRotW: value = rot.w; break;
        }
        if (!(self->flags & kCommandQuaternion)) {
            // The short way round.
            float step = value < points[other].Value() ? lbl_80406F6C : -lbl_80406F6C;
            while (Abs(value - points[other].Value()) > lbl_80406F68) value += step;
        }
        points[changed].SetValue(value);
        break;
    }
    case kChannelFocalLength:
        // For a field of view of 65 degrees.
        points[changed].SetValue(1.0f / (tanf(Rad(65.0f) * 0.5f) * 0.07669098f));
        break;
    }
    points[1] = points[0] + (points[3] - points[0]) * 1.0f / 3.0f;
    points[2] = points[0] + (points[3] - points[0]) * 2.0f / 3.0f;
    SetPoint(track, first, points[0]);
    SetPoint(track, first + 1, points[1]);
    SetPoint(track, first + 2, points[2]);
    SetPoint(track, first + 3, points[3]);
}

extern "C" {

// Reads a particle emitter and creates it, switched off. It follows the world matrix of the command.
int CutsceneCommand__ReadEmitter(CutsceneCommand* self)
{
    if (!ReadToken(self, kTokenName)) return 0;
    self->world.SetIdentity();
    SetEmitterMatrix(&self->world);
    int emitter = SpawnParticles(self->tokenString, &self->pos, 0, 0, 0, 0, 0, 0, -1);
    self->emitter = emitter;
    if (!emitter) return 0;
    DeactivateEmitter(emitter);
    if (!ReadRotationType(self)) return 0;
    if (self->player->flags & kCutscenePlayAtPlayer) self->flags |= kCommandAtPlayer;
    return ReadNextTime(self);
}

// Reads a source of particle effects.
int CutsceneCommand__ReadParticleEffect(CutsceneCommand* self)
{
    if (self->player->flags & kCutscenePlayAtPlayer) self->flags |= kCommandAtPlayer;
    return ReadNextTime(self);
}

// Reads a light. Its kind goes into the flags; point lights are not supported.
int CutsceneCommand__ReadLight(CutsceneCommand* self)
{
    if (!ReadToken(self, kTokenLightType)) return 0;
    self->flags |= self->tokenInt;
    if (self->flags & kCommandPointLight) return 0;
    ReadColor(self);
    if (!ReadRotationType(self)) return 0;
    self->pos.Set(0.0f, 0.0f, 0.0f);
    self->rot.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    return ReadNextTime(self);
}

// Reads a distortion of the screen: a grid of 20 by 15 cells, with one wave for each axis.
int CutsceneCommand__ReadDistortion(CutsceneCommand* self)
{
    self->waves[0] = new DistortionWave(DistortionWave::kSmoothTable, 0.6667f, 0.1f);
    self->waves[1] = new DistortionWave(DistortionWave::kSmoothTable, 2.0f, 0.1f);
    ScreenRipples__Start(20, 15, 0, 0.0f);
    ScreenRipples__Add(0, 0.5f, 0.5f, 0.0f, 0.5f, 0.0f, 0, 0.0f, 0.0f, 1, 0, self->waves[0]);
    ScreenRipples__Add(1, 0.5f, 0.5f, 0.0f, 0.5f, 0.0f, 0, 0.0f, 0.0f, 1, 0, self->waves[1]);
    return ReadNextTime(self);
}

// Reads a motion blur. Its strength is scale.x.
int CutsceneCommand__ReadMotionBlur(CutsceneCommand* self)
{
    self->scale.x = 0.0f;
    DisplayShake__AddDriven(lbl_803E0370, 1, &self->scale.x);
    return ReadNextTime(self);
}

}
