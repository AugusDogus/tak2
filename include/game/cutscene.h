#ifndef GAME_CUTSCENE_H
#define GAME_CUTSCENE_H
// The commands of a cutscene script: an actor, camera, light, effect or sound that takes part, with its events and curves.
// CutscenePlayer (level.h) runs them.
#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/quat.h"
#include "game/check.h"
#include "game/level.h"
#include "game/path.h"
#include "game/script.h"

class CActor;
class PathCamera;
class GeneralCamera;
class FollowCamera;
struct DatabaseFile;
struct WaterSignal;

// CutsceneCommand::type; the comments are the keywords of the script (kCutsceneKeywords).
enum CutsceneCommandType {
    kCommand_File = 1,              // file, the header of the script
    kCommand_Actor = 2,             // MainCharacter, EnvironmentalActor
    kCommand_Instance = 3,          // no keyword
    kCommand_Camera = 4,            // Camera
    kCommand_ParticleEmitter = 5,   // ParticleEmitter
    kCommand_ParticleEffect = 6,    // ParticleEffect
    kCommand_Light = 7,             // light
    kCommand_Distortion = 8,        // distortion
    kCommand_MotionBlur = 9,        // MotionBlur
    kCommand_Sound = 10,            // sound
    kCommand_DummyParent = 11,      // DummyParent
    kCommand_Trigger = 12,          // Trigger
    kCommand_Fade = 13,             // FadeDuringCutScene
    kCommand_ActorLink = 14         // ActorLink
};

// Tokens of the script, with the names of kCutsceneTokens. Each is followed by an integer, a float or a string.
enum CutsceneToken {
    kToken_Any = -1,
    kToken_Type = 0x00,
    kToken_Version = 0x01,
    kToken_Count = 0x02,
    kToken_AtLabel = 0x03,
    kToken_Label = 0x04,
    kToken_Start = 0x05,
    kToken_Length = 0x06,
    kToken_Time = 0x07,
    kToken_End = 0x08,
    kToken_EventType = 0x09,
    kToken_Distance = 0x0A,
    kToken_Speed = 0x0B,
    kToken_Path = 0x0C,
    kToken_Name = 0x0D,
    kToken_New = 0x0E,
    kToken_EnvName = 0x0F,
    kToken_ModelName = 0x10,
    kToken_Animation = 0x11,        // kfm
    kToken_Target = 0x12,
    kToken_Index = 0x13,
    kToken_Parent = 0x14,
    kToken_CurveCount = 0x15,
    kToken_CurveType = 0x16,
    kToken_Curve = 0x17,
    kToken_X = 0x18,
    kToken_Y = 0x19,
    kToken_Z = 0x1A,
    kToken_W = 0x1B,
    kToken_Effect = 0x1C,
    kToken_Sound = 0x1D,
    kToken_Loop = 0x1E,
    kToken_FocalLength = 0x1F,
    kToken_VerticalAperture = 0x20,
    kToken_HorizontalAperture = 0x21,
    kToken_RotationType = 0x22,
    kToken_Settings = 0x23,
    kToken_LightType = 0x24,
    kToken_Red = 0x25,
    kToken_Green = 0x26,
    kToken_Blue = 0x27,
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

// CutsceneTokenDef::type and CutsceneCommand::valueType
enum CutsceneValueType {
    kTokenValue_Int = 0,
    kTokenValue_Float = 1,
    kTokenValue_String = 2
};

struct CutsceneTokenDef {
    GP(const char) name;
    S32 token;                      // CutsceneToken
    S32 type;                       // CutsceneValueType
};
SIZE_CHECK(CutsceneTokenDef, 0xC);

struct CutsceneKeyword {
    GP(const char) name;
    S32 type;                       // CutsceneCommandType
};
SIZE_CHECK(CutsceneKeyword, 0x8);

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

// Values that a curve can drive, with the names of kCutsceneChannelNames.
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

// CutsceneCommand::flags. The script gives those of a light or a fade.
enum CutsceneCommandFlag {
    kCommandFlag_PathCamera = 0x1,      // the camera of the command that is in use
    kCommandFlag_GeneralCamera = 0x2,
    kCommandFlag_CameraMask = 0x3,
    kCommandFlag_RotateXZY = 0x4,
    kCommandFlag_RotateQuat = 0x8,      // rot is a quaternion, otherwise three angles in radians
    kCommandFlag_RotateZXY = 0x4000000,
    kCommandFlag_RotateMask = 0x400000C, // none of them: about x, then y, then z
    kCommandFlag_NewActor = 0x10,       // made for the cutscene, deleted after it
    kCommandFlag_WasStationary = 0x20,  // state of the actor before the cutscene
    kCommandFlag_WasProtagonist = 0x40,
    kCommandFlag_WasEnvActive = 0x80,
    kCommandFlag_Pooled = 0x100,        // one of CutscenePlayer::free
    kCommandFlag_Free = 0x200,          // not in use
    kCommandFlag_Updated = 0x400,       // in this frame
    kCommandFlag_AmbientLight = 0x800,
    kCommandFlag_DirectionalLight = 0x1000,
    kCommandFlag_PointLight = 0x2000,
    kCommandFlag_LightMask = 0x3800,
    kCommandFlag_RestoreBasePose = 0x4000,
    kCommandFlag_Started = 0x8000,
    kCommandFlag_RestoreStartPos = 0x10000,
    kCommandFlag_Shown = 0x20000,       // set and cleared by CutsceneCommand__SetHidden
    kCommandFlag_ShowThwark = 0x400000,
    kCommandFlag_ShowBolas = 0x800000,
    kCommandFlag_ShowDreamshaker = 0x1000000,
    kCommandFlag_AtPlayer = 0x8000000,  // positions are relative to the player
    kCommandFlag_Animated = 0x10000000,
    kCommandFlag_AnimationLoops = 0x20000000,
    kCommandFlag_HasPosition = 0x40000000, // the script gave a position
    kCommandFlag_HasRotation = 0x80000000,
    // Of a fade, see Scene__SetFadeColor
    kCommandFlag_FadeBlendMask = 0xC0000,       // blend mode of the overlay, 0 to 3
    kCommandFlag_FadeBlend1 = 0x40000,
    kCommandFlag_FadeBlend2 = 0x80000,
    kCommandFlag_FadeUnderBucket = 0x100000,
    kCommandFlag_FadeBeforeParticles = 0x200000 // otherwise the particles are covered too
};

// Curve that drives one channel of a command.
struct CutsceneTrack {
    S32 channel;                    // CutsceneChannel
    KeyCurveReader reader;          // 0x04

