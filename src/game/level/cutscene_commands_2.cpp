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
extern Mtx44 lbl_803BF0F8;              // result of fn_80038754
extern S32 lbl_80405B68;                // set when it was used
extern Vec3f lbl_803BF138;              // direction of a light that is not turned
extern S32 lbl_80405B6C;                // set when it has its value

// Readers of the arguments of an event; 0 when the script has something else.
int ReadEvent(CutsceneCommand*) asm("fn_8003A998");
int ReadCurve(CutsceneCommand*) asm("fn_8003A0A0");
int ReadPosition(CutsceneCommand*) asm("fn_8003A27C");
int ReadRotation(CutsceneCommand*) asm("fn_8003A328");
int ReadScale(CutsceneCommand*) asm("fn_8003A3F8");
int ReadColor(CutsceneCommand*) asm("fn_8003A498");
int ReadToken(CutsceneCommand*, int) asm("fn_8003A6E0");
const char* TokenName(CutsceneCommand*, int token) asm("fn_8003A928");
int SetHidden(CutsceneCommand*, int hide) asm("fn_8003A534");       // also the commands that have it as parent
void FitTrackToCamera(CutsceneCommand*, CutsceneTrack*, int start) asm("fn_80035030");
CutsceneCommand* FindActorCommand(CutscenePlayer*, const char* name) asm("fn_8003BD30");
void SetFade(Scene*, Vec4f color, int flags) asm("fn_8003AA34");

void SetCameraEye(GeneralCamera*, const Vec3f&) asm("fn_80217548");
void SetCameraLook(GeneralCamera*, const Vec3f&) asm("fn_80217520");
void SetCameraUp(GeneralCamera*, const Vec3f&) asm("fn_80217568");
int SetCameraDir(GeneralCamera*, const Vec3f&) asm("fn_802174F8");
float EvaluateCurve(KeyCurveReader*, const char* name, float t) asm("fn_801C6F94");
int GetBoneMatrix(CActor*, int bone, Mtx44* out) asm("fn_8023BCA4");
int PlaySoundAt(const char* name, const Vec3f* pos, int, int) asm("fn_801C0A78");
CSimple* CreateActor(const char* type, const char* model, const char* path, const char* script, const Vec3f* pos, int visibilitySet,
                     float yaw) asm("fn_80099780");

int fn_80035ED8(CutsceneCommand* self, float t);
int fn_800368D8(CutsceneCommand* self, float t);
int fn_80036D00(CutsceneCommand* self, float t);
int fn_80037118(CutsceneCommand* self, float t);
int fn_800372CC(CutsceneCommand* self, float t);
int fn_80037550(CutsceneCommand* self, float t);
int fn_80037998(CutsceneCommand* self, float t);
int fn_80037A74(CutsceneCommand* self, float t);
int fn_80037B30(CutsceneCommand* self, float t);
int fn_80037CC0(CutsceneCommand* self, float t);
int fn_80037F38(CutsceneCommand* self, float t);
int fn_8003804C(CutsceneCommand* self, float t);
int fn_8003815C(CutsceneCommand* self, float t);
void fn_80038370(CutsceneCommand* self);
int fn_80038374(CutsceneCommand* self, int a, int b, int c);
int fn_800384C4(CutsceneCommand* self, int token);
int fn_80038530(CutsceneCommand* self);
void fn_800385A8(CutsceneCommand* self);
int fn_80038620(CutsceneCommand* self);
void fn_80039578(CutsceneCommand* self, int camera);
void fn_80039688(CutsceneCommand* self, float t);
void fn_800399C8(CutsceneCommand* self);
void fn_80039F18(CutsceneCommand* self);
int fn_8003A02C(CutsceneCommand* self);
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
int fn_80035A74(CutsceneCommand* self)
{
    int done = 0;
    char* start = self->script;
    do {
        fn_800385A8(self);
        if (self->nextTime == kNever) {
            done = 1;
        } else if (ReadEvent(self) && self->event == kEvent_Start) {
            fn_800384C4(self, kToken_SoundType);
            if (fn_80038374(self, kToken_Sound, kToken_Any, kToken_Any) && strstr(self->stringValue, ".wav")) {
                done = 1;
                strcpy(self->player->movie, self->stringValue);
            }
        }
    } while (!done);
    self->script = start;
    return fn_80038530(self);
}

