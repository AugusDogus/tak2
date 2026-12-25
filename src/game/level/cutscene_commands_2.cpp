// The commands of a cutscene script: reading them, running their events, and moving actors, cameras, lights and effects along the curves.
#define OWNS_80035A74
#include "game/functions.h"
#include "game/actor.h"
#include "game/actor_mgr.h"
#include "game/animation.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/light.h"
#include "game/lodbounds.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"
#include "math/geom.h"
#include "math/quat.h"

// Types of commands, with the names of lbl_80373EF4 (EnvironmentalActor is an actor too).
enum CutsceneCommandType {
    kCommand_File = 1,              // the header of the script
    kCommand_Actor = 2,             // MainCharacter
    kCommand_Object = 3,
    kCommand_Camera = 4,
    kCommand_ParticleEmitter = 5,
    kCommand_ParticleEffect = 6,
    kCommand_Light = 7,
    kCommand_Distortion = 8,
    kCommand_MotionBlur = 9,
    kCommand_Sound = 10,
    kCommand_DummyParent = 11,
    kCommand_Trigger = 12,
    kCommand_Fade = 13,             // FadeDuringCutScene
    kCommand_ActorLink = 14
};

// Tokens of the script, with the names of lbl_80373BB4. Each is followed by an integer, a float or a string.
enum CutsceneToken {
    kToken_Any = -1,
    kToken_Time = 0x07,
    kToken_End = 0x08,
    kToken_Distance = 0x0A,
    kToken_Speed = 0x0B,
    kToken_Path = 0x0C,
    kToken_Name = 0x0D,
    kToken_New = 0x0E,
    kToken_EnvName = 0x0F,
    kToken_ModelName = 0x10,
    kToken_Animation = 0x11,        // kfm
    kToken_Target = 0x12,
    kToken_X = 0x18,
    kToken_Y = 0x19,
    kToken_Z = 0x1A,
    kToken_Effect = 0x1C,
    kToken_Sound = 0x1D,
    kToken_Loop = 0x1E,
    kToken_FocalLength = 0x1F,
    kToken_VerticalAperture = 0x20,
    kToken_HorizontalAperture = 0x21,
    kToken_RotationType = 0x22,
    kToken_Settings = 0x23,
    kToken_RestoreToBasePose = 0x28,
    kToken_Shadow = 0x29,
    kToken_Radius = 0x2A,
    kToken_Alpha = 0x2B,
    kToken_TriggerEvent = 0x2C,
    kToken_ShowThwark = 0x2D,
    kToken_ShowBolas = 0x2E,
    kToken_ShowDreamshaker = 0x2F,
    kToken_RestoreToStartPos = 0x30,
    kToken_AdditiveRender = 0x31,
    kToken_AlphaSort = 0x32,
    kToken_FadeAlpha = 0x33,        // alpha
    kToken_AlternateLoadPath = 0x34,
    kToken_SoundType = 0x35,
    kToken_NoReceiveShadows = 0x36,
    kToken_OverrideBoundingRadius = 0x37
};

// What a command does at a time of the script (token event_type).
enum CutsceneEvent {
    kEvent_Path = 0,
    kEvent_Distance = 1,
    kEvent_Speed = 2,
    kEvent_Animation = 3,
    kEvent_Target = 4,
    kEvent_Curve = 5,
    kEvent_Position = 6,
    kEvent_PlayerPosition = 7,
    kEvent_Rotation = 8,
    kEvent_Start = 9,               // starts the effect or sound, or sends the trigger event
    kEvent_Show = 10,
    kEvent_Hide = 11,
    kEvent_Lens = 12,
    kEvent_Scale = 13,
    kEvent_Color = 14,
    kEvent_Link = 15
};

// Values that a curve can drive, with the names of lbl_80390E60.
enum CutsceneChannel {
    kChannel_TranslateX = 1,
    kChannel_TranslateY = 2,
    kChannel_TranslateZ = 3,
    kChannel_RotateX = 4,
    kChannel_RotateY = 5,
    kChannel_RotateZ = 6,
    kChannel_RotateW = 7,
    kChannel_ScaleX = 8,
    kChannel_ScaleY = 9,
    kChannel_ScaleZ = 10,
    kChannel_Opacity = 11,
    kChannel_FocalLength = 12,
    kChannel_VerticalAperture = 13,
    kChannel_HorizontalAperture = 14,
    kChannel_DepthOfField = 15,     // this one and the next have no effect
    kChannel_PathPosition = 16,
    kChannel_ColorRed = 17,
    kChannel_ColorGreen = 18,
    kChannel_ColorBlue = 19
};

// CutsceneCommand::flags
enum CutsceneCommandFlag {
    kCommand_PathCamera = 0x1,
    kCommand_GeneralCamera = 0x2,
    kCommand_CameraMask = 0x3,
    kCommand_RotateXZY = 0x4,
    kCommand_RotateQuat = 0x8,
    kCommand_RotateZXY = 0x4000000,
    kCommand_RotateMask = 0x400000C,    // none of them: about x, then y, then z
    kCommand_NewActor = 0x10,           // made for the cutscene, deleted after it
    kCommand_WasImmobile = 0x20,        // CSimple::Simple_v54 before the cutscene
    kCommand_WasProtagonist = 0x40,
    kCommand_WasEnvActive = 0x80,
    kCommand_Updated = 0x400,           // in this frame
    kCommand_AmbientLight = 0x800,
    kCommand_DirectionalLight = 0x1000,
    kCommand_PointLight = 0x2000,
    kCommand_LightMask = 0x3800,
    kCommand_RestoreBasePose = 0x4000,
    kCommand_Started = 0x8000,
    kCommand_RestoreStartPos = 0x10000,
    kCommand_Shown = 0x20000,
    kCommand_ShowThwark = 0x400000,
    kCommand_ShowBolas = 0x800000,
    kCommand_ShowDreamshaker = 0x1000000,
    kCommand_AtPlayer = 0x8000000,      // positions are relative to the player
    kCommand_Animated = 0x10000000,
    kCommand_AnimationLoops = 0x20000000
};

// CutscenePlayer::flags
enum {
    kCutscene_AmbientChanged = 0x40,
    kCutscene_LightsReplaced = 0x80,
    kCutscene_EndsAtFollowCamera = 0x200000,
    kCutscene_NoActorLight = 0x1000000, // actors are not lit by the floor
    kCutscene_AtPlayer = 0x8000000      // copied to kCommand_AtPlayer; the actors also keep their collision
};