    ~CutsceneTrack() {}
};
SIZE_CHECK(CutsceneTrack, 0x3C);

#define kNever 3.39e38f             // CutsceneCommand::nextTime after the last event

// One command of a cutscene script (name descriptive).
struct CutsceneCommand {
    S32 unk_00;
    GP(CutsceneCommand) next;       // 0x04
    GP(CutscenePlayer) player;      // 0x08
    S32 index;                      // 0x0C, -1 for none
    S32 parentIndex;                // 0x10, -1 for none
    GP(CutsceneCommand) parent;     // 0x14, pos and rot are relative to it
    S32 type;                       // 0x18, CutsceneCommandType
    GP(const char) typeName;        // 0x1C
    union {                         // 0x20, next token of the script
        GP(const char) script;
        GP(S32) scriptInts;
        GP(F32) scriptFloats;
    };
    GP(const char) scriptEnd;       // 0x24, not used
    GP(CActor) actor;               // 0x28, for a camera the actor it looks at
    GP(ts_Actor) instance;          // 0x2C, of kCommand_Instance
    GP(PathCamera) pathCamera;      // 0x30
    GP(GeneralCamera) generalCamera; // 0x34
    GP(FollowCamera) followCamera;  // 0x38
    S32 handle;                     // 0x3C, id of the Emitter, or index of the light
    GP(WaterSignal) waves[2];       // 0x40, of kCommand_Distortion
    F32 animationStart;             // 0x48, seconds
    S16 lastFrame;                  // 0x4C, of the animation
    GP(CutsceneCommand) linkChild;  // 0x50, of kCommand_ActorLink
    GP(CutsceneCommand) linkParent; // 0x54, the actor follows a bone of the actor of this command
    U8 linkBone;                    // 0x58, 0xFF for none
    Vec3f linkOffset;               // 0x5C, in the space of the bone
    Vec3f pos;                      // 0x68, of a directional light its direction
    Quat rot;                       // 0x74, see kCommandFlag_RotateQuat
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
    S32 oldLightSource;             // 0x118, ActorLight::source before the cutscene
    Vec4f oldFadeColor;             // 0x11C, of the scene, for kCommand_Fade
    S32 oldFadeMode;                // 0x12C
    U32 flags;                      // 0x130, CutsceneCommandFlag
    // The last token
    char tokenName[100];            // 0x134
    S32 token;                      // 0x198, CutsceneToken
    S32 valueType;                  // 0x19C, CutsceneValueType
    S32 intValue;                   // 0x1A0
    F32 floatValue;                 // 0x1A4
    char stringValue[100];          // 0x1A8
    S32 event;                      // 0x20C, CutsceneEvent
    S32 radiusOverridden;           // 0x210, the actor has a bounding radius from the script
    GP(CutsceneTrack) tracks;       // 0x214
    S32 maxTracks;                  // 0x218
    S32 numTracks;                  // 0x21C

    CutsceneCommand();              // 0x80033B20
    ~CutsceneCommand();             // 0x80033B54

    // The colour with the word that follows it; the reader sets w.
    const Vec4f& ColorWord() const { return *(const Vec4f*)(const void*)&color; }
};
SIZE_CHECK(CutsceneCommand, 0x220);
OFFSET_CHECK(CutsceneCommand, linkOffset, 0x5C);
OFFSET_CHECK(CutsceneCommand, pos, 0x68);
OFFSET_CHECK(CutsceneCommand, startPos, 0x90);
OFFSET_CHECK(CutsceneCommand, world, 0xD4);
OFFSET_CHECK(CutsceneCommand, nextTime, 0x114);
OFFSET_CHECK(CutsceneCommand, flags, 0x130);
OFFSET_CHECK(CutsceneCommand, token, 0x198);
OFFSET_CHECK(CutsceneCommand, stringValue, 0x1A8);
OFFSET_CHECK(CutsceneCommand, tracks, 0x214);

extern "C" {
extern S32 kNumCutsceneKeywords;            // keywords of the command types (cutscene_tables.h)
extern S32 kNumCutsceneTokens;              // tokens
extern GP(const char) kCutsceneChannelNames[20];     // names of the channels
extern GP(DatabaseFile) gCutsceneFile;       // file of the running cutscene when it has animations
extern S32 gNumKeyCurveTables;              // used elements of gKeyCurveTables
extern Color kCinemaBarColor;               // black
extern Color kCutsceneFadeColor;            // white
int CutsceneCommand__ExpectToken(CutsceneCommand* self, int a, int b, int c);
}

// Reads the next token, 0 if it is another one.
static inline int ReadToken(CutsceneCommand* self, int token) { return CutsceneCommand__ExpectToken(self, token, kToken_Any, kToken_Any); }

#endif