// Reads a trigger.
int fn_80035B58(CutsceneCommand* self) { return fn_80038530(self); }

// Reads a dummy parent.
int fn_80035B78(CutsceneCommand* self)
{
    self->pos.Set(0.0f, 0.0f, 0.0f);
    self->rot.Set(0.0f, 0.0f, 0.0f, 1.0f);
    self->scale.Set(1.0f, 1.0f, 1.0f);
    return fn_80038530(self);
}

// Reads a fade and saves the one that is on the screen.
int fn_80035BE0(CutsceneCommand* self)
{
    fn_8029D2B0(ScreenScene(), &self->oldFade, &self->oldFadeMode);
    ReadColor(self);
    Vec4f color = self->ColorWord();    // never used
    color.w = 0.0f;
    if (fn_80038374(self, kToken_FadeAlpha, kToken_Any, kToken_Any)) color.w = self->floatValue;
    if (fn_80038374(self, kToken_Settings, kToken_Any, kToken_Any)) self->flags |= self->intValue;
    return fn_80038530(self);
}

// Reads an actor link.
int fn_80035CB0(CutsceneCommand* self) { return fn_80038530(self); }

// Brings a command, and its parent before it, to the time t. After an error in an event it goes on with the next one.
int fn_80035CD0(CutsceneCommand* self, float t)
{
    CutsceneCommand* parent = self->parent;
    if (parent) {
        if (!IsUpdated(parent)) fn_80035CD0(parent, t);
    }
    self->flags |= kCommand_Updated;
    int ok;
    switch (self->type) {
    case kCommand_Actor: ok = fn_80035ED8(self, t); break;
    case kCommand_Object: ok = fn_800368D8(self, t); break;
    case kCommand_Camera: ok = fn_80036D00(self, t); break;
    case kCommand_ParticleEmitter: ok = fn_80037118(self, t); break;
    case kCommand_ParticleEffect: ok = fn_800372CC(self, t); break;
    case kCommand_Light: ok = fn_80037550(self, t); break;
    case kCommand_Distortion: ok = fn_80037998(self, t); break;
    case kCommand_MotionBlur: ok = fn_80037A74(self, t); break;
    case kCommand_Sound: ok = fn_80037B30(self, t); break;
    case kCommand_Trigger: ok = fn_80037CC0(self, t); break;
    case kCommand_DummyParent: ok = fn_80037F38(self, t); break;
    case kCommand_Fade: ok = fn_8003804C(self, t); break;
    case kCommand_ActorLink: ok = fn_8003815C(self, t); break;
    default: return 0;
    }
    if (!ok) fn_800385A8(self);
    return ok;
}

