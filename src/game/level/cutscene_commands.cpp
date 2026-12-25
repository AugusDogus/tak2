// Commands of a cutscene script: one record for each actor, camera, light or effect that takes part. How a record is set up,
// read from the script and released.
#include "game/functions.h"
#include "math/geom.h"
#include "math/quat.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/cutscene.h"
#include "game/cutscene_tables.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/water.h"

extern "C" {

int KillEmitter_CutsceneCommands(int id) asm("ParticleEmitter__Kill");
int DeactivateEmitter(int id) asm("Emitter__Deactivate");
int SpawnParticles(const char* name, const Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter__Create");

S32 kNumCutsceneTokens = sizeof(kCutsceneTokens) / sizeof(kCutsceneTokens[0]);
S32 kNumCutsceneKeywords = sizeof(kCutsceneKeywords) / sizeof(kCutsceneKeywords[0]);

// In the order of CutsceneChannel
const char* kCutsceneChannelNames[20] = {
    "Unknown", "Translate X", "Translate Y", "Translate Z", "Rotate X", "Rotate Y", "Rotate Z", "Rotate W",
    "Scale X", "Scale Y", "Scale Z", "Opacity", "Focal length", "Vertical aperture", "Horizontal aperture",
    "Depth of field", "Path position", "Color red", "Color green", "Color blue"
};
S32 gNumKeyCurveTables = 0;
DatabaseFile* gCutsceneFile = 0;
Color kCinemaBarColor = { 0, 0, 0, 0xFF };
Color kCutsceneFadeColor = { 0xFF, 0xFF, 0xFF, 0xFF };
}

static inline float Pitch(const Vec3f& dir) { return Atan2(-dir.y, LenXZ(dir)); }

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

CutsceneCommand::CutsceneCommand() { CutsceneCommand__Reset(this, 1); }

CutsceneCommand::~CutsceneCommand()
{
    CutsceneTrack* tracks = this->tracks;
    if (tracks) {
        int n = maxTracks;
        for (int i = 0; i < n; i++) tracks[i].~CutsceneTrack();
        MemFree(tracks);
        this->tracks = 0;
    }
}

extern "C" {

// Makes the record empty. A pooled one keeps its tracks unless full is set.
void CutsceneCommand__Reset(CutsceneCommand* self, int full)
{
    self->script = 0;
    self->next = 0;
    self->type = 0;
    self->index = -1;
    self->parent = 0;
    self->typeName = 0;
    self->maxTracks = 0;
    self->radiusOverridden = 0;
    self->parentIndex = -1;
    self->linkChild = 0;
    self->linkParent = 0;
    self->linkBone = 0xFF;
    self->nextTime = kNever;
    self->linkOffset.Zero();
    if (full || !(self->flags & kCommandFlag_Pooled)) {
        self->tracks = 0;
        self->flags = 0;
    } else {
        self->flags &= kCommandFlag_Pooled | kCommandFlag_Free;
    }
}

// Makes the record one of the pool, with room for 20 tracks.
void CutsceneCommand__InitPooled(CutsceneCommand* self)
{
    self->flags |= kCommandFlag_Pooled | kCommandFlag_Free;
    self->tracks = (CutsceneTrack*)MemAlloc(20 * sizeof(CutsceneTrack), 8);
}

// Ends the command: gives up what it holds. An actor that the script created is deleted, any other gets back the state it
// had before; if the script moved it, it goes to its start or stays where the cutscene has put it.
void CutsceneCommand__Release(CutsceneCommand* self)
{
    switch (self->type) {
    case kCommand_ParticleEmitter:
        if (self->handle) KillEmitter_CutsceneCommands(self->handle);
        break;
    case kCommand_Distortion:
        ScreenRipples__Stop();
        self->waves[0] = 0;
        self->waves[1] = 0;
        break;
    case kCommand_MotionBlur:
        MotionBlur__Reset(&gDisplayShake);
        break;
    case kCommand_Fade: {
        // A bug: the mode is not one of the flags of a fade, so it is lost.
        Scene__SetFadeColor((Scene*)SceneMgr__FindSceneByType(kSceneScreen), self->oldFadeColor, self->oldFadeMode);
        break;
    }
    case kCommand_Actor: {
        CActor* actor = self->actor;
        if (!actor) break;
        if (IsType(actor, kClass_Avatar)) {
            CAvatar* avatar = (CAvatar*)actor;
            ((AvatarIdleMode*)(AvatarMode*)avatar->modes[AVATAR_MODE_1])->active = 0;
            if (self->flags & kCommandFlag_ShowThwark) CActor__ShowBone(avatar, avatar->thwarkBone, 0);
            if (self->flags & kCommandFlag_ShowBolas) CActor__ShowBone(avatar, avatar->bolasBone, 0);
            if (self->flags & kCommandFlag_ShowDreamshaker) CActor__ShowBone(avatar, avatar->dreamshakerBone, 0);
        }
        U32 flags = self->flags;
        if (flags & kCommandFlag_NewActor) {
            delete self->actor;
            self->actor = 0;
            break;
        }
        if (flags & (kCommandFlag_HasPosition | kCommandFlag_HasRotation)) {
            if (IsType(self->actor, kClass_Avatar)) {
                if (flags & kCommandFlag_RestoreStartPos) {
                    CAvatar__PlaceAt((CAvatar*)(CActor*)self->actor, &self->startPos, self->startAngles.y);
                } else {
                    Vec3f dir = self->actor->ts->mtx.Fwd();
                    float yaw = Yaw(dir);
                    Vec3f pos = self->actor->ts->mtx.Pos();
                    CAvatar__PlaceAt((CAvatar*)(CActor*)self->actor, &pos, yaw);
                }
            } else if (flags & kCommandFlag_RestoreStartPos) {
                self->actor->pos = self->startPos;
                CSimple__SetAngles((CSimple*)self->actor, &self->startAngles);
            } else {
                Vec3f v = self->actor->ts->mtx.Pos();
                self->actor->pos = v;
                self->actor->ts->mtx.GetRot(self->actor->rot);
                Matrix3__ToEulerAngles(&self->actor->rot, &v);
                CSimple__SetAngles((CSimple*)self->actor, &v);
            }
        }
        self->actor->Hide(0);
        Instance__SelectAnimationSlot(self->actor->ts, 0);
        Instance__ClearAnimationSlot((ts_Actor*)self->actor->ts, 1);
        CActor__StopAnimationById(self->actor, -1, 0);
        if (self->actor->ts->skeleton) {
            Bone__ResetTransform((Bone*)CActor__GetBoneById(self->actor, 0));
            if (IsType(self->actor, kClass_Avatar)) {
                Bone* bone = (Bone*)CActor__GetBoneByName(self->actor, "main");
                if (bone) Bone__ResetTransform(bone);
            }
        }
        if ((self->flags & kCommandFlag_RestoreBasePose) && self->actor->ts->skeleton) Bone__ResetHierarchyAndUpdate((Bone*)CActor__GetBoneById(self->actor, 0));
        Instance__SetScriptPaused(self->actor->ts, 0, -1);
        CEventDispatcher__SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_CUTSCENE_RELEASED, 0, 0, self->actor);
        if (self->flags & kCommandFlag_WasProtagonist) CProtagonist__EnableCollision((CProtagonist*)self->actor);
        CSimple* simple = (CSimple*)(CActor*)self->actor;
        if (IsType(simple, kClass_Simple)) {
            simple->envActiveLocked = 0;
            SetEnvActive((CSimple*)(CActor*)self->actor, (self->flags >> 7) & 1);
            if (IsType(self->actor, kClass_Floater)) CFloater__SetStationary((CFloater*)self->actor, (self->flags >> 5) & 1);
            CMover* mover = (CMover*)(CActor*)self->actor;
            if (IsType(mover, kClass_Mover)) {
                mover->onGround = 0;
                mover->ts->scriptFlags &= ~TS_ON_GROUND;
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
int CutsceneCommand__Read(CutsceneCommand* self, const char* script, const char* scriptEnd, CutsceneCommand* next, CutscenePlayer* player, int)
{
    self->script = script;
    self->scriptEnd = scriptEnd;
    self->next = next;
    self->player = player;
    self->pos.Zero();
    self->rot.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    if (!ReadToken(self, kToken_Type)) return 0;
    int i;
    for (i = 0; i < kNumCutsceneKeywords; i++)
        if (!strcasecmp(kCutsceneKeywords[i].name, self->stringValue)) break;
    if (i == kNumCutsceneKeywords) return 0;
    const char* name = kCutsceneKeywords[i].name;
    int type = kCutsceneKeywords[i].type;
    self->typeName = name;
    self->type = type;
    if (type == kCommand_File) return 1;
    if (!ReadToken(self, kToken_Index)) return 0;
    self->index = self->intValue;
    if (!ReadToken(self, kToken_Parent)) return 0;
    self->parentIndex = self->intValue;
    if (!ReadToken(self, kToken_CurveCount)) return 0;
    int n = self->intValue;
    self->maxTracks = n;
    if (n > 0 && !self->tracks) self->tracks = (CutsceneTrack*)MemAlloc(n * sizeof(CutsceneTrack), 8);
    self->numTracks = 0;
    switch (self->type) {
    case kCommand_Actor: if (!CutsceneCommand__ReadActor(self)) return 0; break;
    case kCommand_Instance: if (!CutsceneCommand__ReadInstance(self)) return 0; break;
    case kCommand_Camera: if (!CutsceneCommand__ReadCamera(self)) return 0; break;
    case kCommand_ParticleEmitter: if (!CutsceneCommand__ReadEmitter(self)) return 0; break;
    case kCommand_ParticleEffect: if (!CutsceneCommand__ReadParticleEffect(self)) return 0; break;
    case kCommand_Light: if (!CutsceneCommand__ReadLight(self)) return 0; break;
    case kCommand_Distortion: if (!CutsceneCommand__ReadDistortion(self)) return 0; break;
    case kCommand_MotionBlur: if (!CutsceneCommand__ReadMotionBlur(self)) return 0; break;
    case kCommand_Sound: if (!CutsceneCommand__ReadSound(self)) return 0; break;
    case kCommand_Trigger: if (!CutsceneCommand__ReadTrigger(self)) return 0; break;
    case kCommand_DummyParent: if (!CutsceneCommand__ReadDummyParent(self)) return 0; break;
    case kCommand_Fade: if (!CutsceneCommand__ReadFade(self)) return 0; break;
    case kCommand_ActorLink: if (!CutsceneCommand__ReadActorLink(self)) return 0; break;
    default: return 0;
    }
    return 1;
}

// Reads an actor. It starts where it stands. If the cutscene has a fixed place or heading, the first position and rotation
// given to the avatar decide how the whole cutscene is moved and turned.
int CutsceneCommand__ReadActor(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_Name)) return 0;
    self->actor = CutsceneCommand__AcquireActor(self);
    if (!self->actor) return 0;
    if (gCutsceneFile) AnimationTable__BindAnimation(gCutsceneFile, self->actor->ts, 1);
    if (!CutsceneCommand__ReadRotationType(self)) return 0;
    Vec3f angles;
    self->pos = self->actor->pos;
    if (IsType(self->actor, kClass_Simple)) {
        angles = ((CSimple*)(CActor*)self->actor)->angles;
        self->scale = ((CSimple*)(CActor*)self->actor)->scale;
    } else {
        Matrix3__ToEulerAngles(&self->actor->rot, &angles);
        self->scale.Set(1.0f, 1.0f, 1.0f);
    }
    CutsceneCommand__SetRotation(self, &angles);
    self->startPos = self->pos;
    self->startRot = self->rot;
    self->startAngles = angles;
    if (IsType(self->actor, kClass_Avatar) && (self->player->flags & (CUTSCENE_AT_PLAYER_POS | CUTSCENE_AT_PLAYER_YAW))) {
        CutsceneCommand__ReadNextTime(self);
        CutsceneCommand__ReadEventType(self);
        CutsceneCommand__ReadPosition(self);
        CutsceneCommand__ReadNextTime(self);
        CutsceneCommand__ReadEventType(self);
        CutsceneCommand__ReadRotation(self);
        float yaw = self->rot.V().Y();
        if (self->flags & kCommandFlag_RotateQuat) {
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
        if (self->player->flags & CUTSCENE_AT_PLAYER_POS) {
            SetTranslation(toOrigin, -self->pos);
            SetTranslation(toPlace, self->player->playerPos);
        }
        if (self->player->flags & CUTSCENE_AT_PLAYER_YAW) turn.SetRotY(self->player->playerYaw - yaw);
        self->player->base = toOrigin;
        self->player->base.Mul(self->player->base, turn);
        self->player->base.Mul(self->player->base, toPlace);
    }
    self->alpha = 1.0f;
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a model instance. The only one it can name is "tak", the one of the loading screen.
int CutsceneCommand__ReadInstance(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_Name)) return 0;
    self->instance = 0;
    if (!strcasecmp(self->stringValue, "tak")) self->instance = &gLoadingTak;
    if (!self->instance) return 0;
    if (!CutsceneCommand__ReadRotationType(self)) return 0;
    Vec3f v = self->instance->mtx.Pos();
    self->pos = v;
    Matrix__ToEulerAngles(&self->instance->mtx, &v);
    CutsceneCommand__SetRotation(self, &v);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a camera. It starts from the current view of the player.
int CutsceneCommand__ReadCamera(CutsceneCommand* self)
{
    self->pos = gCameraMgr[self->player->view].pos;
    Vec3f dir = gCameraMgr[self->player->view].rot.Fwd();
    dir *= -1.0f;
    Vec3f angles;
    angles.x = Pitch(dir);
    angles.y = Yaw(dir);
    SetZ(angles, 0.0f);
    CutsceneCommand__SetRotation(self, &angles);
    self->actor = 0;
    self->generalCamera = (GeneralCamera*)CameraStack__Find(&gCameraMgr[self->player->view].GetStack(), kGeneralCam);
    self->pathCamera = (PathCamera*)CameraStack__Find(&gCameraMgr[self->player->view].GetStack(), kPathCam);
    self->followCamera = (FollowCamera*)CameraStack__Find(&gCameraMgr[self->player->view].GetStack(), kFollowCam);
    self->startPos = self->pos;
    self->startRot = self->rot;
    self->startAngles = angles;
    return CutsceneCommand__ReadNextTime(self);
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
        case kChannel_RotateX: case kChannel_RotateY: case kChannel_RotateZ: case kChannel_RotateW: {
            Vec3f dir = self->followCamera->focus - pos;
            rot.x = Pitch(dir);
            rot.y = Yaw(dir);
            SetZW(rot, 0.0f, 0.0f);
            if (self->flags & kCommandFlag_RotateQuat)
                Quat__FromEulerDegrees(&rot, rot.x * kRadToDeg, rot.y * kRadToDeg, rot.z * kRadToDeg);
            break;
        }
        }
    }
    switch (track->channel) {
    case kChannel_TranslateX: points[changed].SetValue(pos.x); break;
    case kChannel_TranslateY: points[changed].SetValue(pos.y); break;
    case kChannel_TranslateZ: points[changed].SetValue(pos.z); break;
    case kChannel_RotateX: case kChannel_RotateY: case kChannel_RotateZ: case kChannel_RotateW: {
        float value;
        switch (track->channel) {
        case kChannel_RotateX: value = rot.x; break;
        case kChannel_RotateY: value = rot.y; break;
        case kChannel_RotateZ: value = rot.z; break;
        case kChannel_RotateW: value = rot.w; break;
        }
        if (!(self->flags & kCommandFlag_RotateQuat)) {
            // The short way round.
            float step = value < points[other].Value() ? kTwoPI : -kTwoPI;
            while (Abs(value - points[other].Value()) > kPI) value += step;
        }
        points[changed].SetValue(value);
        break;
    }
    case kChannel_FocalLength:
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
    if (!ReadToken(self, kToken_Name)) return 0;
    self->world.SetIdentity();
    ParticleMgr__SetNextEmitterMatrix(&self->world);
    int emitter = SpawnParticles(self->stringValue, &self->pos, 0, 0, 0, 0, 0, 0, -1);
    self->handle = emitter;
    if (!emitter) return 0;
    DeactivateEmitter(emitter);
    if (!CutsceneCommand__ReadRotationType(self)) return 0;
    if (self->player->flags & CUTSCENE_AT_PLAYER) self->flags |= kCommandFlag_AtPlayer;
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a source of particle effects.
int CutsceneCommand__ReadParticleEffect(CutsceneCommand* self)
{
    if (self->player->flags & CUTSCENE_AT_PLAYER) self->flags |= kCommandFlag_AtPlayer;
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a light. Its kind goes into the flags; point lights are not supported.
int CutsceneCommand__ReadLight(CutsceneCommand* self)
{
    if (!ReadToken(self, kToken_LightType)) return 0;
    self->flags |= self->intValue;
    if (self->flags & kCommandFlag_PointLight) return 0;
    CutsceneCommand__ReadColor(self);
    if (!CutsceneCommand__ReadRotationType(self)) return 0;
    self->pos.Set(0.0f, 0.0f, 0.0f);
    self->rot.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a distortion of the screen: a grid of 20 by 15 cells, with one wave for each axis.
int CutsceneCommand__ReadDistortion(CutsceneCommand* self)
{
    self->waves[0] = new WaterSignal(kWaterSignal_FastSmoothNoise, 0.6667f, 0.1f);
    self->waves[1] = new WaterSignal(kWaterSignal_FastSmoothNoise, 2.0f, 0.1f);
    ScreenRipples__Start(20, 15, 0, 0.0f);
    ScreenRipples__Add(0, 0.5f, 0.5f, 0.0f, 0.5f, 0.0f, 0, 0.0f, 0.0f, 1, 0, (WaterSignal*)self->waves[0]);
    ScreenRipples__Add(1, 0.5f, 0.5f, 0.0f, 0.5f, 0.0f, 0, 0.0f, 0.0f, 1, 0, (WaterSignal*)self->waves[1]);
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a motion blur. Its strength is scale.x.
int CutsceneCommand__ReadMotionBlur(CutsceneCommand* self)
{
    self->scale.x = 0.0f;
    MotionBlur__AddDriven(&gDisplayShake, 1, &self->scale.x);
    return CutsceneCommand__ReadNextTime(self);
}

}