// Curve that drives one channel of a command.
struct CutsceneTrack {
    S32 channel;                    // CutsceneChannel
    KeyCurveReader reader;
};
SIZE_CHECK(CutsceneTrack, 0x3C);

struct DistortionWave {
    S32 kind;
    F32 frequency;
    F32 amplitude;
};

// One command of a cutscene script: something that is shown, moved or started at the times of its events.
struct CutsceneCommand {
    S32 unk_00;
    GP(CutsceneCommand) next;
    GP(CutscenePlayer) player;      // 0x08
    S32 index;                      // 0x0C
    S32 parentIndex;                // 0x10, -1 for none
    GP(CutsceneCommand) parent;     // 0x14, pos and rot are relative to it
    S32 type;                       // 0x18, CutsceneCommandType
    GP(const char) typeName;        // 0x1C
    GP(char) script;                // 0x20, next token
    S32 unk_24;
    GP(CActor) actor;               // 0x28, for a camera the actor it looks at
    GP(ts_Actor) object;            // 0x2C, of kCommand_Object
    GP(PathCamera) pathCamera;      // 0x30
    GP(GeneralCamera) camera;       // 0x34
    GP(FollowCamera) followCamera;  // 0x38
    S32 handle;                     // 0x3C, of the light or the particle emitter
    GP(DistortionWave) waves[2];    // 0x40
    F32 animationStart;             // 0x48, seconds
    S16 lastFrame;                  // 0x4C, of the animation
    GP(CutsceneCommand) linkChild;  // 0x50, of kCommand_ActorLink
    GP(CutsceneCommand) linkParent; // 0x54, follows a bone of the actor of this command
    U8 linkBone;                    // 0x58, 0xFF for none
    Vec3f linkOffset;               // 0x5C, in the space of the bone
    Vec3f pos;                      // 0x68, of a directional light its direction
    Quat rot;                       // 0x74, or angles in radians without kCommand_RotateQuat
    Vec3f scale;                    // 0x84
    Vec3f startPos;                 // 0x90
    Quat startRot;                  // 0x9C
    Vec3f startAngles;              // 0xAC
    F32 alpha;                      // 0xB8
    F32 focalLength;                // 0xBC
    F32 verticalAperture;           // 0xC0
    F32 horizontalAperture;         // 0xC4
    Vec3f color;                    // 0xC8
    Mtx44 world;                    // 0xD4
    F32 nextTime;                   // 0x114, of the next event
    S32 oldLightSource;             // 0x118, ActorLight::source before the cutscene
    Vec4f oldFade;                  // 0x11C
    S32 oldFadeMode;                // 0x12C
    U32 flags;                      // 0x130, CutsceneCommandFlag
    // The last token
    char tokenName[0x64];           // 0x134
    S32 token;                      // 0x198, CutsceneToken
    S32 valueType;                  // 0x19C, 0 integer, 1 float, 2 string
    S32 intValue;                   // 0x1A0
    F32 floatValue;                 // 0x1A4
    char stringValue[0x64];         // 0x1A8
    S32 event;                      // 0x20C, CutsceneEvent
    S32 radiusOverridden;           // 0x210, the actor has a bounding radius from the script
    GP(CutsceneTrack) tracks;       // 0x214
    S32 maxTracks;                  // 0x218
    S32 numTracks;                  // 0x21C

    // The colour with the word that follows it; the reader sets w.
    const Vec4f& ColorWord() const { return *(const Vec4f*)(const void*)&color; }
};
SIZE_CHECK(CutsceneCommand, 0x220);
OFFSET_CHECK(CutsceneCommand, pos, 0x68);
OFFSET_CHECK(CutsceneCommand, world, 0xD4);
OFFSET_CHECK(CutsceneCommand, flags, 0x130);
OFFSET_CHECK(CutsceneCommand, stringValue, 0x1A8);
OFFSET_CHECK(CutsceneCommand, tracks, 0x214);

#define kNever 3.39e38f                 // nextTime after the last event
#define EVENT_CUTSCENE_BEGIN 0x94       // to an actor that a cutscene takes over