// Actor: starts animations, places the actor and sets its frame from the time of the cutscene.
int fn_80035ED8(CutsceneCommand* self, float t)
{
    if (!(self->flags & kCommand_Started)) {
        self->flags |= kCommand_Started;
        CActor* actor = self->actor;
        if (IsType(actor, kClass_Avatar)) {
            CAvatar* avatar = (CAvatar*)actor;
            fn_8026F9B8(avatar->ts, 0);
            if (self->flags & kCommand_ShowThwark) fn_8023BD50((char*)avatar, avatar->thwarkBone, 1);
            if (self->flags & kCommand_ShowBolas) fn_8023BD50((char*)avatar, avatar->bolasBone, 1);
            if (self->flags & kCommand_ShowDreamshaker) fn_8023BD50((char*)avatar, avatar->dreamshakerBone, 1);
        }
    }
    Vec3f oldPos = self->actor->pos;
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Animation: {
            if (!fn_80038374(self, kToken_Animation, kToken_Any, kToken_Any)) return 0;
            int found = 0;
            int i;
            // The animations of the cutscene first, then those of the actor.
            for (int slot = 1; slot >= 0; slot--) {
                fn_8026F9B8(self->actor->ts, slot);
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
            if (!fn_80038374(self, kToken_Loop, kToken_Any, kToken_Any)) return 0;
            if (i != -1) {
                int flags = 0x20;
                if (self->intValue) flags = 0x20 | kAnimKeepFrame;
                if (IsType(self->actor, kClass_Simple)) flags |= 0x400;
                fn_8023B800((char*)self->actor, i, flags, 0, 0, 0);
                self->flags |= kCommand_Animated;
                if (flags & kAnimKeepFrame) self->flags |= kCommand_AnimationLoops;
                self->lastFrame = fn_802AFEBC(self->actor->ts->players[0].next) - 1;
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
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    fn_800399C8(self);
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
    if (scale.x == 0.0f || scale.y == 0.0f || scale.z == 0.0f) fn_80275DE0(self->actor->ts);
    else if (self->flags & kCommand_Shown) fn_80275DD0(self->actor->ts);
    if (IsType(self->actor, kClass_Simple)) fn_80206BCC(self->actor, self->alpha);
    if (IsType(self->actor, kClass_Avatar)) ((CAvatar*)self->actor)->yaw = Yaw(self->actor->ts->mtx.Fwd());
    if ((self->flags & (kCommand_Animated | kCommand_AnimationLoops)) == kCommand_Animated) {
        S16 frame = (S16)((t - self->animationStart) * 30.0f);
        if (frame < 0) frame = 0;
        if (frame > (U16)self->lastFrame) frame = self->lastFrame;
        fn_802AFF60(&self->actor->ts->players[0], frame);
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
int fn_800368D8(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Animation: {
            if (!fn_80038374(self, kToken_Animation, kToken_Any, kToken_Any)) return 0;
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
            if (!fn_80038374(self, kToken_Loop, kToken_Any, kToken_Any)) return 0;
            fn_802A6700(self->object, i, 0, self->intValue ? kAnimKeepFrame : 0, -1);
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
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    fn_800399C8(self);
    self->object->mtx = self->world;
    self->object->UpdateBounds();
    return 1;
}

// Camera: flies along a path, or is placed by the curves and looks at the target actor if there is one.
int fn_80036D00(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Path:
            if (!fn_8003A02C(self)) return 0;
            fn_80039578(self, kCommand_PathCamera);
            break;
        case kEvent_Distance:
            if (!fn_80038374(self, kToken_Distance, kToken_Any, kToken_Any)) return 0;
            SetDistance(self->pathCamera, self->floatValue);
            break;
        case kEvent_Speed:
            if (!fn_80038374(self, kToken_Speed, kToken_Any, kToken_Any)) return 0;
            SetSpeed(self->pathCamera, self->floatValue);
            break;
        case kEvent_Target: {
            if (!fn_80038374(self, kToken_Target, kToken_Any, kToken_Any)) return 0;
            CActor* target = (CActor*)fn_801D5A28(self->stringValue);
            self->actor = target;
            if (target) self->pathCamera->look = target->ts;
            break;
        }
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            fn_80039578(self, kCommand_GeneralCamera);
            break;
        case kEvent_Position:
            if (!ReadPosition(self)) return 0;
            break;
        case kEvent_Rotation:
            if (!ReadRotation(self)) return 0;
            break;
        case kEvent_Lens:
            if (!fn_80038374(self, kToken_FocalLength, kToken_Any, kToken_Any)) return 0;
            self->focalLength = self->floatValue;
            if (!fn_80038374(self, kToken_VerticalAperture, kToken_Any, kToken_Any)) return 0;
            self->verticalAperture = self->floatValue;
            if (!fn_80038374(self, kToken_HorizontalAperture, kToken_Any, kToken_Any)) return 0;
            self->horizontalAperture = self->floatValue;
            if (!fn_80038620(self)) return 0;
            if (!strcasecmp(self->player->name, "soundtest")) self->flags &= ~kCommand_RotateMask;
            break;
        default:
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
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
    fn_80039688(self, t);
    fn_800399C8(self);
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
int fn_80037118(CutsceneCommand* self, float t)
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
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    fn_800399C8(self);
    return 1;
}

// Particle effect: one of the three splashes or an effect by its name.
int fn_800372CC(CutsceneCommand* self, float t)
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
            if (!fn_80038374(self, kToken_Effect, kToken_Any, kToken_Any)) return 0;
            char* name = self->stringValue;
            if (!strcasecmp(name, "SplashBig"))
                fn_80088880(gWorld->splashes, 0, &self->pos);
            else if (!strcasecmp(name, "SplashMedium"))
                fn_80088880(gWorld->splashes, 1, &self->pos);
            else if (!strcasecmp(name, "SplashSmall"))
                fn_80088880(gWorld->splashes, 2, &self->pos);
            else
                ParticleEffect_Spawn(name, &self->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            break;
        }
        default:
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    return 1;
}

// Light: the first ambient and the first directional light of a cutscene replace those of the level.
int fn_80037550(CutsceneCommand* self, float t)
{
    if (!(self->flags & kCommand_Started)) {
        self->flags |= kCommand_Started;
        if (lbl_803D617C.IsActive()) lbl_803D617C.enabled = 0;
        if ((self->flags & kCommand_AmbientLight) && !(self->player->flags & kCutscene_AmbientChanged)) {
            fn_8028B0F4();
            self->player->flags |= kCutscene_AmbientChanged;
            SceneLights__SetAmbientColor(&self->color);
        }
        if ((self->flags & kCommand_DirectionalLight) && !(self->player->flags & kCutscene_LightsReplaced)) {
            fn_8028B144();
            self->player->flags |= kCutscene_LightsReplaced;
        }
        switch (self->flags & kCommand_LightMask) {
        case kCommand_AmbientLight:
            SceneLights__SetAmbientColor(&self->color);
            break;
        case kCommand_DirectionalLight: {
            fn_80039F18(self);
            HwLight light;
            light.pos = self->pos;
            light.color = self->color;
            light.flags = kHwLight_On | kHwLight_Directional;
            self->handle = fn_8028AD28(&light);
            break;
        }
        case kCommand_PointLight: {
            HwLight light;
            light.pos = self->pos;
            light.color = self->color;
            light.flags = kHwLight_On | kHwLight_Point;
            self->handle = fn_8028AD28(&light);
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
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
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
            fn_80039F18(self);
            fn_8028AE7C(self->handle, &self->pos);
            fn_8028AF88(self->handle, &self->color);
            break;
        case kCommand_PointLight:
            fn_8028AE7C(self->handle, &self->pos);
            fn_8028AF88(self->handle, &self->color);
            break;
        }
    }
    return 1;
}

// Distortion of the screen: scale.x is the amplitude of both waves, scale.y goes to fn_802F8988.
int fn_80037998(CutsceneCommand* self, float t)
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
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    DistortionWave* wave = self->waves[0];
    wave->amplitude = self->scale.x;
    float amplitude = self->scale.x;
    self->waves[1]->amplitude = amplitude;
    fn_802F8988(self->scale.y);
    return 1;
}

// Motion blur: the display reads its strength from scale.x.
int fn_80037A74(CutsceneCommand* self, float t)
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
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    return 1;
}

// Sound: sound_type 1 plays it without a place. A .wav is left out here, see fn_80035A74.
int fn_80037B30(CutsceneCommand* self, float t)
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
            if (fn_800384C4(self, kToken_SoundType)) flat = self->intValue == 1;
            if (!fn_80038374(self, kToken_Sound, kToken_Any, kToken_Any)) return 0;
            char* name = self->stringValue;
            if (!strstr(name, ".wav")) {
                if (flat) fn_801C0974(name, 0);
                else PlaySoundAt(name, &self->pos, 0, 0);
            }
            break;
        }
        default:
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    return 1;
}

// Trigger: sends an event to all actors, to the level script or to one actor, whose AI script it wakes up.
int fn_80037CC0(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Start: {
            if (!fn_80038374(self, kToken_TriggerEvent, kToken_Any, kToken_Any)) return 0;
            int event;
            if (!strcasecmp(self->stringValue, "go")) event = EVENT_TO_ACTORS | EVENT_GO;
            else if (!strcasecmp(self->stringValue, "stop")) event = EVENT_TO_ACTORS | EVENT_STOP;
            else if (!strcasecmp(self->stringValue, "explode")) event = EVENT_TO_ACTORS | 0x10C;
            else if (!strcasecmp(self->stringValue, "credits")) event = EVENT_TO_LEVEL | 0x10F;
            else if (!strcasecmp(self->stringValue, "levelgo")) event = EVENT_TO_LEVEL | 0x149;
            else if (!strcasecmp(self->stringValue, "levelstop")) event = EVENT_TO_LEVEL | 0x14A;
            else return 0;
            if (!fn_80038374(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            if (!strcasecmp(self->stringValue, "all")) {
                CEventDispatcher_Send((char*)&gEvents, event, 0, 0, 0);
            } else if (event == (EVENT_TO_LEVEL | 0x149) || event == (EVENT_TO_LEVEL | 0x14A)) {
                CEventDispatcher_Send((char*)&gEvents, event, 0, 0, 0);
            } else if (!strcasecmp(self->stringValue, "level")) {
                event &= 0xFFFF;
                CEventDispatcher_Send((char*)&gEvents, event | EVENT_TO_LEVEL, 0, 0, 0);
            } else {
                CActor* actor = (CActor*)fn_801D5A28(self->stringValue);
                if (!actor) return 0;
                ts_Actor* ts = actor->ts;
                ts_Thread* ai = ts->threads[TS_THREAD_AI];
                if (ai && (ai->flags & TS_PAUSED)) fn_8026F95C(ts, 0, -1);
                CEventDispatcher_SendTo(&gEvents, event, 0, 0, actor);
            }
            break;
        }
        default:
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    return 1;
}

// Dummy parent: only its matrix is used, by other commands.
int fn_80037F38(CutsceneCommand* self, float t)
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
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    fn_800399C8(self);
    return 1;
}

// Fade: covers the screen with the colour, as far as alpha says.
int fn_8003804C(CutsceneCommand* self, float t)
{
    while (self->nextTime <= t) {
        if (!ReadEvent(self)) return 0;
        switch (self->event) {
        case kEvent_Curve:
            if (!ReadCurve(self)) return 0;
            break;
        default:
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    Vec4f color = self->ColorWord();
    color.w = self->alpha;
    SetFade(ScreenScene(), color, self->flags);
    return 1;
}

// Actor link: ties the actor of one command to a bone of the actor of another. Showing the link command makes the tie.
int fn_8003815C(CutsceneCommand* self, float t)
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
            if (!fn_80038374(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            char* name = self->stringValue;
            self->linkChild = FindActorCommand(self->player, name);
            if (!self->linkChild) return 0;
            if (!fn_80038374(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            self->linkParent = FindActorCommand(self->player, name);
            if (!self->linkParent) {
                self->linkChild = 0;
                return 0;
            }
            if (!fn_80038374(self, kToken_Name, kToken_Any, kToken_Any)) return 0;
            self->linkBone = CActor_GetBoneMatrixAlt(self->linkParent->actor, name);
            if (self->linkBone == 0xFF) {
                self->linkChild = 0;
                return 0;
            }
            if (!fn_80038374(self, kToken_X, kToken_Any, kToken_Any)) return 0;
            self->linkOffset.x = self->floatValue;
            Vec3f* offset = &self->linkOffset;
            if (!fn_80038374(self, kToken_Y, kToken_Any, kToken_Any)) return 0;
            offset->y = self->floatValue;
            if (!fn_80038374(self, kToken_Z, kToken_Any, kToken_Any)) return 0;
            offset->z = self->floatValue;
            break;
        }
        default:
            fn_80038370(self);
            return 0;
        }
        if (!fn_80038530(self)) return 0;
    }
    fn_80039688(self, t);
    fn_800399C8(self);
    return 1;
}

// Called for an event that the command does not know; empty in this version of the game.
void fn_80038370(CutsceneCommand* self) {}

// Reads the next token, which has to be a, b or c; everything is accepted when a is kToken_Any. The text with the tokens that were
// expected is not shown in this version of the game.
int fn_80038374(CutsceneCommand* self, int a, int b, int c)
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
int fn_800384C4(CutsceneCommand* self, int token)
{
    char* start = self->script;
    if (!fn_80038374(self, kToken_Any, kToken_Any, kToken_Any)) return 0;
    if (self->token == token) return 1;
    self->script = start;
    return 0;
}

// Reads the time of the next event.
int fn_80038530(CutsceneCommand* self)
{
    if (!fn_80038374(self, kToken_Time, kToken_End, kToken_Any)) return 0;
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
void fn_800385A8(CutsceneCommand* self)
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
    fn_80038530(self);
}

// Reads the order of the rotations.
int fn_80038620(CutsceneCommand* self)
{
    if (!fn_80038374(self, kToken_RotationType, kToken_Any, kToken_Any)) return 0;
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
void fn_800386BC(CutsceneCommand* self, const Vec3f* angles)
{
    if (self->flags & kCommand_RotateQuat) {
        fn_8020F25C(&self->rot, angles->x * lbl_80406F8C, angles->y * lbl_80406F8C, angles->z * lbl_80406F8C);
    } else {
        self->rot.SetCopy(angles->x, angles->y, angles->z, 1.0f);
    }
}

// Matrix of the rotation. It is valid until the next call.
Mtx44* fn_80038754(CutsceneCommand* self)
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
        fn_8020FA64(&self->rot, &lbl_803BF0F8);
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
#define READ_SWITCH(token) (fn_800384C4(self, token) && self->intValue)

// Finds the actor named by the last token, or makes it, and prepares it for the cutscene. "tak" is the player.
CActor* fn_80038F14(CutsceneCommand* self)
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
        if (!fn_80038374(self, kToken_New, kToken_Any, kToken_Any)) return 0;
        if (self->intValue == 1) {
            if (!fn_80038374(self, kToken_EnvName, kToken_Any, kToken_Any)) return 0;
            strcpy(type, self->stringValue);
            if (!fn_80038374(self, kToken_ModelName, kToken_Any, kToken_Any)) return 0;
            strcpy(model, self->stringValue);
            char path[100] = "";
            if (fn_800384C4(self, kToken_AlternateLoadPath)) strcpy(path, self->stringValue);
            actor = CreateActor(type, model, path, "", &lbl_803D613C, -1, 0.0f);
            if (actor) {
                strcpy(actor->ts->info->name, name);
                actor->Actor_v11(1);
                if (actor->ts->skeleton != 0 && strcasecmp(type, "simple")) {
                    char motion[200];
                    sprintf(motion, "Environ\\%s\\%s.mdb", type, type);
                    fn_8023B708((char*)actor, motion, "", 0xFFFF, 0, 0xFFFF);
                }
                ts_Actor* ts = actor->ts;
                if (ts->model->flags & 0x100) ts->lightMask |= 7;
            }
            if (READ_SWITCH(kToken_Shadow)) {
                fn_80038374(self, kToken_Radius, kToken_Any, kToken_Any);
                if (actor) {
                    float radius = self->floatValue;
                    fn_8020B538(actor, radius, radius);
                }
                fn_80038374(self, kToken_Alpha, kToken_Any, kToken_Any);
                if (actor) {
                    fn_8020B614((char*)actor, self->floatValue);
                    fn_8020B5C8(actor, 1);
                }
            }
            if (fn_800384C4(self, kToken_AlphaSort) && actor && self->intValue) actor->ts->flags |= 8;
            if (fn_800384C4(self, kToken_NoReceiveShadows) && actor && self->intValue) actor->ts->state |= 0x80;
            self->flags |= kCommand_NewActor;
        } else {
            actor = (CActor*)fn_801D5A28(name);
            if (READ_SWITCH(kToken_RestoreToBasePose)) self->flags |= kCommand_RestoreBasePose;
            if (READ_SWITCH(kToken_RestoreToStartPos)) self->flags |= kCommand_RestoreStartPos;
        }
        if (fn_800384C4(self, kToken_AdditiveRender) && actor && self->intValue) Instance__SetHolographic(actor->ts, 1);
        if (fn_800384C4(self, kToken_OverrideBoundingRadius)) {
            if (!actor) return 0;
            float radius = self->floatValue;
            if (radius != 0.0f) {
                ((CSimple*)actor)->boundingRadius = radius;
                fn_80207E18((char*)actor);
                self->radiusOverridden = 1;
            }
        }
    }
    if (!actor) return 0;
    CEventDispatcher_SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_CUTSCENE_BEGIN, 0, 0, actor);
    fn_8026F95C(actor->ts, 1, -1);
    if ((self->player->flags ^ kCutscene_AtPlayer) & kCutscene_AtPlayer) {
        int found = Contains(gActorMgr->protagonists.head, actor);
        if (found) {
            self->flags |= kCommand_WasProtagonist;
            fn_80252418(actor);
        }
    }
    if (IsType(actor, kClass_Simple)) {
        CSimple* simple = (CSimple*)actor;
        if (simple->envActive) self->flags |= kCommand_WasEnvActive;
        simple->envActive = 1;
        simple->envActiveLocked = 1;
        CSimple_UpdateCollisionMask(simple);
        if (IsType(simple, kClass_Floater)) {
            if (simple->Simple_v54()) self->flags |= kCommand_WasImmobile;
            fn_801E3D78(simple, 1);
        }
    }
    self->oldLightSource = actor->light.source;
    if (self->player->flags & kCutscene_NoActorLight) {
        fn_8023C384(actor, 0);
    } else {
        actor->light.baseAmbient = fn_8028AC10();
        fn_8023C384(actor, 1);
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
void fn_80039578(CutsceneCommand* self, int camera)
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
void fn_80039688(CutsceneCommand* self, float t)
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
void fn_800399C8(CutsceneCommand* self)
{
    self->world = *fn_80038754(self);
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
void fn_80039F18(CutsceneCommand* self)
{
    fn_800399C8(self);
    if (!lbl_80405B6C) {
        lbl_803BF138.Set(0.0f, 0.0f, -1.0f);
        lbl_80405B6C = 1;
    }
    SetRotated(self->pos, lbl_803BF138, self->world);
}

// Links an actor command to a bone of the actor of another command; parent 0 ends the link.
void fn_8003A004(CutsceneCommand* self, CutsceneCommand* parent, U8 bone, const Vec3f* offset)
{
    self->linkParent = parent;
    self->linkBone = bone;
    self->linkOffset = *offset;
}

// Reads the path of the camera; 0 when there is no such path.
int fn_8003A02C(CutsceneCommand* self)
{
    if (!fn_80038374(self, kToken_Path, kToken_Any, kToken_Any)) return 0;
    int found = 0;
    if (self->type == kCommand_Camera) found = fn_800FF848(self->pathCamera, self->stringValue);
    if (!found) return 0;
    return 1;
}

}