extern "C" {
extern F32 lbl_80406F8C;                // 180 / pi
extern Vec3f lbl_803D613C;              // zero
extern S32 lbl_803D6A94[];              // number of the frame that is drawn
extern GP(char) lbl_80390E60[20];       // names of the channels
extern Mtx44 lbl_803BF0F8;              // result of CutsceneCommand__GetRotationMatrix
extern S32 lbl_80405B68;                // set when it was used
extern Vec3f lbl_803BF138;              // direction of a light that is not turned
extern S32 lbl_80405B6C;                // set when it has its value

// Readers of the arguments of an event; 0 when the script has something else.
int ReadEvent(CutsceneCommand*) asm("CutsceneCommand__ReadEventType");
int ReadCurve(CutsceneCommand*) asm("CutsceneCommand__ReadCurve");
int ReadPosition(CutsceneCommand*) asm("CutsceneCommand__ReadPosition");
int ReadRotation(CutsceneCommand*) asm("CutsceneCommand__ReadRotation");
int ReadScale(CutsceneCommand*) asm("CutsceneCommand__ReadScale");
int ReadColor(CutsceneCommand*) asm("CutsceneCommand__ReadColor");
int ReadToken(CutsceneCommand*, int) asm("CutsceneCommand__NextToken");
const char* TokenName(CutsceneCommand*, int token) asm("CutsceneCommand__GetTokenName");
int SetHidden(CutsceneCommand*, int hide) asm("CutsceneCommand__SetHidden");       // also the commands that have it as parent
void FitTrackToCamera(CutsceneCommand*, CutsceneTrack*, int start) asm("CutsceneCommand__JoinCurveToGameCamera");
CutsceneCommand* FindActorCommand(CutscenePlayer*, const char* name) asm("CutscenePlayer__FindActorCommand");
void SetFade(Scene*, Vec4f color, int flags) asm("Scene__SetFadeColor");

void SetCameraEye(GeneralCamera*, const Vec3f&) asm("GeneralCamera__SetEye");
void SetCameraLook(GeneralCamera*, const Vec3f&) asm("GeneralCamera__SetLook");
void SetCameraUp(GeneralCamera*, const Vec3f&) asm("GeneralCamera__SetUp");
int SetCameraDir(GeneralCamera*, const Vec3f&) asm("GeneralCamera__SetDir");
float EvaluateCurve(KeyCurveReader*, const char* name, float t) asm("KeyCurveReader__Evaluate");
int GetBoneMatrix(CActor*, int bone, Mtx44* out) asm("CActor__GetBoneModelMatrix");
int PlaySoundAt(const char* name, const Vec3f* pos, int, int) asm("Sound__Play3D");
CSimple* CreateActor(const char* type, const char* model, const char* path, const char* script, const Vec3f* pos, int visibilitySet,
                     float yaw) asm("Simple__CreateFromType");

int CutsceneCommand__UpdateActor(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateObject(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateCamera(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateParticleEmitter(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateParticleEffect(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateLight(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateDistortion(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateMotionBlur(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateSound(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateTrigger(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateDummyParent(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateFade(CutsceneCommand* self, float t);
int CutsceneCommand__UpdateActorLink(CutsceneCommand* self, float t);
void CutsceneCommand__UnknownEvent(CutsceneCommand* self);
int CutsceneCommand__ExpectToken(CutsceneCommand* self, int a, int b, int c);
int CutsceneCommand__ReadOptionalToken(CutsceneCommand* self, int token);
int CutsceneCommand__ReadNextTime(CutsceneCommand* self);
void CutsceneCommand__SkipToNextTime(CutsceneCommand* self);
int CutsceneCommand__ReadRotationType(CutsceneCommand* self);
void CutsceneCommand__SelectCamera(CutsceneCommand* self, int camera);
void CutsceneCommand__EvaluateTracks(CutsceneCommand* self, float t);
void CutsceneCommand__UpdateMatrix(CutsceneCommand* self);
void CutsceneCommand__UpdateLightDirection(CutsceneCommand* self);
int CutsceneCommand__ReadPath(CutsceneCommand* self);
}

static inline bool IsUpdated(CutsceneCommand* c)
{
    bool updated = true;
    if (!(c->flags & kCommand_Updated)) updated = false;
    return updated;
}
static inline void SetDistance(PathCamera*& camera, float v) { camera->distance = v; }
static inline void SetSpeed(PathCamera*& camera, float v) { camera->speed = v; }
static inline Scene* ScreenScene() { return (Scene*)SceneMgr__FindSceneByType(kSceneScreen); }
static inline float MaxAbs(const Vec3f& v) { return Max(Abs(v.x), Max(Abs(v.y), Abs(v.z))); }

extern "C" {

// Reads a sound command. The first .wav among its sounds becomes the stream that the cutscene starts with, see CutscenePlayer::movie.
int CutsceneCommand__ReadSound(CutsceneCommand* self)
{
    int done = 0;
    char* start = self->script;
    do {
        CutsceneCommand__SkipToNextTime(self);
        if (self->nextTime == kNever) {
            done = 1;
        } else if (ReadEvent(self) && self->event == kEvent_Start) {
            CutsceneCommand__ReadOptionalToken(self, kToken_SoundType);
            if (CutsceneCommand__ExpectToken(self, kToken_Sound, kToken_Any, kToken_Any) && strstr(self->stringValue, ".wav")) {
                done = 1;
                strcpy(self->player->movie, self->stringValue);
            }
        }
    } while (!done);
    self->script = start;
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a trigger.
int CutsceneCommand__ReadTrigger(CutsceneCommand* self) { return CutsceneCommand__ReadNextTime(self); }

// Reads a dummy parent.
int CutsceneCommand__ReadDummyParent(CutsceneCommand* self)
{
    self->pos.Set(0.0f, 0.0f, 0.0f);
    self->rot.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    return CutsceneCommand__ReadNextTime(self);
}

// Reads a fade and saves the one that is on the screen.
int CutsceneCommand__ReadFade(CutsceneCommand* self)
{
    Scene__GetOverlay(ScreenScene(), &self->oldFade, &self->oldFadeMode);
    ReadColor(self);
    Vec4f color = self->ColorWord();    // never used
    color.w = 0.0f;
    if (CutsceneCommand__ExpectToken(self, kToken_FadeAlpha, kToken_Any, kToken_Any)) color.w = self->floatValue;
    if (CutsceneCommand__ExpectToken(self, kToken_Settings, kToken_Any, kToken_Any)) self->flags |= self->intValue;
    return CutsceneCommand__ReadNextTime(self);
}

// Reads an actor link.
int CutsceneCommand__ReadActorLink(CutsceneCommand* self) { return CutsceneCommand__ReadNextTime(self); }

// Brings a command, and its parent before it, to the time t. After an error in an event it goes on with the next one.
int CutsceneCommand__Update(CutsceneCommand* self, float t)
{
    CutsceneCommand* parent = self->parent;
    if (parent) {
        if (!IsUpdated(parent)) CutsceneCommand__Update(parent, t);
    }
    self->flags |= kCommand_Updated;
    int ok;
    switch (self->type) {
    case kCommand_Actor: ok = CutsceneCommand__UpdateActor(self, t); break;
    case kCommand_Object: ok = CutsceneCommand__UpdateObject(self, t); break;
    case kCommand_Camera: ok = CutsceneCommand__UpdateCamera(self, t); break;
    case kCommand_ParticleEmitter: ok = CutsceneCommand__UpdateParticleEmitter(self, t); break;
    case kCommand_ParticleEffect: ok = CutsceneCommand__UpdateParticleEffect(self, t); break;
    case kCommand_Light: ok = CutsceneCommand__UpdateLight(self, t); break;
    case kCommand_Distortion: ok = CutsceneCommand__UpdateDistortion(self, t); break;
    case kCommand_MotionBlur: ok = CutsceneCommand__UpdateMotionBlur(self, t); break;
    case kCommand_Sound: ok = CutsceneCommand__UpdateSound(self, t); break;
    case kCommand_Trigger: ok = CutsceneCommand__UpdateTrigger(self, t); break;
    case kCommand_DummyParent: ok = CutsceneCommand__UpdateDummyParent(self, t); break;
    case kCommand_Fade: ok = CutsceneCommand__UpdateFade(self, t); break;
    case kCommand_ActorLink: ok = CutsceneCommand__UpdateActorLink(self, t); break;
    default: return 0;
    }
    if (!ok) CutsceneCommand__SkipToNextTime(self);
    return ok;
}

// Actor: starts animations, places the actor and sets its frame from the time of the cutscene.
int CutsceneCommand__UpdateActor(CutsceneCommand* self, float t)
{
    if (!(self->flags & kCommand_Started)) {
        self->flags |= kCommand_Started;
        CActor* actor = self->actor;
        if (IsType(actor, kClass_Avatar)) {
            CAvatar* avatar = (CAvatar*)actor;
            Instance__SelectAnimationSlot(avatar->ts, 0);
            if (self->flags & kCommand_ShowThwark) CActor__ShowBone((char*)avatar, avatar->thwarkBone, 1);
            if (self->flags & kCommand_ShowBolas) CActor__ShowBone((char*)avatar, avatar->bolasBone, 1);
            if (self->flags & kCommand_ShowDreamshaker) CActor__ShowBone((char*)avatar, avatar->dreamshakerBone, 1);
        }
    }
    Vec3f oldPos = self->actor->pos;
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Animation: {
            if (!CutsceneCommand__ExpectToken(self, kToken_Animation, kToken_Any, kToken_Any)) return 0;
            int found = 0;
            int i;
            // The animations of the cutscene first, then those of the actor.
            for (int slot = 1; slot >= 0; slot--) {
                Instance__SelectAnimationSlot(self->actor->ts, slot);
                if (self->actor->ts->animations) {
                    for (i = 0; i < self->actor->ts->animations->count; i++) {
                        if (!strcasecmp(self->stringValue, (const char*)AnimationTable__GetById(self->actor->ts->animations, i))) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) break;
                }
            }
            if (!found) i = -1;
            if (!CutsceneCommand__ExpectToken(self, kToken_Loop, kToken_Any, kToken_Any)) return 0;
            if (i != -1) {
                int flags = 0x20;
                if (self->intValue) flags = 0x20 | kAnimKeepFrame;
                if (IsType(self->actor, kClass_Simple)) flags |= 0x400;
                CActor__StartAnimationById((char*)self->actor, i, flags, 0, 0, 0);
                self->flags |= kCommand_Animated;
                if (flags & kAnimKeepFrame) self->flags |= kCommand_AnimationLoops;
                self->lastFrame = Animation__GetFrameCount(self->actor->ts->players[0].next) - 1;
                self->animationStart = self->nextTime;
                self->animationStart += self->player->unk_A8;
            }
            break;
        }
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            SetHidden(self, 0);
            break;
        case kEvent_Hide:
            SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    self->actor->ts->mtx = self->world;
    if ((self->flags & kCommand_NewActor) && !self->radiusOverridden) {
        ts_Actor* ts = self->actor->ts;
        ts->UpdateBounds(MaxAbs(self->scale));
    } else {
        self->actor->ts->UpdateBounds();
    }
    self->actor->pos = self->world.Pos();
    self->actor->Actor_v17();
    const Vec3f& scale = self->scale;
    if (scale.x == 0.0f || scale.y == 0.0f || scale.z == 0.0f) Instance__Hide_80275DE0(self->actor->ts);
    else if (self->flags & kCommand_Shown) Instance__Show_80275DD0(self->actor->ts);
    if (IsType(self->actor, kClass_Simple)) CSimple__SetAlpha(self->actor, self->alpha);
    if (IsType(self->actor, kClass_Avatar)) ((CAvatar*)self->actor)->yaw = Yaw(self->actor->ts->mtx.Fwd());
    if ((self->flags & (kCommand_Animated | kCommand_AnimationLoops)) == kCommand_Animated) {
        S16 frame = (S16)((t - self->animationStart) * 30.0f);
        if (frame < 0) frame = 0;
        if (frame > (U16)self->lastFrame) frame = self->lastFrame;
        AnimPlayer__SetFrame(&self->actor->ts->players[0], frame);
    }
    // Hair and cloth start again at rest after a jump of more than one unit.
    if (self->actor->chains) {
        Vec3f moved = self->actor->pos - oldPos;
        if (LenSq(moved) > 1.0f) BoneChainSet__ResetAll(self->actor->chains);
    }
    self->actor->ts->info->drawnFrame = lbl_803D6A94[0] + 1;
    return 1;
}

// Object: the same for a model without an actor.
int CutsceneCommand__UpdateObject(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Animation: {
            if (!CutsceneCommand__ExpectToken(self, kToken_Animation, kToken_Any, kToken_Any)) return 0;
            int found = 0;
            int i = 0;
            char* name = self->stringValue;
            for (; i < self->object->animations->count; i++) {
                const char* animation = (const char*)AnimationTable__GetById(self->object->animations, i);
                if (!strncasecmp(name, animation, strlen(name))) {
                    found = 1;
                    break;
                }
            }
            if (!found) return 0;
            if (!CutsceneCommand__ExpectToken(self, kToken_Loop, kToken_Any, kToken_Any)) return 0;
            AnimScript__StartAnimation(self->object, i, 0, self->intValue ? kAnimKeepFrame : 0, -1);
            break;
        }
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            SetHidden(self, 0);
            break;
        case kEvent_Hide:
            SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    self->object->mtx = self->world;
    self->object->UpdateBounds();
    return 1;
}

// Camera: flies along a path, or is placed by the curves and looks at the target actor if there is one.
int CutsceneCommand__UpdateCamera(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Path:
            if (!CutsceneCommand__ReadPath(self)) return 0;
            CutsceneCommand__SelectCamera(self, kCommand_PathCamera);
            break;
        case kEvent_Distance:
            if (!CutsceneCommand__ExpectToken(self, kToken_Distance, kToken_Any, kToken_Any)) return 0;
            SetDistance(self->pathCamera, self->floatValue);
            break;
        case kEvent_Speed:
            if (!CutsceneCommand__ExpectToken(self, kToken_Speed, kToken_Any, kToken_Any)) return 0;
            SetSpeed(self->pathCamera, self->floatValue);
            break;
        case kEvent_Target: {
            if (!CutsceneCommand__ExpectToken(self, kToken_Target, kToken_Any, kToken_Any)) return 0;
            CActor* target = (CActor*)CActorMgr__FindSimpleByName(self->stringValue);
            self->actor = target;
            if (target) self->pathCamera->look = target->ts;
            break;
        }
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            CutsceneCommand__SelectCamera(self, kCommand_GeneralCamera);
            break;
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Lens:
            if (!CutsceneCommand__ExpectToken(self, kToken_FocalLength, kToken_Any, kToken_Any)) return 0;
            self->focalLength = self->floatValue;
            if (!CutsceneCommand__ExpectToken(self, kToken_VerticalAperture, kToken_Any, kToken_Any)) return 0;
            self->verticalAperture = self->floatValue;
            if (!CutsceneCommand__ExpectToken(self, kToken_HorizontalAperture, kToken_Any, kToken_Any)) return 0;
            self->horizontalAperture = self->floatValue;
            if (!CutsceneCommand__ReadRotationType(self)) return 0;
            if (!strcasecmp(self->player->name, "soundtest")) self->flags &= ~kCommand_RotateMask;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    if (self->player->flags & kCutscene_EndsAtFollowCamera) {
        for (int i = 0; i < self->numTracks; i++) {
            switch (self->tracks[i].channel) {
            case kChannel_TranslateX:
            case kChannel_TranslateY:
            case kChannel_TranslateZ:
            case kChannel_RotateX:
            case kChannel_RotateY:
            case kChannel_RotateZ:
            case kChannel_RotateW:
            case kChannel_FocalLength:
                FitTrackToCamera(self, &self->tracks[i], 0);
            }
        }
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    // 13.8 is about half an inch in millimetres (12.7): the aperture seems to be in inches, the focal length in millimetres.
    float fov = atanf(self->verticalAperture * 13.8f / self->focalLength);
    fov = fov + fov;
    ScreenScene()->view.SetFov(fov * lbl_80406F8C);
    ScreenScene()->view.SetAspect(self->horizontalAperture / self->verticalAperture);
    if (self->flags & kCommand_GeneralCamera) {
        SetCameraEye(self->camera, self->world.Pos());
        CActor* target = self->actor;
        if (target) {
            SetCameraLook(self->camera, target->pos);
        } else {
            SetCameraUp(self->camera, self->world.Up());
            SetCameraDir(self->camera, self->world.Fwd());
        }
    }
    return 1;
}

// Particle emitter: only its place changes.
int CutsceneCommand__UpdateParticleEmitter(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            if (self->flags & kCommand_AtPlayer) self->pos += gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            SetHidden(self, 0);
            break;
        case kEvent_Hide:
            SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    return 1;
}

// Particle effect: one of the three splashes or an effect by its name.
int CutsceneCommand__UpdateParticleEffect(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            if (self->flags & kCommand_AtPlayer) self->pos += gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_PlayerPosition:
            self->pos = gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Start: {
            if (!CutsceneCommand__ExpectToken(self, kToken_Effect, kToken_Any, kToken_Any)) return 0;
            char* name = self->stringValue;
            if (!strcasecmp(name, "SplashBig"))
                SplashSpawner__Spawn(gWorld->splashes, 0, &self->pos);
            else if (!strcasecmp(name, "SplashMedium"))
                SplashSpawner__Spawn(gWorld->splashes, 1, &self->pos);
            else if (!strcasecmp(name, "SplashSmall"))
                SplashSpawner__Spawn(gWorld->splashes, 2, &self->pos);
            else
                ParticleEffect__Spawn(name, &self->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    return 1;
}

// Light: the first ambient and the first directional light of a cutscene replace those of the level.
int CutsceneCommand__UpdateLight(CutsceneCommand* self, float t)
{
    if (!(self->flags & kCommand_Started)) {
        self->flags |= kCommand_Started;
        if (lbl_803D617C.IsActive()) lbl_803D617C.enabled = 0;
        if ((self->flags & kCommand_AmbientLight) && !(self->player->flags & kCutscene_AmbientChanged)) {
            SceneLights__SaveAmbientColor();
            self->player->flags |= kCutscene_AmbientChanged;
            SceneLights__SetAmbientColor(&self->color);
        }
        if ((self->flags & kCommand_DirectionalLight) && !(self->player->flags & kCutscene_LightsReplaced)) {
            SceneLights__SuspendDirectionalLights();
            self->player->flags |= kCutscene_LightsReplaced;
        }
        switch (self->flags & kCommand_LightMask) {
        case kCommand_AmbientLight:
            SceneLights__SetAmbientColor(&self->color);
            break;
        case kCommand_DirectionalLight: {
            CutsceneCommand__UpdateLightDirection(self);
            HwLight light;
            light.pos = self->pos;
            light.color = self->color;
            light.flags = kHwLight_On | kHwLight_Directional;
            self->handle = SceneLights__AddLight(&light);
            break;
        }
        case kCommand_PointLight: {
            HwLight light;
            light.pos = self->pos;
            light.color = self->color;
            light.flags = kHwLight_On | kHwLight_Point;
            self->handle = SceneLights__AddLight(&light);
            break;
        }
        }
    }
    Vec3f oldPos = self->pos;
    Quat oldRot = self->rot;
    Vec3f oldColor = self->color;
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
        case kEvent_Hide:
            break;
        case kEvent_Color:
            if (!ReadColor(self)) return 0;
            break;
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    bool moved = memcmp(&self->pos, &oldPos, sizeof(oldPos)) != 0;
    bool changed = moved;
    changed |= memcmp(&self->rot, &oldRot, sizeof(oldRot)) != 0;
    changed |= memcmp(&self->color, &oldColor, sizeof(oldColor)) != 0;
    if (changed) {
        switch (self->flags & kCommand_LightMask) {
        case kCommand_AmbientLight:
            SceneLights__SetAmbientColor(&self->color);
            break;
        case kCommand_DirectionalLight:
            CutsceneCommand__UpdateLightDirection(self);
            SceneLights__SetLightPos(self->handle, &self->pos);
            SceneLights__SetLightColor(self->handle, &self->color);
            break;
        case kCommand_PointLight:
            SceneLights__SetLightPos(self->handle, &self->pos);
            SceneLights__SetLightColor(self->handle, &self->color);
            break;
        }
    }
    return 1;
}

// Distortion of the screen: scale.x is the amplitude of both waves, scale.y goes to ScreenRipples__SetOpacity.
int CutsceneCommand__UpdateDistortion(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Scale:
            if (!ReadScale(self)) return 0;
            break;
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    DistortionWave* wave = self->waves[0];
    wave->amplitude = self->scale.x;
    float amplitude = self->scale.x;
    self->waves[1]->amplitude = amplitude;
    ScreenRipples__SetOpacity(self->scale.y);
    return 1;
}

// Motion blur: the display reads its strength from scale.x.
int CutsceneCommand__UpdateMotionBlur(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Scale:
            if (!ReadScale(self)) return 0;
            break;
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    return 1;
}

// Sound: sound_type 1 plays it without a place. A .wav is left out here, see CutsceneCommand__ReadSound.
int CutsceneCommand__UpdateSound(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            break;
        case kEvent_PlayerPosition:
            self->pos = gWorld->GetPlayer(0)->CActor::pos;
            break;
        case kEvent_Start: {
            int flat = 0;
            if (CutsceneCommand__ReadOptionalToken(self, kToken_SoundType)) flat = self->intValue == 1;
            if (!CutsceneCommand__ExpectToken(self, kToken_Sound, kToken_Any, kToken_Any)) return 0;
            char* name = self->stringValue;
            if (!strstr(name, ".wav")) {
                if (flat) Sfx__Play2DDefault(name, 0);
                else PlaySoundAt(name, &self->pos, 0, 0);
            }
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    return 1;
}

// Trigger: sends an event to all actors, to the level script or to one actor, whose AI script it wakes up.
int CutsceneCommand__UpdateTrigger(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Start: {
            if (!CutsceneCommand__ExpectToken(self, kToken_TriggerEvent, kToken_Any, kToken_Any)) return 0;
            int event;
            if (!strcasecmp(self->stringValue, "go")) event = EVENT_TO_ACTORS | EVENT_GO;
            else if (!strcasecmp(self->stringValue, "stop")) event = EVENT_TO_ACTORS | EVENT_STOP;
            else if (!strcasecmp(self->stringValue, "explode")) event = EVENT_TO_ACTORS | 0x10C;
            else if (!strcasecmp(self->stringValue, "credits")) event = EVENT_TO_LEVEL | 0x10F;
            else if (!strcasecmp(self->stringValue, "levelgo")) event = EVENT_TO_LEVEL | 0x149;
            else if (!strcasecmp(self->stringValue, "levelstop")) event = EVENT_TO_LEVEL | 0x14A;
            else return 0;
            if (!CutsceneCommand__ExpectToken(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            if (!strcasecmp(self->stringValue, "all")) {
                CEventDispatcher__Send((char*)&gEvents, event, 0, 0, 0);
            } else if (event == (EVENT_TO_LEVEL | 0x149) || event == (EVENT_TO_LEVEL | 0x14A)) {
                CEventDispatcher__Send((char*)&gEvents, event, 0, 0, 0);
            } else if (!strcasecmp(self->stringValue, "level")) {
                event &= 0xFFFF;
                CEventDispatcher__Send((char*)&gEvents, event | EVENT_TO_LEVEL, 0, 0, 0);
            } else {
                CActor* actor = (CActor*)CActorMgr__FindSimpleByName(self->stringValue);
                if (!actor) return 0;
                ts_Actor* ts = actor->ts;
                ts_Thread* ai = ts->threads[TS_THREAD_AI];
                if (ai && (ai->flags & TS_PAUSED)) Instance__SetScriptPaused(ts, 0, -1);
                CEventDispatcher__SendTo(&gEvents, event, 0, 0, actor);
            }
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    return 1;
}

// Dummy parent: only its matrix is used, by other commands.
int CutsceneCommand__UpdateDummyParent(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Show:
            SetHidden(self, 0);
            break;
        case kEvent_Hide:
            SetHidden(self, 1);
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    return 1;
}

// Fade: covers the screen with the colour, as far as alpha says.
int CutsceneCommand__UpdateFade(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    Vec4f color = self->ColorWord();
    color.w = self->alpha;
    SetFade(ScreenScene(), color, self->flags);
    return 1;
}

// Actor link: ties the actor of one command to a bone of the actor of another. Showing the link command makes the tie.
int CutsceneCommand__UpdateActorLink(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Show:
            SetHidden(self, 0);
            break;
        case kEvent_Hide:
            SetHidden(self, 1);
            break;
        case kEvent_Link: {
            if (!CutsceneCommand__ExpectToken(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            char* name = self->stringValue;
            self->linkChild = FindActorCommand(self->player, name);
            if (!self->linkChild) return 0;
            if (!CutsceneCommand__ExpectToken(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            self->linkParent = FindActorCommand(self->player, name);
            if (!self->linkParent) {
                self->linkChild = 0;
                return 0;
            }
            if (!CutsceneCommand__ExpectToken(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            self->linkBone = CActor__GetBoneMatrixAlt(self->linkParent->actor, name);
            if (self->linkBone == 0xFF) {
                self->linkChild = 0;
                return 0;
            }
            if (!CutsceneCommand__ExpectToken(self, kToken_X, kToken_Any, kToken_Any)) return 0;
            self->linkOffset.x = self->floatValue;
            Vec3f* offset = &self->linkOffset;
            if (!CutsceneCommand__ExpectToken(self, kToken_Y, kToken_Any, kToken_Any)) return 0;
            offset->y = self->floatValue;
            if (!CutsceneCommand__ExpectToken(self, kToken_Z, kToken_Any, kToken_Any)) return 0;
            offset->z = self->floatValue;
            break;
        }
        default:
            CutsceneCommand__UnknownEvent(self);
            return 0;
        }
        if (!CutsceneCommand__ReadNextTime(self)) return 0;
    }
    CutsceneCommand__EvaluateTracks(self, t);
    CutsceneCommand__UpdateMatrix(self);
    return 1;
}

// Called for an event that the command does not know; empty in this version of the game.
void CutsceneCommand__UnknownEvent(CutsceneCommand* self) {}

// Reads the next token, which has to be a, b or c; everything is accepted when a is kToken_Any. The text with the tokens that were
// expected is not shown in this version of the game.
int CutsceneCommand__ExpectToken(CutsceneCommand* self, int a, int b, int c)
{
    if (!ReadToken(self, 0)) return 0;
    int token = self->token;
    if (token == a || token == b || token == c) return 1;
    if (a == kToken_Any) return 1;
    const char* nameA = TokenName(self, a);
    const char* nameB = TokenName(self, b);
    const char* nameC = TokenName(self, c);
    char text[100];
    strcpy(text, "");
    if (nameA) {
        strcat(text, " \"");
        strcat(text, nameA);
        strcat(text, "\"");
    }
    if (nameB) {
        strcat(text, " \"");
        strcat(text, nameB);
        strcat(text, "\"");
    }
    if (nameC) {
        strcat(text, " \"");
        strcat(text, nameC);
        strcat(text, "\"");
    }
    return 0;
}

// Reads the next token if it is the given one; otherwise it stays the next one and the result is 0.
int CutsceneCommand__ReadOptionalToken(CutsceneCommand* self, int token)
{
    char* start = self->script;
    if (!CutsceneCommand__ExpectToken(self, kToken_Any, kToken_Any, kToken_Any)) return 0;
    if (self->token == token) return 1;
    self->script = start;
    return 0;
}

// Reads the time of the next event.
int CutsceneCommand__ReadNextTime(CutsceneCommand* self)
{
    if (!CutsceneCommand__ExpectToken(self, kToken_Time, kToken_End, kToken_Any)) return 0;
    float time;
    switch (self->token) {
    case kToken_Time:
        time = self->floatValue;
        break;
    case kToken_End:
        time = kNever;
        break;
    default:
        return 0;
    }
    self->nextTime = time;
    return 1;
}

// Skips the rest of an event and reads the time of the next one.
void CutsceneCommand__SkipToNextTime(CutsceneCommand* self)
{
    char* start;
    for (;;) {
        start = self->script;
        if (!ReadToken(self, 1)) {
            self->nextTime = kNever;
            return;
        }
        if (self->token == kToken_Time) break;
        if (self->token == kToken_End) break;
    }
    self->script = start;
    CutsceneCommand__ReadNextTime(self);
}

// Reads the order of the rotations.
int CutsceneCommand__ReadRotationType(CutsceneCommand* self)
{
    if (!CutsceneCommand__ExpectToken(self, kToken_RotationType, kToken_Any, kToken_Any)) return 0;
    self->flags &= ~kCommand_RotateMask;
    switch (self->intValue) {
    case 0:
        break;
    case 1:
        self->flags |= kCommand_RotateXZY;
        break;
    case 2:
        self->flags |= kCommand_RotateQuat;
        break;
    case 3:
        self->flags |= kCommand_RotateZXY;
        break;
    }
    return 1;
}

// Sets the rotation from angles in radians, in the form that the flags ask for.
void CutsceneCommand__SetRotation(CutsceneCommand* self, const Vec3f* angles)
{
    if (self->flags & kCommand_RotateQuat) {
        Quat__FromEulerDegrees(&self->rot, angles->x * lbl_80406F8C, angles->y * lbl_80406F8C, angles->z * lbl_80406F8C);
    } else {
        self->rot.SetCopy(angles->x, angles->y, angles->z, 1.0f);
    }
}

// Matrix of the rotation. It is valid until the next call.
Mtx44* CutsceneCommand__GetRotationMatrix(CutsceneCommand* self)
{
    if (!lbl_80405B68) lbl_80405B68 = 1;
    switch (self->flags & kCommand_RotateMask) {
    case 0: {
        Quat& angles = self->rot;
        lbl_803BF0F8.SetRotX(angles.x);
        lbl_803BF0F8.RotateY(angles.y);
        lbl_803BF0F8.RotateZ(angles.z);
        break;
    }
    case kCommand_RotateXZY: {
        Quat& angles = self->rot;
        lbl_803BF0F8.SetRotX(angles.x);
        lbl_803BF0F8.RotateZ(angles.z);
        lbl_803BF0F8.RotateY(angles.y);
        break;
    }
    case kCommand_RotateZXY: {
        Quat& angles = self->rot;
        lbl_803BF0F8.SetRotZ(angles.z);
        lbl_803BF0F8.RotateX(angles.x);
        lbl_803BF0F8.RotateY(angles.y);
        break;
    }
    case kCommand_RotateQuat:
        Quat__ToMatrix(&self->rot, &lbl_803BF0F8);
        break;
    }
    return &lbl_803BF0F8;
}

static inline int Contains(ActorListNode* node, CActor* actor)
{
    if (node) do {
        if (actor == node->actor) return 1;
        node = node->next;
    } while (node);
    return 0;
}

// Reads a token that switches something on.
#define READ_SWITCH(token) (CutsceneCommand__ReadOptionalToken(self, token) && self->intValue)

// Finds the actor named by the last token, or makes it, and prepares it for the cutscene. "tak" is the player.
CActor* CutsceneCommand__AcquireActor(CutsceneCommand* self)
{
    char name[32];
    char type[100];
    char model[100];
    CActor* actor;
    strncpy(name, self->stringValue, sizeof(name));
    name[31] = 0;
    if (!strcasecmp(name, "tak")) {
        CAvatar* tak = gWorld->GetPlayer(0);
        ((AvatarMode_36B3A0*)tak->modes[AVATAR_MODE_1])->active = 1;
        actor = tak;
        if (READ_SWITCH(kToken_RestoreToStartPos)) self->flags |= kCommand_RestoreStartPos;
        if (READ_SWITCH(kToken_ShowThwark)) self->flags |= kCommand_ShowThwark;
        if (READ_SWITCH(kToken_ShowBolas)) self->flags |= kCommand_ShowBolas;
        if (READ_SWITCH(kToken_ShowDreamshaker)) self->flags |= kCommand_ShowDreamshaker;
    } else {
        if (!CutsceneCommand__ExpectToken(self, kToken_New, kToken_Any, kToken_Any)) return 0;
        if (self->intValue == 1) {
            if (!CutsceneCommand__ExpectToken(self, kToken_EnvName, kToken_Any, kToken_Any)) return 0;
            strcpy(type, self->stringValue);
            if (!CutsceneCommand__ExpectToken(self, kToken_ModelName, kToken_Any, kToken_Any)) return 0;
            strcpy(model, self->stringValue);
            char path[100] = "";
            if (CutsceneCommand__ReadOptionalToken(self, kToken_AlternateLoadPath)) strcpy(path, self->stringValue);
            actor = CreateActor(type, model, path, "", &lbl_803D613C, -1, 0.0f);
            if (actor) {
                strcpy(actor->ts->info->name, name);
                actor->Actor_v11(1);
                if (actor->ts->skeleton != 0 && strcasecmp(type, "simple")) {
                    char motion[200];
                    sprintf(motion, "Environ\\%s\\%s.mdb", type, type);
                    CActor__LoadMotion((char*)actor, motion, "", 0xFFFF, 0, 0xFFFF);
                }
                ts_Actor* ts = actor->ts;
                if (ts->model->flags & 0x100) ts->lightMask |= 7;
            }
            if (READ_SWITCH(kToken_Shadow)) {
                CutsceneCommand__ExpectToken(self, kToken_Radius, kToken_Any, kToken_Any);
                if (actor) {
                    float radius = self->floatValue;
                    CSimple__AddShadow(actor, radius, radius);
                }
                CutsceneCommand__ExpectToken(self, kToken_Alpha, kToken_Any, kToken_Any);
                if (actor) {
                    CSimple__SetShadowAlpha((char*)actor, self->floatValue);
                    CSimple__HideShadow(actor, 1);
                }
            }
            if (CutsceneCommand__ReadOptionalToken(self, kToken_AlphaSort) && actor && self->intValue) actor->ts->flags |= 8;
            if (CutsceneCommand__ReadOptionalToken(self, kToken_NoReceiveShadows) && actor && self->intValue) actor->ts->state |= 0x80;
            self->flags |= kCommand_NewActor;
        } else {
            actor = (CActor*)CActorMgr__FindSimpleByName(name);
            if (READ_SWITCH(kToken_RestoreToBasePose)) self->flags |= kCommand_RestoreBasePose;
            if (READ_SWITCH(kToken_RestoreToStartPos)) self->flags |= kCommand_RestoreStartPos;
        }
        if (CutsceneCommand__ReadOptionalToken(self, kToken_AdditiveRender) && actor && self->intValue) Instance__SetHolographic(actor->ts, 1);
        if (CutsceneCommand__ReadOptionalToken(self, kToken_OverrideBoundingRadius)) {
            if (!actor) return 0;
            float radius = self->floatValue;
            if (radius != 0.0f) {
                ((CSimple*)actor)->boundingRadius = radius;
                CSimple__UpdateInstanceBounds((char*)actor);
                self->radiusOverridden = 1;
            }
        }
    }
    if (!actor) return 0;
    CEventDispatcher__SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_CUTSCENE_BEGIN, 0, 0, actor);
    Instance__SetScriptPaused(actor->ts, 1, -1);
    if ((self->player->flags ^ kCutscene_AtPlayer) & kCutscene_AtPlayer) {
        int found = Contains(gActorMgr->protagonists.head, actor);
        if (found) {
            self->flags |= kCommand_WasProtagonist;
            CProtagonist__DisableCollision(actor);
        }
    }
    if (IsType(actor, kClass_Simple)) {
        CSimple* simple = (CSimple*)actor;
        if (simple->envActive) self->flags |= kCommand_WasEnvActive;
        simple->envActive = 1;
        simple->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(simple);
        if (IsType(simple, kClass_Floater)) {
            if (simple->Simple_v54()) self->flags |= kCommand_WasImmobile;
            CFloater__SetStationary(simple, 1);
        }
    }
    self->oldLightSource = actor->light.source;
    if (self->player->flags & kCutscene_NoActorLight) {
        CActor__SetLightSource(actor, 0);
    } else {
        actor->light.baseAmbient = SceneLights__GetAmbientColor();
        CActor__SetLightSource(actor, 1);
    }
    return actor;
}

// The address is added up in this order in the original.
static inline void SetCameraMode(int player, int type)
{
    int mgr = player * sizeof(CCameraMgr);
    mgr += (int)gCameraMgr;
    ((CCameraMgr*)mgr)->SetMode(type);
}

// Makes one of the two cameras of a cutscene the current one: kCommand_PathCamera or kCommand_GeneralCamera.
void CutsceneCommand__SelectCamera(CutsceneCommand* self, int camera)
{
    switch (camera) {
    case kCommand_GeneralCamera:
        SetCameraMode(self->player->unk_64, kGeneralCam);
        break;
    case kCommand_PathCamera:
        SetCameraMode(self->player->unk_64, kPathCam);
        break;
    }
    self->flags = (self->flags & ~kCommand_CameraMask) | camera;
}

static inline Quat& Rot(CutsceneCommand* c) { return c->rot; }

// Reads the curves at the time t. An actor that is linked to another one then takes the place of the bone.
void CutsceneCommand__EvaluateTracks(CutsceneCommand* self, float t)
{
    for (int i = 0; i < self->numTracks; i++) {
        CutsceneTrack* track = &self->tracks[i];
        float v = EvaluateCurve(&track->reader, lbl_80390E60[track->channel], t);
        switch (self->tracks[i].channel) {
        case kChannel_TranslateX: self->pos.x = v; break;
        case kChannel_TranslateY: SetY(self->pos, v); break;
        case kChannel_TranslateZ: SetZ(self->pos, v); break;
        case kChannel_RotateX: Rot(self).x = v; break;
        case kChannel_RotateY: Rot(self).y = v; break;
        case kChannel_RotateZ: Rot(self).z = v; break;
        case kChannel_RotateW: Rot(self).w = v; break;
        case kChannel_ScaleX: self->scale.x = v; break;
        case kChannel_ScaleY: SetY(self->scale, v); break;
        case kChannel_ScaleZ: SetZ(self->scale, v); break;
        case kChannel_Opacity: self->alpha = Min(Max(v, 0.0f), 1.0f); break;
        case kChannel_FocalLength: self->focalLength = v; break;
        case kChannel_VerticalAperture: self->verticalAperture = v; break;
        case kChannel_HorizontalAperture: self->horizontalAperture = v; break;
        case kChannel_ColorRed: self->color.x = v; break;
        case kChannel_ColorGreen: self->color.y = v; break;
        case kChannel_ColorBlue: self->color.z = v; break;
        }
    }
    if (self->type == kCommand_Actor && self->linkParent) {
        Mtx44 bone;
        GetBoneMatrix(self->linkParent->actor, self->linkBone, &bone);
        Vec3f pos = bone.Transform(self->linkOffset);
        self->pos = self->linkParent->actor->ts->mtx.Transform(pos);
    }
}

// Builds the world matrix: scale, rotation and position, then the parent, then the matrix of the whole cutscene.
void CutsceneCommand__UpdateMatrix(CutsceneCommand* self)
{
    self->world = *CutsceneCommand__GetRotationMatrix(self);
    self->world.SetPos(self->pos);
    self->world.PreScale(self->scale);
    if (self->parent) self->world.Mul(self->world, self->parent->world);
    self->world.Mul(self->world, OFF(Mtx44, self->player, 0xBC));
}

static inline Vec3f SetRotated(Vec3f& out, const Vec3f& v, const Mtx44& m)
{
    out.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
            v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
            v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return out;
}

// Direction of a directional light from its rotation.
void CutsceneCommand__UpdateLightDirection(CutsceneCommand* self)
{
    CutsceneCommand__UpdateMatrix(self);
    if (!lbl_80405B6C) {
        lbl_803BF138.Set(0.0f, 0.0f, -1.0f);
        lbl_80405B6C = 1;
    }
    SetRotated(self->pos, lbl_803BF138, self->world);
}

// Links an actor command to a bone of the actor of another command; parent 0 ends the link.
void CutsceneCommand__LinkToBone(CutsceneCommand* self, CutsceneCommand* parent, U8 bone, const Vec3f* offset)
{
    self->linkParent = parent;
    self->linkBone = bone;
    self->linkOffset = *offset;
}

// Reads the path of the camera; 0 when there is no such path.
int CutsceneCommand__ReadPath(CutsceneCommand* self)
{
    if (!CutsceneCommand__ExpectToken(self, kToken_Path, kToken_Any, kToken_Any)) return 0;
    int found = 0;
    if (self->type == kCommand_Camera) found = PathCamera__SetPath(self->pathCamera, self->stringValue);
    if (!found) return 0;
    return 1;
}

}
