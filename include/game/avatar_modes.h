#ifndef GAME_AVATAR_MODES_H
#define GAME_AVATAR_MODES_H
// The modes of the avatar (on foot, swimming, on a rope, ...) and the states inside them. CAvatar holds one object of every
// mode; each frame the first mode that wants control gets it and picks one of its states.
#include "port/types.h"
#include "math/quat.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/actor.h"
#include "game/array.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/functor.h"
#include "game/query.h"
#include "game/surface_pairs.h"
#include "game/text.h"
#include "game/weapons.h"
#include "game/water_waves.h"
#include "game/avatar_tuning.h"

class BezierPath;
class CActor;
class CAvatar;
class CRope;
class CZipline;
class FloatingBody;
class Path;
struct BoardTrick;
struct Light;
struct TrickHold;

class AvatarState;
class AvatarModeMount;
class AvatarModeSwim;
class AvatarModeUpdraft;
class AvatarModeFloat;
class AvatarModeRope;
class AvatarModeLedge;
class AvatarModeZipline;
class AvatarModeInteract;
class AvatarModeBoard;
class AvatarModeRoam;
class AvatarBoardState;

// Buttons of AvatarInputMap, with the keys of the default mapping (descriptive names). L is the shift key.
enum AvatarInputId {
    AVATAR_INPUT_B = 0,
    AVATAR_INPUT_L_B = 1,
    AVATAR_INPUT_Y = 2,
    AVATAR_INPUT_L_Y = 3,
    AVATAR_INPUT_A = 4,                     // the jump
    AVATAR_INPUT_X = 5,                     // the action of the place
    AVATAR_INPUT_L_X = 6,
    AVATAR_INPUT_R = 7,
    AVATAR_INPUT_L_R = 8,
    AVATAR_INPUT_Z = 9
};

// Columns of AvatarInputMap::handlers.
enum AvatarInputEvent {
    AVATAR_INPUT_PRESSED = 0,
    AVATAR_INPUT_RELEASED = 1,
    AVATAR_INPUT_HELD = 2
};

// What an avatar state does with the pad (descriptive name). The dispatcher tests the button of each of the 19 inputs;
// an empty entry is ignored.
struct AvatarInputMap {
    GP(Functor) handlers[19][3];        // by AvatarInputId and AvatarInputEvent
    GP(StickFunctor) stick;             // 0xE4

    AvatarInputMap();                                   // 0x80119EA8, all null
};
SIZE_CHECK(AvatarInputMap, 0xE8);

// What the animal forms share (descriptive name): the area that a form cannot leave, and the totems that change the avatar into
// another animal.
struct AvatarItemUse {
    GP(BezierPath) boundary;            // of the area for the form, null for none
    GP(AvatarInputMap) inputs;          // 0x4
    GP(CAvatar) avatar;                 // 0x8
    S32 atTotem;                        // 0xC, a totem of another animal is near

    AvatarItemUse(CAvatar* avatar, AvatarInputMap* inputs); // 0x80154C30
};
SIZE_CHECK(AvatarItemUse, 0x10);

#ifdef UNIT_COPIES       // see game/unit.h
// Script callback of AvatarRegisterScriptMethod.
extern "C" inline void MemberFunctorCallback(ts_Actor* ts, int thread, ScriptMethod* method)
{
    if (method) method->Call(thread);
}
#endif

// Base of the avatar modes (descriptive name). A mode holds its states and tells the avatar which one runs.
class AvatarMode {
public:
    GP(CAvatar) avatar;
    // vtable pointer at 0x04

    AvatarMode(CAvatar* a) { avatar = a; }
    virtual void Init() {}                                                  // slot 0
    virtual void TuningChanged() {}                                         // slot 1, after the tunables were read again
    virtual int AcceptsStart(Vec3f* pos, float heading) { return 0; }       // slot 2, may it start here in this mode
    virtual void Place(Vec3f* pos, float heading) = 0;                          // slot 3
    virtual void Appear() = 0;                                          // slot 4, to slot 3 of the state
    virtual void UpdateAppear() = 0;                                          // slot 5, every frame, to slot 4 of the state
    virtual int WantsControl() = 0;                                             // slot 6, the first mode that says 1 becomes current
    virtual AvatarState* Begin() = 0;                                           // slot 7, returns the state that runs
    virtual void End() {}                                                   // slot 8, 0x801825B0
    virtual AvatarState* Continue() = 0;                                        // slot 9, Begin when the mode does not change
    virtual void Update(F32 dt) {}                                          // slot 10, every frame, for all modes
    // Slot 11. CAvatar::Damage passes speed and damage before kind.
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float speed, float damage) {} // slot 11
    virtual int GetSaveSize() { return 0; }                                 // slot 12
    virtual int Save(void* data, int save) { return 0; }                    // slot 13, save 0: reads data
};
SIZE_CHECK(AvatarMode, 0x8);

// Base of the avatar states (descriptive name): one way to move, for example standing on a rope.
class AvatarState {
public:
    GP(CAvatar) avatar;
    // vtable pointer at 0x04

    AvatarState(CAvatar* a) { avatar = a; }
    virtual void Init() {}                                                  // slot 0
    virtual void TuningChanged() {}                                         // slot 1
    virtual void Place(Vec3f* pos, float heading) {}                        // slot 2
    virtual void Appear() {}                                       // slot 3
    virtual void UpdateAppear() {}                                       // slot 4
    virtual void Begin() {}                                                 // slot 5, installs the input map
    virtual void End() {}                                                   // slot 6
    virtual void Think() {}                                                 // slot 7, every frame, after the mode was chosen
    virtual void BeginStep(F32 dt) {}                                       // slot 8, from slot 25 of the avatar, which passes no dt
    virtual void Step(F32 dt) {}                                            // slot 9, from slot 26 of the avatar
    virtual void EndStep(F32 dt) {}                                         // slot 10, from slot 27 of the avatar
    virtual void AfterSteps() {}                                            // slot 11, from slot 16 of the avatar
    virtual void AdjustModelMatrix() {}                                       // slot 12, from slot 21 of the avatar
    virtual void FollowSupport() {}                                       // slot 13, every frame, from slot 12 of the avatar
    virtual CollisionInterface* GetCollision(CStageEntity* other) { return 0; } // slot 14, from slot 1 of the avatar
    virtual int ResolveContactForBoth(CActor* other, Contact* contact, U32* mine, U32* theirs) { return 0; } // slot 15, from slot 30 of the avatar
    virtual int ResolveContact(CActor* other, Contact* contact, int arg) { return kContactTooLate; } // slot 16, from slot 31 of the avatar
    virtual int TryGrab(CActor* other, Contact* contact) { return 0; } // slot 17, from slot 32 of the avatar
    virtual void Touch(CActor* other, Contact* contact) {}                  // slot 18, from slot 33 of the avatar
    virtual ActorInterface* GetIgnoredInterface() { return 0; }                 // slot 19, from slot 18 of the ActorInterface
    virtual void ForceOnGround(int arg) {}                                // slot 20, from slot 43 of the avatar
    virtual void HandleEvent(int id, void* data, CActor* sender) {}         // slot 21
    virtual int AvatarState_v22() { return 0; }                             // slot 22
    virtual int AllowsCameraPitch() { return 0; }                             // slot 23
    // Slot 24, from Hit of the mode: may take a hit itself. pos and dir are Vec3f*.
    virtual int OnHit(int pos, int dir, int kind, int a, float speed, float damage, U32* flags) { return 0; } // slot 24
    virtual int GetSaveSize() { return 0; }                                 // slot 25
    virtual int Save(void* data, int save) { return 0; }                    // slot 26
    virtual void DebugDraw() {}                                       // slot 27
};
SIZE_CHECK(AvatarState, 0x8);

// Dead: falls to the ground and stays there.
class AvatarDeadState : public AvatarState {
public:
    S32 landed;                         // 0x8
    F32 stopTime;                       // 0xC, game time at which the animation is stopped

    AvatarDeadState(CAvatar* avatar);                // 0x800034A0
    virtual void Begin();                                                   // slot 5, 0x800042F0
    virtual void Step(F32 dt);                                              // slot 9, 0x800034B4
};
SIZE_CHECK(AvatarDeadState, 0x10);

// Mode 0, dead or taken out of the game.
class AvatarDeadMode : public AvatarMode {
public:
    S32 previous;                       // 0x8, mode before this one, 12 for none
    AvatarDeadState state;           // 0xC

    AvatarDeadMode(CAvatar* avatar);                 // 0x80003AF4
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80004314
    virtual void Appear();                                          // slot 4, 0x80004318
    virtual void UpdateAppear();                                          // slot 5, 0x8000431C
    virtual int WantsControl();                                             // slot 6, 0x80003BAC
    virtual AvatarState* Begin();                                           // slot 7, 0x80003B44
    virtual void End();                                                     // slot 8, 0x80003BA0
    virtual AvatarState* Continue();                                        // slot 9, 0x80004320
};
SIZE_CHECK(AvatarDeadMode, 0x1C);

// Sliding on a zipline.
class AvatarZiplineState : public AvatarState {
public:
    GP(AvatarModeZipline) mode;         // 0x8
    AvatarInputMap inputs;              // 0xC
    FunctorA<AvatarZiplineState> on_F4; // 0xF4
    FunctorB<AvatarZiplineState> on_104; // 0x104
    S32 letGo;                          // 0x114
    F32 startTime;                      // 0x118

    AvatarZiplineState(CAvatar* avatar, AvatarModeZipline* mode); // 0x8015445C
    virtual void Init();                                                    // slot 0, 0x801544FC
    virtual void Begin();                                                   // slot 5, 0x80154514
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801545C4
    virtual void Step(F32 dt);                                              // slot 9, 0x80154674
    virtual void AfterSteps();                                              // slot 11, 0x80154698
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x801546D8
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x801546BC

    void On_80154BA0() asm("AvatarZiplineState__OnLetGo");
    void On_80154BCC(F32 x, F32 y) asm("AvatarZiplineState__OnStick");
};
SIZE_CHECK(AvatarZiplineState, 0x11C);

// Mode 5, on a zipline (CZipline).
class AvatarModeZipline : public AvatarMode {
public:
    U32 flags;                          // 0x8, 0x80000000 at full speed, 0x40000000 faces along the line
    GP(CZipline) zipline;               // 0xC
    GP(CZipline) lastZipline;           // 0x10, let go last
    F32 regrabDelay;                    // 0x14, seconds until lastZipline can be taken again
    F32 voiceDelay;                     // 0x18
    F32 savedCameraHeight;              // 0x1C
    Vec3f acceleration;                 // 0x20
    F32 speed;                          // 0x2C
    Vec3f direction;                    // 0x30
    GP(char) effect;                    // 0x3C
    GP(char) smokeEffect;               // 0x40
    F32 smokeDelay;                     // 0x44
    Vec3f grip;                         // 0x48, point of the line that is held
    S32 sound;                          // 0x54, loop
    AvatarZiplineState state;           // 0x58

    AvatarModeZipline(CAvatar* avatar);                 // 0x80152E44
    ~AvatarModeZipline();                               // 0x80152EB8
    virtual void Init();                                                    // slot 0, 0x80152F14
    virtual void TuningChanged();                                           // slot 1, 0x80152F38
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80152F3C
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80152F44
    virtual void Appear();                                          // slot 4, 0x801825B4
    virtual void UpdateAppear();                                          // slot 5, 0x801825B8
    virtual int WantsControl();                                             // slot 6, 0x80152F48
    virtual AvatarState* Begin();                                           // slot 7, 0x80152F60
    virtual void End();                                                     // slot 8, 0x801534F0
    virtual AvatarState* Continue();                                        // slot 9, 0x801535D4
    virtual void Update(F32 dt);                                            // slot 10, 0x801535FC
    virtual int GetSaveSize();                                              // slot 12, 0x8015436C
    virtual int Save(void* data, int save);                                 // slot 13, 0x8015438C
};
SIZE_CHECK(AvatarModeZipline, 0x174);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeZipline::Appear() {}
inline void AvatarModeZipline::UpdateAppear() {}
#endif

// Hanging on a rope.
class AvatarRopeState : public AvatarState {
public:
    S32 swinging;                       // 0x8
    GP(AvatarModeRope) mode;            // 0xC
    AvatarInputMap inputs;              // 0x10
    FunctorA<AvatarRopeState> on_F8;    // 0xF8
    FunctorA<AvatarRopeState> on_108;   // 0x108
    FunctorA<AvatarRopeState> on_118;   // 0x118
    FunctorA<AvatarRopeState> on_128;   // 0x128
    FunctorB<AvatarRopeState> on_138;   // 0x138
    FunctorA<AvatarRopeState> on_148;   // 0x148
    FunctorA<AvatarRopeState> on_158;   // 0x158
    S32 jumpingOff;                     // 0x168
    S32 gear;                           // 0x16C
    S32 sound;                          // 0x170, loop

    AvatarRopeState(CAvatar* avatar, AvatarModeRope* mode); // 0x801458FC
    ~AvatarRopeState();                                 // 0x80145A58
    virtual void Init();                                                    // slot 0, 0x80145AB4
    virtual void Begin();                                                   // slot 5, 0x80145AE4
    virtual void Think();                                                   // slot 7, 0x80145BB4
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80145BD4
    virtual void Step(F32 dt);                                              // slot 9, 0x80145CE0
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80145D04
    virtual void AfterSteps();                                              // slot 11, 0x80145D28
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 16, 0x80145D4C
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x80145D70
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x80145D74

    void On_80145D90() asm("AvatarRopeState__JumpOff");
    void On_80145D9C() asm("AvatarRopeState__StartSwing");
    void On_801825BC() asm("AvatarRopeState__StopReleased");
    void On_80145DC4() asm("AvatarRopeState__OnButtonB");
    void On_80146380(F32 x, F32 y) asm("AvatarRopeState__Climb");
    void On_80145DFC() asm("fn_80145DFC");
    void On_80145E00() asm("fn_80145E00");
};
SIZE_CHECK(AvatarRopeState, 0x174);
#ifdef UNIT_COPIES       // see game/unit.h
// Input handler: the button that stops the avatar on the rope (AvatarRopeState__StartSwing) was released.
extern "C" inline void AvatarRopeState__StopReleased(AvatarRopeState* self) { self->swinging = 0; }
#endif

// Mode 6, on a rope (CRope).
class AvatarModeRope : public AvatarMode {
public:
    Vec3f RopeRetrievePos;              // 0x8
    F32 RopeRetrieveRadius;             // 0x14
    F32 RopeRetrieveRate;               // 0x18
    Vec3f RopeGrabPos;                  // 0x1C
    F32 RopeGrabRadius;                 // 0x28
    Vec3f RopeFootPos;                  // 0x2C
    F32 RopeMaxHeadingRate;             // 0x38
    F32 RopeMaxAscentRate;              // 0x3C
    F32 RopeMaxDescentRate;             // 0x40
    F32 RopeSlipperyMaxAscentRate;      // 0x44
    F32 RopeSlipperySlipRate;           // 0x48
    F32 RopeSlipperyMaxDescentRate;     // 0x4C
    char unk_50[0xC];
    F32 RopeTargetSnapAngle;            // 0x5C
    S32 swingState;                     // 0x60
    S16 segment;                        // 0x64, of the rope, with the distance along it
    char unk_66[0x2];
    S32 footSegment;                    // 0x68, nearest to the feet
    S16 shownSegment;                   // 0x6C, the one for which the masses of the nodes were set
    char unk_6E[0x2];
    F32 distance;                       // 0x70
    F32 regrabDelay;                    // 0x74, seconds until lastRope can be taken again
    GP(CRope) next;                     // 0x78, the rope to take
    GP(CRope) rope;                     // 0x7C, held
    GP(CRope) lastRope;                 // 0x80, let go last
    F32 launchSpeed;                    // 0x84, upwards, when the avatar jumps off
    F32 savedIterationRate;             // 0x88, of the chain of the rope
    F32 savedCameraDistance;            // 0x8C
    F32 savedCameraHeight;              // 0x90
    F32 heading;                        // 0x94
    F32 headingRate;                    // 0x98
    F32 speed;                          // 0x9C, up is positive
    S16 oldSegment;                     // 0xA0
    char unk_A2[0x2];
    F32 oldDistance;                    // 0xA4
    S32 atEnd;                          // 0xA8, of the rope
    GP(CRope) retrieved;                // 0xAC, the rope that is being pulled in
    S32 retrieveState;                  // 0xB0
    F32 retrieveLength;                 // 0xB4
    F32 footRatio;                      // 0xB8, length to the feet / retrieveLength
    F32 retrieveTime;                   // 0xBC
    S32 retrieveSegment;                // 0xC0
    S32 retrieveWait;                   // 0xC4, steps from the arrival of the rope until it is taken
    S32 sound;                          // 0xC8, loop
    Vec3f handDirection;                // 0xCC, unit vector from RopeGrabPos to the rope, local
    Vec3f footDirection;                // 0xD8, unit vector from RopeFootPos to the rope, local
    AvatarRopeState state;              // 0xE4

    AvatarModeRope(CAvatar* avatar);                    // 0x8014264C
    ~AvatarModeRope();                                  // 0x80142708
    virtual void Init();                                                    // slot 0, 0x80142770
    virtual void TuningChanged();                                           // slot 1, 0x80142A44
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80142A48
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80142A50
    virtual void Appear();                                          // slot 4, 0x801825C8
    virtual void UpdateAppear();                                          // slot 5, 0x801825CC
    virtual int WantsControl();                                             // slot 6, 0x80142A54
    virtual AvatarState* Begin();                                           // slot 7, 0x80142A6C
    virtual void End();                                                     // slot 8, 0x80142D40
    virtual AvatarState* Continue();                                        // slot 9, 0x80142E6C
    virtual void Update(F32 dt);                                            // slot 10, 0x80142E74
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float speed, float damage); // slot 11, 0x80145568
    virtual int GetSaveSize();                                              // slot 12, 0x80145610
    virtual int Save(void* data, int save);                                 // slot 13, 0x80145630
};
SIZE_CHECK(AvatarModeRope, 0x258);
OFFSET_CHECK(AvatarModeRope, RopeTargetSnapAngle, 0x5C);
OFFSET_CHECK(AvatarModeRope, distance, 0x70);
OFFSET_CHECK(AvatarModeRope, oldDistance, 0xA4);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeRope::Appear() {}
inline void AvatarModeRope::UpdateAppear() {}
// Script callbacks, registered with the mode or state that they call.
extern "C" inline void ScriptThunk_RopeLaunch(ts_Actor* ts, int thread, AvatarModeRope* mode) { RopeLaunch(mode); }
extern "C" inline void ScriptThunk_RopeSwingState(ts_Actor* ts, int thread, AvatarModeRope* mode) { RopeSwingState(mode); }
#endif

// Settings of walking and jumping, one set per form of the avatar. The names are those of the settings without the prefix
// (Upright, Sheep, Splayed, Juju, Squirrel, Chickensuit, Bear, Boar, Frog, Guardian).
struct AvatarRoamForm {
    char Surface[20];                       // surface type the form can stand on
    S32 surfaceId;                          // 0x14, its number, -1 for none
    F32 StepHeight;
    F32 CollisionBuffer;
    F32 JumpDeltaSpeed;                     // 0x20
    F32 DoubleJumpDeltaSpeed;
    F32 JumpHeights;
    F32 JumpMaxInputTime;
    F32 JumpIntervalBoost;                  // 0x30
    F32 MidAirDashDeltaYSpeed;
    F32 MidAirDashDeltaZSpeed;
    F32 MidAirDashTimeOut;
    F32 DoubleJumpYVelocityThreshold;       // 0x40
    F32 SupportMass;
    F32 TrampJumpScale;
    F32 TrampRoamSpeedLimit;
    F32 TrampRoamScale;                     // 0x50
    F32 MaxSlopeDeg;
    F32 SlickSlopeDeg;
    F32 SurfaceSampleRadius;
    F32 HardFallSpeed;                      // 0x60
    F32 NoSpeedThreshold;
    S32 OnOffSwitch;
};
SIZE_CHECK(AvatarRoamForm, 0x6C);
OFFSET_CHECK(AvatarRoamForm, HardFallSpeed, 0x60);

// Settings of steering in the air (prefixes StandardAir, SquirrelAir, ChickenAir, JujuAir, bearAir).
struct AvatarAirTuning {
    F32 TurnTimeConstant;
    F32 TurnDampingFactor;
    F32 SpeedTimeConstant;
    F32 MaxSpeed;
    F32 TargetSpeedBuffer;
};
SIZE_CHECK(AvatarAirTuning, 0x14);

// Settings of the roam mode (descriptive name).
struct AvatarRoamTuning {
    GP(AvatarRoamForm) form;            // the set in use
    GP(AvatarAirTuning) air;            // 0x4, the set in use
    AvatarRoamForm Upright;             // 0x8
    AvatarRoamForm Sheep;               // 0x74
    AvatarRoamForm Splayed;             // 0xE0
    AvatarRoamForm Juju;                // 0x14C
    AvatarRoamForm Squirrel;            // 0x1B8
    AvatarRoamForm Bear;                // 0x224
    AvatarRoamForm Boar;                // 0x290
    AvatarRoamForm Frog;                // 0x2FC
    AvatarRoamForm Chickensuit;         // 0x368
    AvatarRoamForm Guardian;            // 0x3D4
    AvatarAirTuning StandardAir;        // 0x440
    AvatarAirTuning SquirrelAir;        // 0x454
    AvatarAirTuning ChickenAir;         // 0x468
    AvatarAirTuning JujuAir;            // 0x47C
    AvatarAirTuning bearAir;            // 0x490
    F32 JumpLaunchWindow;               // 0x4A4
    F32 JumpHopWindow;                  // 0x4A8
    F32 JumpVelocityTimeConstant;       // 0x4AC
    char SlickSurface[20];              // 0x4B0
    S32 slickSurfaceId;                 // 0x4C4
    S32 NumSurfaceSamples;              // 0x4C8
    F32 WallRepelDeltaSpeed;            // 0x4CC
    F32 MinMidAirDashDescentSpeed;      // 0x4D0
    F32 LiftTargetStep;                 // 0x4D4
    F32 LiftTargetMin;                  // 0x4D8
    F32 LiftTargetMax;                  // 0x4DC
    F32 LiftTargetReleasedTau;          // 0x4E0
    F32 LiftTau;                        // 0x4E4
    F32 MinSquirrelDescentSpeed;        // 0x4E8
    F32 SquirrelGlideDescentSpeed;      // 0x4EC
    F32 FlapTime;                       // 0x4F0
    F32 SquirrelMaxFlapSpeed;           // 0x4F4
    F32 SquirrelMaxGlideSpeed;          // 0x4F8
    F32 SquirrelMinGlideSpeedPercentOfMax; // 0x4FC
    F32 MinDescentSpeed;                // 0x500
    F32 ChickenGlideDescentSpeed;       // 0x504
    F32 ChickenMaxFlapSpeed;            // 0x508
    F32 ChickenMaxGlideSpeed;           // 0x50C
};
SIZE_CHECK(AvatarRoamTuning, 0x510);

// Base of the states of the roam mode.
class AvatarRoamState : public AvatarState {
public:
    AvatarInputMap inputs;              // 0x8
    GP(AvatarModeRoam) mode;            // 0xF0
    FunctorB<AvatarRoamState> on_F4;    // 0xF4, the stick
    S32 moving;                         // 0x104, the stick is used
    F32 stickSpeed;                     // 0x108
    F32 unk_10C;

    AvatarRoamState(CAvatar* avatar, AvatarModeRoam* mode); // 0x8013DBD8
    virtual void Begin();                                                   // slot 5, 0x8013DC5C
    virtual void Think();                                                   // slot 7, 0x8013DCBC
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8013DCE0
    virtual void Step(F32 dt);                                              // slot 9, 0x8013DD04
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8013DD28
    virtual void AfterSteps();                                              // slot 11, 0x8013DD4C
    virtual void AdjustModelMatrix();                                         // slot 12, 0x80182618
    virtual void FollowSupport();                                         // slot 13, 0x8018261C
    virtual CollisionInterface* GetCollision(CStageEntity* other);       // slot 14, 0x8013DD70
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 16, 0x8013DD94
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x8013DDB8
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x8013DDDC
    virtual void ForceOnGround(int arg);                                  // slot 20, 0x8013DE14
    virtual void DebugDraw();                                         // slot 27, 0x8013DE38
    virtual const U32* GetGroundLayers();                               // slot 28, 0x80182620

    void On_8013DE5C(F32 x, F32 y) asm("AvatarRoamState__OnStick");
};
SIZE_CHECK(AvatarRoamState, 0x110);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarRoamState::AdjustModelMatrix() {}
inline void AvatarRoamState::FollowSupport() {}
inline const U32* AvatarRoamState::GetGroundLayers() { return &kLayerAll.v; }
#endif

// The original defines these classes here, which the order of their vtables shows.
#include "game/melee_weapon.h"
#include "game/inventory.h"
#include "game/pickups.h"

// Buttons in the combination history, AvatarRoamStandard__PushComboButton (descriptive names).
enum AvatarComboButton {
    COMBO_NONE = 0,
    COMBO_SWING = 1,                        // B
    COMBO_THROW = 2,                        // Y
    COMBO_ACTION = 3,                       // X
    COMBO_ANY = 0xFF                        // in a combination: any button
};
enum { COMBO_LENGTH = 5 };

// A button that was pressed and the time when it is forgotten, 0 for none (descriptive name).
struct AvatarComboEntry {
    S32 button;                             // AvatarComboButton
    F32 endTime;                            // 0x4
};
SIZE_CHECK(AvatarComboEntry, 0x8);

extern "C" {
extern AvatarComboEntry gComboButtons[COMBO_LENGTH]; // the last buttons, newest first, for all avatars
extern S32 kComboSwingThrow[2];                 // COMBO_THROW after COMBO_SWING
extern S32 kComboSwingAction[2];                 // COMBO_ACTION after COMBO_SWING
extern S32 kComboSwingAny[2];                    // any button after COMBO_SWING, not used
}

// What feet do on a surface, AvatarSurface::footEffectID. The names are those of the sounds in kWalkStepSounds.
enum FootEffect {
    FOOT_DEFAULT = 0,
    FOOT_ICE,
    FOOT_WATER,
    FOOT_SAND,
    FOOT_STONE,
    FOOT_DIRT,
    FOOT_HOT,
    FOOT_GRASS,
    FOOT_SLIPPERY,
    FOOT_METAL,
    FOOT_WOOD,
    FOOT_SNOW,
    FOOT_MUD,
    FOOT_LEAFY,
    FOOT_SLIPPERY_TIPPY,
    FOOT_BRIDGE,
    FOOT_MUSHROOM,
    FOOT_FEATHER,
    FOOT_WET_BEACH,
    FOOT_MUCK,
    FOOT_SWAMP,
    NUM_FOOT_EFFECTS
};

// Volumes of the sounds on one kind of surface.
struct SurfaceVolumes {
    F32 unk_0;
    F32 walk;
    F32 run;
    F32 unk_C;
    F32 unk_10;
};

// Tables by FootEffect, in roam_mode.cpp.
extern "C" {
extern SurfaceVolumes kSurfaceStepVolumes[NUM_FOOT_EFFECTS];
extern S32 kSurfaceTakesFootprints[NUM_FOOT_EFFECTS];       // not zero: footprints stay on it
extern GP(const char) kWalkStepEffects[NUM_FOOT_EFFECTS];   // step effects, walking: the foot that touched down
extern GP(const char) kWalkOtherFootEffects[NUM_FOOT_EFFECTS]; // the other foot
extern GP(const char) kRunStepEffects[NUM_FOOT_EFFECTS];    // step effects, running: the foot that touched down
extern GP(const char) kRunOtherFootEffects[NUM_FOOT_EFFECTS]; // the other foot
extern GP(const char) kWalkStepSounds[NUM_FOOT_EFFECTS];    // sounds of steps, walking
extern GP(const char) kRunStepSounds[NUM_FOOT_EFFECTS];     // running
extern GP(const char) kLandSounds[NUM_FOOT_EFFECTS];        // landing
extern GP(const char) kRollEffects[NUM_FOOT_EFFECTS];       // roll effects
extern GP(const char) kLandEffects[NUM_FOOT_EFFECTS];       // landing effects
extern GP(const char) kSlideEffects[NUM_FOOT_EFFECTS];      // slide effects
}

// Walking, jumping and fighting on foot.
class AvatarRoamStandard : public AvatarRoamState {
public:
    FunctorA<AvatarRoamStandard> onJump; // 0x110
    FunctorA<AvatarRoamStandard> onJumpAtMount; // 0x120
    FunctorA<AvatarRoamStandard> onReleaseAirAttack; // 0x130
    FunctorA<AvatarRoamStandard> onSwing; // 0x140
    FunctorA<AvatarRoamStandard> onPressThrow; // 0x150
    FunctorA<AvatarRoamStandard> onPressAction; // 0x160
    FunctorA<AvatarRoamStandard> onAirAttack; // 0x170
    FunctorA<AvatarRoamStandard> onHoldSwing; // 0x180
    FunctorA<AvatarRoamStandard> onReleaseThrow; // 0x190
    FunctorA<AvatarRoamStandard> onHoldThrow; // 0x1A0
    FunctorA<AvatarRoamStandard> onReleaseJujuThrow; // 0x1B0
    FunctorA<AvatarRoamStandard> onBolaRelease; // 0x1C0
    FunctorA<AvatarRoamStandard> onBolaReleaseAlt; // 0x1D0
    FunctorA<AvatarRoamStandard> onStartBolaMode2; // 0x1E0
    FunctorA<AvatarRoamStandard> onStartBolaThrow; // 0x1F0
    FunctorA<AvatarRoamStandard> onReleaseBolaMode2; // 0x200
    FunctorA<AvatarRoamStandard> onUseBlowgun; // 0x210
    FunctorA<AvatarRoamStandard> on_220; // 0x220
    FunctorA<AvatarRoamStandard> on_230; // 0x230
    FunctorA<AvatarRoamStandard> on_240; // 0x240
    FunctorA<AvatarRoamStandard> on_250; // 0x250
    FunctorA<AvatarRoamStandard> onSelectNextItem; // 0x260
    FunctorA<AvatarRoamStandard> onSelectPreviousItem; // 0x270
    FunctorA<AvatarRoamStandard> onThrowMagicSphere; // 0x280
    FunctorA<AvatarRoamStandard> onToggleBolas; // 0x290
    FunctorA<AvatarRoamStandard> onSendGo; // 0x2A0
    FunctorA<AvatarRoamStandard> onPressSpiritAttack; // 0x2B0
    FunctorA<AvatarRoamStandard> onHoldSpiritAttack; // 0x2C0
    FunctorA<AvatarRoamStandard> onReleaseSpiritAttack; // 0x2D0
    S32 itemEmitter;                    // 0x2E0, id of an Emitter
    F32 jumpTime;                       // 0x2E4, since the jump
    F32 leftGroundTime;                 // 0x2E8
    F32 jumpStartTime;                  // 0x2EC
    S32 hopFrames;                      // 0x2F0, frames until the jump after a landing, -1 for none
    Vec3f goal;                         // 0x2F4
    F32 yawHistory[3];                  // 0x300, newest first
    S32 unk_30C;
    S32 unk_310;
    S32 bolaTaskRunning;                // 0x314
    S32 jumping;                        // 0x318
    S32 canDoubleJump;                  // 0x31C
    S32 airJumpUsed;                    // 0x320, the second jump or the dash
    S32 strongJump;                     // 0x324, paid with juju, allows no second jump
    F32 nextThrowTime;                  // 0x328
    F32 nextShotTime;                   // 0x32C
    Vec3f shotDirection;                // 0x330
    Vec3f shotPos;                      // 0x33C

    AvatarRoamStandard(CAvatar* avatar, AvatarModeRoam* mode); // 0x8012A5B4
    ~AvatarRoamStandard();                              // 0x8012AA20
    virtual void Init();                                                    // slot 0, 0x8012AA54
    virtual void Begin();                                                   // slot 5, 0x8012E870
    virtual void End();                                                     // slot 6, 0x8012E9B8
    virtual void Think();                                                   // slot 7, 0x8012E9E0
    virtual void AfterSteps();                                              // slot 11, 0x8012EBA0
    virtual int GetSaveSize();                                              // slot 25, 0x8012F9E8
    virtual int Save(void* data, int save);                                 // slot 26, 0x8012F9F0

    void OnJump() asm("AvatarRoamStandard__OnJump");
    void OnJumpAtMount() asm("AvatarRoamStandard__JumpAtMount");
    void OnReleaseAirAttack() asm("AvatarRoamStandard__ReleaseAirAttack");
    void OnSwing() asm("AvatarRoamStandard__Swing");
    void OnPressThrow() asm("AvatarRoamStandard__PressThrow");
    void OnPressAction() asm("AvatarRoamStandard__PressAction");
    void OnAirAttack() asm("AvatarRoamStandard__AirAttack");
    void OnHoldSwing() asm("AvatarRoamStandard__HoldSwing");
    void OnReleaseThrow() asm("AvatarRoamStandard__ReleaseThrow");
    void OnHoldThrow() asm("AvatarRoamStandard__HoldThrow");
    void OnReleaseJujuThrow() asm("AvatarRoamStandard__ReleaseJujuThrow");
    void OnBolaRelease() asm("AvatarRoamStandard__OnBolaRelease");
    void OnBolaReleaseAlt() asm("AvatarRoamStandard__OnBolaReleaseAlt");
    void OnStartBolaMode2() asm("AvatarRoamStandard__StartBolaMode2");
    void OnStartBolaThrow() asm("AvatarRoamStandard__StartBolaThrow");
    void OnReleaseBolaMode2() asm("AvatarRoamStandard__ReleaseBolaMode2");
    void OnUseBlowgun() asm("AvatarRoamStandard__UseBlowgun");
    void On_8012B7A4() asm("fn_8012B7A4");
    void On_8012B6F4() asm("fn_8012B6F4");
    void On_8012B7A0() asm("fn_8012B7A0");
    void On_8012B63C() asm("fn_8012B63C");
    void OnSelectNextItem() asm("AvatarRoamStandard__SelectNextItem");
    void OnSelectPreviousItem() asm("AvatarRoamStandard__SelectPreviousItem");
    void OnThrowMagicSphere() asm("AvatarRoamStandard__ThrowMagicSphere");
    void OnToggleBolas() asm("AvatarRoamStandard__ToggleBolas");
    void OnSendGo() asm("AvatarRoamStandard__SendGo");
    void OnPressSpiritAttack() asm("AvatarRoamStandard__PressSpiritAttack");
    void OnHoldSpiritAttack() asm("AvatarRoamStandard__HoldSpiritAttack");
    void OnReleaseSpiritAttack() asm("AvatarRoamStandard__ReleaseSpiritAttack");
};
SIZE_CHECK(AvatarRoamStandard, 0x348);

// Carrying a sheep. The scripts call MoveSheepToTarget, MoveSheepFromTarget, SheepIsOn and SheepIsOff.
class AvatarRoamSheep : public AvatarRoamState {
public:
    FunctorA<AvatarRoamSheep> on_110;   // 0x110
    FunctorA<AvatarRoamSheep> on_120;   // 0x120
    S32 savedPushHint;                  // 0x130, CProtagonist::pushHint of the sheep
    U32 flags;                          // 0x134
    F32 savedCameraDistance;            // 0x138
    S32 sound;                          // 0x13C, handle

    AvatarRoamSheep(CAvatar* avatar, AvatarModeRoam* mode); // 0x8014100C
    ~AvatarRoamSheep();                                 // 0x80141144
    virtual void Init();                                                    // slot 0, 0x801411A0
    virtual void Begin();                                                   // slot 5, 0x801411D4
    virtual void End();                                                     // slot 6, 0x801413B0
    virtual void Think();                                                   // slot 7, 0x80141508
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80141AF8
    virtual void AfterSteps();                                              // slot 11, 0x80141BF0
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x80141FFC
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8014200C
    virtual int GetSaveSize();                                              // slot 25, 0x801425BC
    virtual int Save(void* data, int save);                                 // slot 26, 0x801425C4

    void On_8014233C() asm("AvatarRoamSheep__OnPutDown");
    void On_801423F0() asm("AvatarRoamSheep__OnBleat");
};
SIZE_CHECK(AvatarRoamSheep, 0x140);
#ifdef UNIT_COPIES       // see game/unit.h
extern "C" inline void ScriptThunk_MoveSheepToTarget(ts_Actor* ts, int thread, AvatarRoamSheep* state) { MoveSheepToTarget(state); }
extern "C" inline void ScriptThunk_MoveSheepFromTarget(ts_Actor* ts, int thread, AvatarRoamSheep* state) { MoveSheepFromTarget(state); }
extern "C" inline void ScriptThunk_SheepIsOn(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepIsOn(state); }
extern "C" inline void ScriptThunk_SheepIsOff(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepIsOff(state); }
extern "C" inline void ScriptThunk_SheepWearShrinkDave(ts_Actor* ts, int thread, AvatarRoamSheep* state) { SheepWearShrinkDave(state); }
#endif

// A puff of boom dust that the barrel of AvatarRoamBoomDust left behind: falls to the floor, burns down and goes off.
struct AvatarDustPuff {
    S32 effect;
    F32 life;
    F32 floorHeight;
    Vec3f velocity;                         // 0x0C
    GP(CActor) barrel;                      // 0x18, null when it is gone
};
SIZE_CHECK(AvatarDustPuff, 0x1C);

// Carrying and throwing an exploding barrel.
class AvatarRoamBoomDust : public AvatarRoamState {
public:
    FunctorA<AvatarRoamBoomDust> onThrow; // 0x110
    GP(CActor) carried;                 // 0x120
    S32 leavesTrail;                    // 0x124, the barrel drops puffs
    S32 breaksPiles;                    // 0x128, its puffs break piles of boom dust
    U8 bone;                            // 0x12C
    char unk_12D[0x3];
    S32 longBox;                        // 0x130, the collision box is longer in front
    Vec3f fuseSoundPos;                 // 0x134, where the last puff went off
    S32 fuseSound;                      // 0x140, loop
    F32 fuseSoundTime;                  // 0x144
    AvatarDustPuff puffs[32];         // 0x148
    S32 puffsActive;                    // 0x4C8
    F32 nextPuffTime;                   // 0x4CC
    F32 puffLife;                       // 0x4D0, of a new puff, 0 to 3 seconds

    AvatarRoamBoomDust(CAvatar* avatar, AvatarModeRoam* mode); // 0x8015AE54
    ~AvatarRoamBoomDust();                              // 0x8015AEC8
    virtual void Init();                                                    // slot 0, 0x8015AEFC
    virtual void Begin();                                                   // slot 5, 0x8015AF5C
    virtual void End();                                                     // slot 6, 0x8015B394
    virtual void Think();                                                   // slot 7, 0x8015B434
    virtual void AfterSteps();                                              // slot 11, 0x8015BD70
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8015C1E8

    void OnThrow() asm("AvatarRoamBoomDust__Throw");
};
SIZE_CHECK(AvatarRoamBoomDust, 0x4D4);
OFFSET_CHECK(AvatarRoamBoomDust, longBox, 0x130);

// The scripted moves, AvatarInteractState::step (descriptive names).
enum AvatarInteractStep {
    AVATAR_INTERACT_NONE = 0,
    AVATAR_INTERACT_TAKE_TOUCHED = 1,       // a pickup that was touched
    AVATAR_INTERACT_TAKE_TOUCHED_2 = 2,
    AVATAR_INTERACT_USE_SHRINE = 4,
    AVATAR_INTERACT_TURN_DEVICE = 7,        // the device follows the animation
    AVATAR_INTERACT_PICK_UP = 9,            // a pickup in reach, with the action button
    AVATAR_INTERACT_STUMBLE = 12,           // to AvatarModeInteract::goal
    AVATAR_INTERACT_TREADMILL = 13,         // on the partner, whose texture moves while the avatar walks
    AVATAR_INTERACT_STOP = 14,
    AVATAR_INTERACT_AT_PARTNER = 16,        // stands where the partner is
    AVATAR_INTERACT_ON_NOSE = 17,           // hangs on the bone "nose" of the partner
    AVATAR_INTERACT_CHANGE_COSTUME = 18,
    AVATAR_INTERACT_BOUNCE_OFF = 19,        // thrown back
    AVATAR_INTERACT_RIFT = 21,              // flies into a rift
    AVATAR_INTERACT_LISTEN = 22             // to a voice-over, with black bars
};

// Scripted moves: pick up, place, talk, open doors. The event handlers are registered with the animation scripts.
class AvatarInteractState : public AvatarState {
public:
    FunctorA<AvatarInteractState> on_8; // 0x8
    FunctorA<AvatarInteractState> on_18; // 0x18
    FunctorA<AvatarInteractState> on_28; // 0x28
    FunctorB<AvatarInteractState> on_38; // 0x38
    EventFunctor<AvatarInteractState> onComputeSmoothTransition; // 0x48
    EventFunctor<AvatarInteractState> onSmoothTransition; // 0x58
    EventFunctor<AvatarInteractState> onSmoothTransitionFinish; // 0x68
    EventFunctor<AvatarInteractState> onSetPickupObjectVisibility; // 0x78
    EventFunctor<AvatarInteractState> onShowPlaceObject; // 0x88
    EventFunctor<AvatarInteractState> onDoActionPickup; // 0x98
    EventFunctor<AvatarInteractState> onPickupObject; // 0xA8
    EventFunctor<AvatarInteractState> onSetCamera; // 0xB8
    EventFunctor<AvatarInteractState> onGremlinAttack; // 0xC8
    EventFunctor<AvatarInteractState> onStumbleToTarget; // 0xD8
    S16 animation;                      // 0xE8
    char unk_EA[0x2];
    S32 savedCameraMode;                // 0xEC
    F32 savedHeading;                   // 0xF0
    S32 step;                           // 0xF4, AvatarInteractStep, the move that runs
    S32 active;                         // 0xF8
    S32 canEnd;                         // 0xFC
    Vec3f transitionVelocity;           // 0x100
    F32 transitionTurn;                 // 0x10C
    F32 transitionEnd;                  // 0x110
    F32 transitionLast;                 // 0x114
    U8 bone;                            // 0x118
    char unk_119[0x3];
    GP(AvatarModeInteract) mode;        // 0x11C
    AvatarInputMap inputs;              // 0x120
    S32 costumeChanged;                 // 0x208
    F32 timer;                          // 0x20C
    F32 rate;                           // 0x210
    F32 distance;                       // 0x214
    Vec3f from;                         // 0x218
    char unk_224[0x20];

    AvatarInteractState(CAvatar* avatar, AvatarModeInteract* mode); // 0x80146904
    virtual void Init();                                                    // slot 0, 0x80146CD8
    virtual void Begin();                                                   // slot 5, 0x80146D88
    virtual void End();                                                     // slot 6, 0x801478A8
    virtual void Think();                                                   // slot 7, 0x80147940
    virtual void Step(F32 dt);                                              // slot 9, 0x80149A30
    virtual void AfterSteps();                                              // slot 11, 0x80147944
    virtual void FollowSupport();                                         // slot 13, 0x80147DC4
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x80149A04

    void On_801475E8() asm("AvatarInteractState__OnYReleased");
    void On_80147678() asm("AvatarInteractState__OnYPressed");
    void On_801476C8() asm("AvatarInteractState__Cancel");
    void On_801477F4(F32 x, F32 y) asm("AvatarInteractState__OnStick");
    void ComputeSmoothTransition(int thread) asm("ComputeSmoothTransition_80148234");
    void SmoothTransition(int thread) asm("SmoothTransition_80148510");
    void SmoothTransitionFinish(int thread) asm("SmoothTransitionFinish_80148648");
    void SetPickupObjectVisibility(int thread) asm("SetPickupObjectVisibility_801486A4");
    void ShowPlaceObject(int thread) asm("ShowPlaceObject_80148760");
    void DoActionPickup(int thread) asm("DoActionPickup_80148810");
    void PickupObject(int thread) asm("PickupObject_80148834");
    void SetCamera(int thread) asm("SetCamera_80148FE8");
    void GremlinAttack(int thread) asm("GremlinAttack_8014900C");
    void StumbleToTarget(int thread) asm("StumbleToTarget_80149434");
};
SIZE_CHECK(AvatarInteractState, 0x244);
OFFSET_CHECK(AvatarInteractState, savedCameraMode, 0xEC);
OFFSET_CHECK(AvatarInteractState, mode, 0x11C);

// Caught in a web.
class AvatarRoamWeb : public AvatarRoamState {
public:
    FunctorA<AvatarRoamWeb> on_110;     // 0x110
    FunctorA<AvatarRoamWeb> on_120;     // 0x120
    GP(CActor) web;                     // 0x130
    U32 flags;                          // 0x134

    AvatarRoamWeb(CAvatar* avatar, AvatarModeRoam* mode); // 0x801512A8
    virtual void Init();                                                    // slot 0, 0x80151334
    virtual void Begin();                                                   // slot 5, 0x80151354
    virtual void End();                                                     // slot 6, 0x80151430
    virtual void Think();                                                   // slot 7, 0x80151460
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801514A0
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80151518
    virtual void AfterSteps();                                              // slot 11, 0x801515A8
    virtual int GetSaveSize();                                              // slot 25, 0x801516A4
    virtual int Save(void* data, int save);                                 // slot 26, 0x801516AC

    void On_8018277C() asm("AvatarRoamWeb__ButtonPressed");
    void On_8018278C() asm("AvatarRoamWeb__ButtonReleased");
};
SIZE_CHECK(AvatarRoamWeb, 0x138);
#ifdef UNIT_COPIES       // see game/unit.h
// Input handlers: button 4 of the input map was pressed, or released. The highest flag says that it is down.
extern "C" inline void AvatarRoamWeb__ButtonPressed(AvatarRoamWeb* self) { self->flags |= 0x80000000; }
extern "C" inline void AvatarRoamWeb__ButtonReleased(AvatarRoamWeb* self) { self->flags &= ~0x80000000; }
#endif

// Thrown by a trampoline or a catapult.
class AvatarRoamTrampoline : public AvatarRoamState {
public:
    F32 savedCameraHeight;              // 0x110
    GP(CActor) pad;                     // 0x114, the trampoline or catapult
    S32 event;                          // 0x118, the last one of the pad
    S32 step;                           // 0x11C
    S32 higherJump;                     // 0x120
    F32 timer;                          // 0x124
    F32 fallSpeed;                      // 0x128
    S32 bounceStrength;                 // 0x12C, 0 to 2, by fallSpeed

    AvatarRoamTrampoline(CAvatar* avatar, AvatarModeRoam* mode); // 0x80157BD8
    // The compiler makes the copy constructor (0x8000FC28).
    virtual void Begin();                                                   // slot 5, 0x80157C2C
    virtual void End();                                                     // slot 6, 0x801580D8
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8015810C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x80158E2C
};
SIZE_CHECK(AvatarRoamTrampoline, 0x130);

// Animations of the avatar on foot without a form (descriptive names): script labels, the entry in the high byte and the step in the
// low one. Another form can give a label another meaning.
enum AvatarAnimation {
    // Standing, moving, jumping.
    AVATAR_ANIM_STAND = 0x100,
    AVATAR_ANIM_STANDING = 0x101,
    AVATAR_ANIM_IN_AIR = 0x200,
    AVATAR_ANIM_JUMP = 0x300,
    AVATAR_ANIM_JUMP_303 = 0x303,
    AVATAR_ANIM_700 = 0x700,
    AVATAR_ANIM_701 = 0x701,
    AVATAR_ANIM_HIT = 0x1400,
    AVATAR_ANIM_STUMBLE = 0x1500,
    AVATAR_ANIM_WALL_SPLAT = 0x1C00,
    AVATAR_ANIM_HOT_FOOT = 0x2300,          // on a surface that hurts
    AVATAR_ANIM_JUMP_ALT = 0x3500,
    AVATAR_ANIM_RESPAWNED = 0x3700,
    AVATAR_ANIM_DASH = 0x4000,              // in the air
    AVATAR_ANIM_IN_AIR_2 = 0x7300,          // to a goal of kind AVATAR_GOAL_ABOVE_BOTH_2
    // The thwark and the blowgun.
    AVATAR_ANIM_BLOWGUN = 0x3000,
    AVATAR_ANIM_BLOWGUN_AIR = 0x3100,
    AVATAR_ANIM_SWING = 0x3E00,             // the steps of the combination are 0x3E01 and up
    AVATAR_ANIM_SWING_1 = 0x3E01,
    AVATAR_ANIM_SWING_2 = 0x3E02,
    AVATAR_ANIM_SWING_UP = 0x3E04,
    AVATAR_ANIM_LIGHTNING = 0x3E05,
    AVATAR_ANIM_LIGHTNING_2 = 0x3E06,
    AVATAR_ANIM_SWING_END_B = 0x3E0A,       // goes on with CHARGE_SWING_B while the button is held
    AVATAR_ANIM_SWING_END_A = 0x3E0B,
    AVATAR_ANIM_3F00 = 0x3F00,
    AVATAR_ANIM_3F01 = 0x3F01,
    AVATAR_ANIM_KUNG_LAO = 0x4100,          // attack after a double jump
    AVATAR_ANIM_KUNG_LAO_JUJU = 0x4101,
    AVATAR_ANIM_SWING_BACK = 0x4200,        // turns to something behind the avatar
    AVATAR_ANIM_JUMP_ROLL = 0x4400,
    AVATAR_ANIM_JUMP_ROLL_JUJU = 0x4401,
    AVATAR_ANIM_CHARGE_SWING_A = 0x5500,
    AVATAR_ANIM_CHARGE_SWING_B = 0x5501,
    AVATAR_ANIM_SWING_CHARGED_A = 0x5502,   // fully charged
    AVATAR_ANIM_SWING_CHARGED_B = 0x5503,
    AVATAR_ANIM_CHARGED_SWING_B = 0x5600,
    AVATAR_ANIM_CHARGED_SWING_A = 0x5601,
    AVATAR_ANIM_CHARGED_SWING_JUJU_A = 0x5602,
    AVATAR_ANIM_CHARGED_SWING_JUJU_B = 0x5603,
    AVATAR_ANIM_CHARGE_THROW = 0x5B00,
    AVATAR_ANIM_THROW_CHARGED = 0x5B01,     // fully charged
    AVATAR_ANIM_CHARGED_THROW = 0x5C00,
    AVATAR_ANIM_CHARGED_THROW_JUJU = 0x5C01,
    AVATAR_ANIM_THROW = 0x6A00,
    // The bolas.
    AVATAR_ANIM_BOLA_THROW = 0x4301,        // standing
    AVATAR_ANIM_BOLA_THROW_JUJU = 0x4302,
    AVATAR_ANIM_BOLA_MODE_2_THROW = 0x4303,
    AVATAR_ANIM_BOLA_RUN_THROW = 0x4305,
    AVATAR_ANIM_BOLA_RUN_THROW_JUJU = 0x4306,
    AVATAR_ANIM_BOLA_THROW_JUJU_ALT = 0x4307,
    AVATAR_ANIM_BOLA_RUN_THROW_JUJU_ALT = 0x4308,
    // The attacks of the spirit animals.
    AVATAR_ANIM_JAGUAR_ATTACK = 0x6F00,
    AVATAR_ANIM_PIRANHA_START = 0x7000,
    AVATAR_ANIM_PIRANHA_ATTACK = 0x7001,
    AVATAR_ANIM_DRAGON_START = 0x7100,
    AVATAR_ANIM_DRAGON_ATTACK = 0x7101,
    AVATAR_ANIM_EAGLE_ATTACK = 0x7200,
    AVATAR_ANIM_EAGLE_ATTACK_2 = 0x7201,
    AVATAR_ANIM_EAGLE_ATTACK_END = 0x7202
};

// Animations of the upper body, TS_THREAD_ANIM2 (descriptive names).
enum AvatarUpperAnimation {
    AVATAR_UPPER_IDLE = 0x100,
    AVATAR_UPPER_BOLA_SWING = 0x400,
    AVATAR_UPPER_BOLA_THROW = 0x402,
    AVATAR_UPPER_BOLA_RUN_THROW = 0x403,
    AVATAR_UPPER_BOLA_RUN_THROW_JUJU = 0x404,
    AVATAR_UPPER_THROW_HELD = 0x500,        // throws what the avatar carries
    AVATAR_UPPER_CHARGE_SWING_B = 0x600,
    AVATAR_UPPER_CHARGE_SWING_A = 0x601,
    AVATAR_UPPER_CHARGE_THROW = 0x602
};

// How AvatarModeRoam::yawMode turns the avatar (descriptive names).
enum AvatarYawMode {
    AVATAR_YAW_SPRING = 0,                  // damped spring towards goalYaw
    AVATAR_YAW_SET = 1,                     // goalYaw at once
    AVATAR_YAW_RATE = 2,                    // goalYawRate
    AVATAR_YAW_RATE_ON_GROUND = 3,          // goalYawRate, relative to the ground
    AVATAR_YAW_NO_RATE = 4,                 // only stops the rotation
    AVATAR_YAW_FIXED = 5                    // turns with the ground
};

// How AvatarModeRoam::speedMode moves the avatar (descriptive names).
enum AvatarSpeedMode {
    AVATAR_SPEED_FORWARD = 0,               // where the avatar looks
    AVATAR_SPEED_WORLD = 1,                 // heading moveYaw
    AVATAR_SPEED_RELATIVE = 2,              // heading moveYaw, relative to the avatar
    AVATAR_SPEED_COAST = 3,                 // no new push
    AVATAR_SPEED_FALL = 4,                  // straight down
    AVATAR_SPEED_FALL_WITH_GROUND = 5,      // falls, and follows the ground sideways
    AVATAR_SPEED_STOP = 6,
    AVATAR_SPEED_WITH_GROUND = 7            // does not move on the ground
};

// How the avatar jumps to a goal, and what AvatarGoal::height is (descriptive names).
enum AvatarGoalKind {
    AVATAR_GOAL_NONE = 0,
    AVATAR_GOAL_SPEED = 1,                  // the vertical speed at the start
    AVATAR_GOAL_HEIGHT = 2,                 // the height of the jump above the start
    AVATAR_GOAL_ABOVE_GOAL = 3,             // the height above the goal
    AVATAR_GOAL_ABOVE_BOTH = 4,             // the height above the start or the goal, whichever is higher
    AVATAR_GOAL_ABOVE_BOTH_2 = 5            // the same with another animation
};

// Point that the avatar is sent to, the value of CAvatar::goal.
struct AvatarGoal {
    Vec3f pos;
    S32 kind;                               // 0x0C, AvatarGoalKind
    F32 height;                             // 0x10, of the jump, or the speed upwards for kind 1
    S32 steerable;                          // 0x14, the stick can move it
};
SIZE_CHECK(AvatarGoal, 0x18);

// Not at the top: the vtable of LazyValueBase lies between those of AvatarRoamTrampoline and AvatarRoamGoTo.
#include "game/lazy_value.h"

// Goes to the point in CAvatar::goal. The stick can move the point.
class AvatarRoamGoTo : public AvatarRoamState {
public:
    FunctorB<AvatarRoamGoTo> onStick; // 0x110
    LazyValue<AvatarRoamGoTo, AvatarGoal> sentTo; // 0x120, CAvatar::goal
    AvatarItemUse animalForm;           // 0x14C
    Vec3f goal;                         // 0x15C
    F32 speedLimit;                     // 0x168, times AvatarAirTuning::TargetSpeedBuffer
    F32 heading;                        // 0x16C
    S32 steerable;                      // 0x170, the stick moves the goal
    GP(CActor) target;                  // 0x174

    AvatarRoamGoTo(CAvatar* avatar, AvatarModeRoam* mode); // 0x8010936C
    virtual void Init();                                                    // slot 0, 0x80109420
    virtual void Begin();                                                   // slot 5, 0x801094A8
    virtual void End();                                                     // slot 6, 0x801095A8
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801097B4
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80109864
    virtual void AfterSteps();                                              // slot 11, 0x8010988C
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x80109928
    virtual int AvatarState_v22();                                          // slot 22, 0x8018279C
    virtual int GetSaveSize();                                              // slot 25, 0x8010AB7C
    virtual int Save(void* data, int save);                                 // slot 26, 0x8010AB84

    void OnStick(F32 x, F32 y) asm("AvatarRoamGoTo__OnStick");
    void ComputeGoal() asm("AvatarRoamGoTo__ComputeGoal");
};
SIZE_CHECK(AvatarRoamGoTo, 0x178);
OFFSET_CHECK(AvatarRoamGoTo, goal, 0x15C);
#ifdef UNIT_COPIES       // see game/unit.h
inline int AvatarRoamGoTo::AvatarState_v22() { return 1; }
#endif

// Lying on the ground after hitting a wall.
class AvatarRoamWallSplat : public AvatarRoamState {
public:
    EventFunctor<AvatarRoamWallSplat> onWallSplatFreeze; // 0x110
    EventFunctor<AvatarRoamWallSplat> onWallSplatRepel; // 0x120
    EventFunctor<AvatarRoamWallSplat> onBeginProneGetup; // 0x130
    EventFunctor<AvatarRoamWallSplat> onEndProneGetup; // 0x140
    S32 stuckToWall;                    // 0x150, from WallSplatFreeze to WallSplatRepel

    AvatarRoamWallSplat(CAvatar* avatar, AvatarModeRoam* mode); // 0x80129374
    virtual void Init();                                                    // slot 0, 0x801294E4
    virtual void Begin();                                                   // slot 5, 0x801294F0
    virtual void End();                                                     // slot 6, 0x80129590
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8012959C
    virtual void AfterSteps();                                              // slot 11, 0x801295FC
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x80129620
    virtual int GetSaveSize();                                              // slot 25, 0x80129B40
    virtual int Save(void* data, int save);                                 // slot 26, 0x80129B48

    void WallSplatFreeze(int thread) asm("WallSplatFreeze");
    void WallSplatRepel(int thread) asm("WallSplatRepel");
    void BeginProneGetup(int thread) asm("BeginProneGetup");
    void EndProneGetup(int thread) asm("EndProneGetup");
};
SIZE_CHECK(AvatarRoamWallSplat, 0x154);

// Changing into another form.
class AvatarRoamTransform : public AvatarRoamState {
public:
    FunctorB<AvatarRoamTransform> on_110; // 0x110
    FunctorA<AvatarRoamTransform> on_120; // 0x120
    S32 step;                           // 0x130
    F32 time;                           // 0x134

    AvatarRoamTransform(CAvatar* avatar, AvatarModeRoam* mode); // 0x8013E568
    virtual void Init();                                                    // slot 0, 0x8013E604
    virtual void TuningChanged();                                           // slot 1, 0x8013E61C
    virtual void Begin();                                                   // slot 5, 0x8013E698
    virtual void End();                                                     // slot 6, 0x8013E824
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8013E720
    virtual void AfterSteps();                                              // slot 11, 0x8013E800
    virtual void FollowSupport();                                         // slot 13, 0x8013E828
    virtual int GetSaveSize();                                              // slot 25, 0x8013EA68
    virtual int Save(void* data, int save);                                 // slot 26, 0x8013EA70

    void On_8013E82C(F32 x, F32 y) asm("AvatarRoamTransform__OnStick");
    void On_8013E620() asm("AvatarRoamTransform__OnButton");
};
SIZE_CHECK(AvatarRoamTransform, 0x138);

// Squirrel form: flaps, or glides along a path.
class AvatarRoamSquirrel : public AvatarRoamState {
public:
    AvatarItemUse animalForm;           // 0x110
    FunctorB<AvatarRoamSquirrel> on_120; // 0x120
    FunctorA<AvatarRoamSquirrel> on_130; // 0x130
    FunctorA<AvatarRoamSquirrel> on_140; // 0x140
    FunctorA<AvatarRoamSquirrel> on_150; // 0x150
    FunctorA<AvatarRoamSquirrel> on_160; // 0x160
    FunctorA<AvatarRoamSquirrel> on_170; // 0x170
    FunctorA<AvatarRoamSquirrel> on_180; // 0x180
    FunctorA<AvatarRoamSquirrel> on_190; // 0x190
    FunctorA<AvatarRoamSquirrel> on_1A0; // 0x1A0
    FunctorA<AvatarRoamSquirrel> on_1B0; // 0x1B0
    LazyValue<AvatarRoamSquirrel, F32> glide; // 0x1C0, CAvatar::squirrelMeter
    F32 startTime;                      // 0x1D8
    F32 liftGoal;                       // 0x1DC, raised by each flap
    F32 liftNow;                        // 0x1E0, follows liftGoal
    F32 lift;                           // 0x1E4, liftNow cut to 1, the value of squirrelMeter
    F32 minDescentDrag;                 // 0x1E8
    F32 glideDrag;                      // 0x1EC
    F32 flapTimer;                      // 0x1F0
    F32 stickX;                         // 0x1F4
    S32 gliding;                        // 0x1F8
    S32 wasOnGround;                    // 0x1FC
    S32 unk_200;
    GP(char) effect;                    // 0x204
    U8 footBones[4];                    // 0x208, left and right, for the foot effects
    GP(Path) path;                      // 0x20C
    F32 pathTime;                       // 0x210
    S32 onPath;                         // 0x214
    char unk_218[0x4];
    S32 throwing;                       // 0x21C, an acorn
    GP(CActor) acornPile;               // 0x220
    S32 savedWeapon;                    // 0x224, CAvatar::unk_6374 during the throw
    Vec3f acornTarget;                  // 0x228

    AvatarRoamSquirrel(CAvatar* avatar, AvatarModeRoam* mode); // 0x80160770
    virtual void Init();                                                    // slot 0, 0x80160970
    virtual void TuningChanged();                                           // slot 1, 0x801609F4
    virtual void Begin();                                                   // slot 5, 0x80160FEC
    virtual void End();                                                     // slot 6, 0x80161798
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8016122C
    virtual void AfterSteps();                                              // slot 11, 0x80161274
    virtual int GetSaveSize();                                              // slot 25, 0x80161C00
    virtual int Save(void* data, int save);                                 // slot 26, 0x80161C08

    void On_801618D0(F32 x, F32 y) asm("AvatarRoamSquirrel__OnStick");
    void On_80160B14() asm("fn_80160B14");
    void On_80160A28() asm("AvatarRoamSquirrel__StartAttack");
    void On_80160AC0() asm("AvatarRoamSquirrel__EndAttack");
    void On_80160B18() asm("AvatarRoamSquirrel__Flap");
    void On_80160C28() asm("AvatarRoamSquirrel__OnJumpReleased");
    void On_80160C38() asm("AvatarRoamSquirrel__OnJumpPressed");
    void On_80160D74() asm("AvatarRoamSquirrel__StartClimb");
    void On_80160DCC() asm("AvatarRoamSquirrel__StartAcornThrow");
    void On_80160F88() asm("AvatarRoamSquirrel__EndAcornThrow");
    void ComputeGlide() asm("AvatarRoamSquirrel__ComputeGlide");
};
SIZE_CHECK(AvatarRoamSquirrel, 0x234);

// Base of the states in an updraft.
class AvatarUpdraftState : public AvatarState {
public:
    AvatarInputMap inputs;              // 0x8
    GP(AvatarModeUpdraft) mode;         // 0xF0

    AvatarUpdraftState(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x80152D40
    virtual void UpdateAppear();                                         // slot 4, 0x801827A4
    virtual void Begin();                                                   // slot 5, 0x80152D8C
    virtual void Think();                                                   // slot 7, 0x80152DB8
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80152DBC
    virtual void Step(F32 dt);                                              // slot 9, 0x80152DE0
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80152E04
    virtual void AfterSteps();                                              // slot 11, 0x80152E08
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x80152E0C
};
SIZE_CHECK(AvatarUpdraftState, 0xF4);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarUpdraftState::UpdateAppear() {}
#endif

// Gliding in an updraft.
class AvatarUpdraftSquirrel : public AvatarUpdraftState {
public:
    AvatarItemUse animalForm;           // 0xF4
    FunctorB<AvatarUpdraftSquirrel> on_104; // 0x104
    FunctorA<AvatarUpdraftSquirrel> on_114; // 0x114
    FunctorA<AvatarUpdraftSquirrel> on_124; // 0x124
    F32 SquirrelUpdraftMaxPitch;        // 0x134
    F32 SquirrelUpdraftUpdraftScale;    // 0x138
    F32 SquirrelUpdraftPitchTimeConstant; // 0x13C
    F32 SquirrelUpdraftMaxTurnRate;     // 0x140
    F32 SquirrelUpdraftVerticalTimeConstant; // 0x144
    F32 unk_148;
    F32 SquirrelUpdraftMinForwardThrust; // 0x14C
    F32 SquirrelUpdraftHorizontalTimeConstant; // 0x150
    F32 SquirrelUpdraftTurnTimeConstant; // 0x154
    F32 SquirrelUpdraftParasiticDragCoefficient; // 0x158
    F32 SquirrelUpdraftInducedDragCoefficient; // 0x15C
    F32 SquirrelUpdraftLiftCoefficient; // 0x160
    F32 SquirrelUpdraftNeutralPitch;    // 0x164
    F32 SquirrelUpdraftInverseMassKG;   // 0x168
    F32 SquirrelUpdraftMaxAOA;          // 0x16C
    F32 SquirrelUpdraftLiftCoefficientSlope; // 0x170
    F32 SquirrelUpdraftSRho;            // 0x174
    F32 SquirrelUpdraftGravity;         // 0x178
    F32 SquirrelUpdraftLiftMinimum;     // 0x17C
    F32 SquirrelUpdraftOutsideOfEnvelopeFactor; // 0x180
    F32 SquirrelUpdraftMaxDescent;      // 0x184
    F32 SquirrelUpdraftfixAscent;       // 0x188
    F32 unk_18C;
    F32 excessAngle;                    // 0x190, of attack, beyond twice SquirrelUpdraftMaxAOA
    S32 onGround;                       // 0x194

    AvatarUpdraftSquirrel(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x80156ED8
    virtual void Init();                                                    // slot 0, 0x80156FA4
    virtual void TuningChanged();                                           // slot 1, 0x80157380
    virtual void Begin();                                                   // slot 5, 0x80157434
    virtual void End();                                                     // slot 6, 0x80157AD8
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801575CC
    virtual void Step(F32 dt);                                              // slot 9, 0x801576EC
    virtual void AfterSteps();                                              // slot 11, 0x801579A0
    virtual int AllowsCameraPitch();                                          // slot 23, 0x801827A8

    void On_80157B38(F32 x, F32 y) asm("AvatarUpdraftSquirrel__Stick");
    void On_80157384() asm("AvatarUpdraftSquirrel__FlapPressed");
    void On_80157404() asm("AvatarUpdraftSquirrel__FlapReleased");
};
SIZE_CHECK(AvatarUpdraftSquirrel, 0x198);
OFFSET_CHECK(AvatarUpdraftSquirrel, on_104, 0x104);
#ifdef UNIT_COPIES       // see game/unit.h
inline int AvatarUpdraftSquirrel::AllowsCameraPitch() { return 1; }
#endif

// Bear form: pushes blocks and slides.
class AvatarRoamBear : public AvatarRoamState {
public:
    AvatarItemUse animalForm;           // 0x110
    FunctorB<AvatarRoamBear> onStick;   // 0x120
    FunctorA<AvatarRoamBear> onJump;    // 0x130
    FunctorA<AvatarRoamBear> onAttack;  // 0x140
    FunctorA<AvatarRoamBear> onPushBlock; // 0x150
    FunctorA<AvatarRoamBear> onPushTreeOver; // 0x160
    FunctorA<AvatarRoamBear> onStartShakeTree; // 0x170
    FunctorA<AvatarRoamBear> onStopShakeTree; // 0x180
    F32 unk_190;
    F32 unk_194;
    U8 footBones[4];                    // 0x198, left and right, for the foot effects
    S32 pushing;                        // 0x19C
    GP(CActor) block;                   // 0x1A0, in reach, can be pushed
    S32 pushingTree;                    // 0x1A4
    S32 shakingTree;                    // 0x1A8
    GP(CActor) tree;                    // 0x1AC, in reach, can be pushed over or shaken
    GP(CActor) pushedTree;              // 0x1B0, the last one that was pushed over
    S32 stepOnGround;                   // 0x1B4, at the start of the step
    S32 stepSurface;                    // 0x1B8
    S32 wasOnGround;                    // 0x1BC, after the step before
    Vec3f normals[6];                   // 0x1C0, ring of the last ground normals
    U32 nextNormal;                     // 0x208
    U32 numNormals;                     // 0x20C
    F32 BearSlideSplinePull;            // 0x210
    F32 BearSlideJoystickYEffect;       // 0x214
    F32 BearSlideJoystickXEffect;       // 0x218

    AvatarRoamBear(CAvatar* avatar, AvatarModeRoam* mode); // 0x80158F8C
    virtual void Init();                                                    // slot 0, 0x801590F4
    virtual void TuningChanged();                                           // slot 1, 0x801591C8
    virtual void Begin();                                                   // slot 5, 0x80159448
    virtual void End();                                                     // slot 6, 0x801598F8
    virtual void Think();                                                   // slot 7, 0x801595FC
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801595B8
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8015966C
    virtual void AfterSteps();                                              // slot 11, 0x80159730
    virtual int ResolveContactForBoth(CActor* other, Contact* contact, U32* mine, U32* theirs); // slot 15, 0x8015A304
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 16, 0x8015A40C
    virtual int GetSaveSize();                                              // slot 25, 0x8015A854
    virtual int Save(void* data, int save);                                 // slot 26, 0x8015A85C

    void OnStick(F32 x, F32 y) asm("AvatarRoamBear__Stick");
    void OnJump() asm("AvatarRoamBear__Jump");
    void OnAttack() asm("AvatarRoamBear__Attack");
    void OnPushBlock() asm("AvatarRoamBear__PushBlock");
    void OnPushTreeOver() asm("AvatarRoamBear__PushTreeOver");
    void OnStartShakeTree() asm("AvatarRoamBear__StartShakeTree");
    void OnStopShakeTree() asm("AvatarRoamBear__StopShakeTree");
};
SIZE_CHECK(AvatarRoamBear, 0x21C);

// Boar form.
class AvatarRoamBoar : public AvatarRoamState {
public:
    AvatarItemUse animalForm;           // 0x110
    FunctorB<AvatarRoamBoar> onStick;   // 0x120
    FunctorA<AvatarRoamBoar> onJump;    // 0x130
    FunctorA<AvatarRoamBoar> onAttack;  // 0x140
    FunctorA<AvatarRoamBoar> onAttack2; // 0x150
    FunctorA<AvatarRoamBoar> onEndAttack; // 0x160
    FunctorA<AvatarRoamBoar> onEndAttack2; // 0x170
    F32 unk_180;
    F32 unk_184;
    U8 footBones[4];                    // 0x188, left and right, for the foot effects

    AvatarRoamBoar(CAvatar* avatar, AvatarModeRoam* mode); // 0x8015A8D4
    virtual void Init();                                                    // slot 0, 0x8015AA0C
    virtual void TuningChanged();                                           // slot 1, 0x8015AA2C
    virtual void Begin();                                                   // slot 5, 0x8015ABA4
    virtual void End();                                                     // slot 6, 0x8015AD54
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8015ACE8
    virtual void AfterSteps();                                              // slot 11, 0x8015AD0C
    virtual int GetSaveSize();                                              // slot 25, 0x8015ADD4
    virtual int Save(void* data, int save);                                 // slot 26, 0x8015ADDC

    void OnStick(F32 x, F32 y) asm("AvatarRoamBoar__Stick");
    void OnJump() asm("AvatarRoamBoar__Jump");
    void OnAttack() asm("AvatarRoamBoar__Attack");
    void OnAttack2() asm("AvatarRoamBoar__Attack2");
    void OnEndAttack() asm("AvatarRoamBoar__EndAttack");
    void OnEndAttack2() asm("AvatarRoamBoar__EndAttack2");
};
SIZE_CHECK(AvatarRoamBoar, 0x18C);

// Point that the tongue of the frog form can take hold of (descriptive name).
struct AvatarTonguePoint {
    Vec3f pos;
    Vec3f direction;                        // 0xC, of the swing
    S32 kind;                               // 0x18, 0 swing, 1 swing along direction, 2 pull the avatar to it
    F32 rangeSq;                            // 0x1C, the swing begins closer than this, squared
};
SIZE_CHECK(AvatarTonguePoint, 0x20);

// Frog form: swings on its tongue.
class AvatarRoamFrog : public AvatarRoamState {
public:
    AvatarItemUse animalForm;           // 0x110
    FunctorB<AvatarRoamFrog> on_120;    // 0x120
    FunctorA<AvatarRoamFrog> on_130;    // 0x130
    FunctorA<AvatarRoamFrog> on_140;    // 0x140
    FunctorA<AvatarRoamFrog> on_150;    // 0x150
    F32 unk_160;
    F32 unk_164;
    U8 footBones[4];                    // 0x168, left and right, for the foot effects
    S32 tonguePhase;                    // 0x16C, 1 thrown, 2 reeled in, 3 attached, 4 swing, 5 release
    Array<AvatarTonguePoint> marks;     // 0x170
    S32 locked;                         // 0x188
    S32 tongue;                         // 0x18C, swoosh handle
    Vec3f tip;                          // 0x190
    Vec3f target;                       // 0x19C
    S32 targetKind;                     // 0x1A8
    F32 rangeSq;                        // 0x1AC
    Vec3f direction;                    // 0x1B0
    U8 jawBone;                         // 0x1BC
    char unk_1BD[0x3];
    F32 length;                         // 0x1C0
    F32 reach;                          // 0x1C4
    F32 unk_1C8;
    Vec3f axis;                         // 0x1CC
    F32 angle;                          // 0x1D8
    Vec3f arm;                          // 0x1DC
    F32 startAngle;                     // 0x1E8, between arm and vertical when the swing began
    F32 swingSide;                      // 0x1EC, 1 or -1
    F32 moveSpeed;                      // 0x1F0, of the avatar on the tongue
    F32 turn;                           // 0x1F4
    S32 canDoubleJump;                  // 0x1F8
    S32 unk_1FC;

    AvatarRoamFrog(CAvatar* avatar, AvatarModeRoam* mode); // 0x8015E044
    virtual void Init();                                                    // slot 0, 0x8015E160
    virtual void TuningChanged();                                           // slot 1, 0x8015E1AC
    virtual void Begin();                                                   // slot 5, 0x8015F0F0
    virtual void End();                                                     // slot 6, 0x8015FE34
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8015F25C
    virtual void Step(F32 dt);                                              // slot 9, 0x8015F280
    virtual void AfterSteps();                                              // slot 11, 0x8015F2AC
    virtual int GetSaveSize();                                              // slot 25, 0x801606F0
    virtual int Save(void* data, int save);                                 // slot 26, 0x801606F8

    void On_8015FEA0(F32 x, F32 y) asm("AvatarRoamFrog__OnStick");
    void On_8015E1B0() asm("AvatarRoamFrog__OnJumpPressed");
    void On_8015E2A8() asm("AvatarRoamFrog__OnTonguePressed");
    void On_8015E29C() asm("AvatarRoamFrog__OnTongueReleased");
};
SIZE_CHECK(AvatarRoamFrog, 0x200);
OFFSET_CHECK(AvatarRoamFrog, length, 0x1C0);

// Guardian form.
class AvatarRoamGuardian : public AvatarRoamState {
public:
    FunctorB<AvatarRoamGuardian> onStick; // 0x110
    FunctorA<AvatarRoamGuardian> onThrow; // 0x120
    FunctorA<AvatarRoamGuardian> onCatch; // 0x130
    FunctorA<AvatarRoamGuardian> onEndCatch; // 0x140
    F32 unk_150;
    F32 unk_154;
    U8 footBones[2];                    // 0x158
    U8 handleBones[2];                  // 0x15A
    S32 leftBlocked;                    // 0x15C
    S32 rightBlocked;                   // 0x160
    S32 catching;                       // 0x164
    F32 catchTime;                      // 0x168, seconds left
    S32 holding;                        // 0x16C, a fireball
    S32 savedWeapon;                    // 0x170, CAvatar::unk_6374, not put back
    GP(char) fireEmitter;               // 0x174, id of an Emitter
    Vec3f firePos;                      // 0x178, of the fireball
    S32 savedCameraMode;                // 0x184
    F32 unk_188;
    S32 fireball;                       // 0x18C, weapon type of the one that is held, -1 for none
    S32 throwing;                       // 0x190
    S32 hand;                           // 0x194, AvatarWeapons::hand for the throw
    GP(Light) light;                    // 0x198, of the fireball
    S32 fireSound;                      // 0x19C, loop

    AvatarRoamGuardian(CAvatar* avatar, AvatarModeRoam* mode); // 0x8017C568
    virtual void Init();                                                    // slot 0, 0x8017C644
    virtual void TuningChanged();                                           // slot 1, 0x8017C674
    virtual void Begin();                                                   // slot 5, 0x8017C7B4
    virtual void End();                                                     // slot 6, 0x8017CC58
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8017CA30
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8017CAC8
    virtual void AfterSteps();                                              // slot 11, 0x8017CA84
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8017CF48
    virtual int OnHit(int pos, int dir, int kind, int a, float speed, float damage, U32* flags); // slot 24, 0x8017CFAC
    virtual int GetSaveSize();                                              // slot 25, 0x8017D508
    virtual int Save(void* data, int save);                                 // slot 26, 0x8017D510

    void OnStick(F32 x, F32 y) asm("AvatarRoamGuardian__OnStick");
    void OnThrow() asm("AvatarRoamGuardian__Throw");
    void OnCatch() asm("AvatarRoamGuardian__StartCatch");
    void OnEndCatch() asm("AvatarRoamGuardian__EndCatch");
};
SIZE_CHECK(AvatarRoamGuardian, 0x1A0);

// Chicken suit: flaps, glides and throws eggs.
class AvatarRoamChicken : public AvatarRoamState {
public:
    FunctorB<AvatarRoamChicken> onStick; // 0x110
    FunctorA<AvatarRoamChicken> onDropEgg; // 0x120
    FunctorA<AvatarRoamChicken> onFlap; // 0x130
    FunctorA<AvatarRoamChicken> onFlapReleased; // 0x140
    FunctorA<AvatarRoamChicken> onJump; // 0x150
    FunctorA<AvatarRoamChicken> onCameraPressed; // 0x160
    FunctorA<AvatarRoamChicken> onCameraReleased; // 0x170
    LazyValue<AvatarRoamChicken, F32> glide; // 0x180, CAvatar::chickenMeter
    F32 startTime;                      // 0x198
    F32 savedCameraDistance;            // 0x19C
    F32 savedCameraHeight;              // 0x1A0
    F32 savedCameraFocalHeight;         // 0x1A4
    F32 liftGoal;                       // 0x1A8, raised by each flap
    F32 liftNow;                        // 0x1AC, follows liftGoal
    F32 lift;                           // 0x1B0, liftNow cut to 1, the value of chickenMeter
    F32 flapDrag;                       // 0x1B4
    F32 glideDrag;                      // 0x1B8
    F32 flapTimer;                      // 0x1BC
    F32 eggCooldown;                    // 0x1C0
    U32 flags;                          // 0x1C4
    S32 unk_1C8;
    GP(char) effect;                    // 0x1CC
    U8 footBones[4];                    // 0x1D0, left and right, for the foot effects

    AvatarRoamChicken(CAvatar* avatar, AvatarModeRoam* mode); // 0x8015C798
    virtual void Init();                                                    // slot 0, 0x8015C918
    virtual void TuningChanged();                                           // slot 1, 0x8015CA20
    virtual void Begin();                                                   // slot 5, 0x8015CE18
    virtual void End();                                                     // slot 6, 0x8015DBE0
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8015D064
    virtual void AfterSteps();                                              // slot 11, 0x8015D0E4
    virtual int GetSaveSize();                                              // slot 25, 0x8015DE98
    virtual int Save(void* data, int save);                                 // slot 26, 0x8015DEA0

    void OnStick(F32 x, F32 y) asm("AvatarRoamChicken__Stick");
    void OnDropEgg() asm("AvatarRoamChicken__DropEgg");
    void OnFlap() asm("AvatarRoamChicken__Flap");
    void OnFlapReleased() asm("AvatarRoamChicken__FlapReleased");
    void OnJump() asm("AvatarRoamChicken__Jump");
    void OnCameraPressed() asm("AvatarRoamChicken__CameraPressed");
    void OnCameraReleased() asm("AvatarRoamChicken__CameraReleased");
    void ComputeGlide() asm("AvatarRoamChicken__ComputeGlide");
};
SIZE_CHECK(AvatarRoamChicken, 0x1D4);

// Flapping up in an updraft.
class AvatarUpdraftChicken : public AvatarUpdraftState {
public:
    FunctorB<AvatarUpdraftChicken> on_F4; // 0xF4
    FunctorA<AvatarUpdraftChicken> on_104; // 0x104
    FunctorA<AvatarUpdraftChicken> on_114; // 0x114
    F32 speed;                          // 0x124, running average
    F32 flapTimeLeft;                   // 0x128
    S32 flapPressed;                    // 0x12C
    S32 centred;                        // 0x130, on the axis of the updraft
    GP(char) effect;                    // 0x134
    F32 ChickenUpdraftFlapTime;         // 0x138
    F32 ChickenUpdraftSpeedStep;        // 0x13C
    F32 ChickenUpdraftOvershootSpeed;   // 0x140
    F32 ChickenUpdraftMaxSpeed;         // 0x144
    F32 ChickenUpdraftTargetPressedSpeed; // 0x148
    F32 ChickenUpdraftTargetReleasedSpeed; // 0x14C
    F32 ChickenUpdraftSpeedTau;         // 0x150
    F32 ChickenUpdraftTimeConstant;     // 0x154
    F32 ChickenUpdraftMaxTurnRate;      // 0x158
    F32 ChickenUpdraftMaxFlapSpeed;     // 0x15C
    F32 ChickenUpdraftHorizontalTimeConstant; // 0x160
    F32 ChickenUpdraftTurnTimeConstant; // 0x164
    F32 ChickenUpdraftCushionSlope;     // 0x168
    F32 ChickenUpdraftCushionHeight;    // 0x16C

    AvatarUpdraftChicken(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x80156274
    virtual void Init();                                                    // slot 0, 0x8015632C
    virtual void Begin();                                                   // slot 5, 0x801566B0
    virtual void End();                                                     // slot 6, 0x80156A58
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8015685C
    virtual void AfterSteps();                                              // slot 11, 0x8015692C
    virtual int AllowsCameraPitch();                                          // slot 23, 0x801827B0
    virtual int GetSaveSize();                                              // slot 25, 0x80156E20
    virtual int Save(void* data, int save);                                 // slot 26, 0x80156E28

    void On_80156AD4(F32 x, F32 y) asm("AvatarUpdraftChicken__Stick");
    void On_801565DC() asm("AvatarUpdraftChicken__FlapPressed");
    void On_801566A4() asm("AvatarUpdraftChicken__FlapReleased");
};
SIZE_CHECK(AvatarUpdraftChicken, 0x170);
#ifdef UNIT_COPIES       // see game/unit.h
inline int AvatarUpdraftChicken::AllowsCameraPitch() { return 1; }
#endif

// Value and rate of a stick axis with the short flicks filtered out.
struct AvatarFlick {
    F32 value;
    F32 rate;
};
SIZE_CHECK(AvatarFlick, 0x8);

// Carrying the flea: aims, throws it or hands it over.
class AvatarRoamFlea : public AvatarRoamState {
public:
    FunctorA<AvatarRoamFlea> on_110;    // 0x110
    FunctorA<AvatarRoamFlea> on_120;    // 0x120
    FunctorA<AvatarRoamFlea> on_130;    // 0x130
    FunctorB<AvatarRoamFlea> on_140;    // 0x140
    S32 step;                           // 0x150
    GP(CActor) flea;                    // 0x154, a CMover
    Vec3f direction;                    // 0x158
    GP(CActor) target;                  // 0x164, a CSimple
    Vec3f grip;                         // 0x168, position of the flea in the space of the target
    F32 timer;                          // 0x174
    S32 accepted;                       // 0x178
    F32 lean;                           // 0x17C
    F32 hintTime;                       // 0x180
    S32 hints;                          // 0x184
    S32 hintShown;                      // 0x188
    S32 hasFlea;                        // 0x18C, the level has one
    GP(char) reticle;                   // 0x190
    Vec3f aimPoint;                     // 0x194
    GP(char) effect;                    // 0x1A0
    U8 bone;                            // 0x1A4
    char unk_1A5[0x3];
    Vec3f anchor;                       // 0x1A8
    Vec3f startDirection;               // 0x1B4
    F32 startPitch;                     // 0x1C0
    F32 startYaw;                       // 0x1C4
    F32 aimPitch;                       // 0x1C8
    F32 aimYaw;                         // 0x1CC
    F32 shownPitch;                     // 0x1D0
    F32 shownYaw;                       // 0x1D4
    F32 roll;                           // 0x1D8
    F32 rollTarget;                     // 0x1DC
    F32 rollRate;                       // 0x1E0
    F32 distance;                       // 0x1E4
    Vec3f savedUp;                      // 0x1E8, of the camera
    F32 stickTimes[64];                 // 0x1F4, ring of the last stick positions
    F32 stickX[64];                     // 0x2F4
    F32 stickY[64];                     // 0x3F4
    S32 stickCursor;                    // 0x4F4
    AvatarFlick flickX;                 // 0x4F8
    AvatarFlick flickY;                 // 0x500

    AvatarRoamFlea(CAvatar* avatar, AvatarModeRoam* mode); // 0x80161CF0
    ~AvatarRoamFlea();                                  // 0x80161F8C
    virtual void Begin();                                                   // slot 5, 0x80162004
    virtual void End();                                                     // slot 6, 0x80162618
    virtual void Think();                                                   // slot 7, 0x801627EC
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801827B8
    virtual void Step(F32 dt);                                              // slot 9, 0x801827BC
    virtual void EndStep(F32 dt);                                           // slot 10, 0x801827C0
    virtual void AfterSteps();                                              // slot 11, 0x801632C4
    virtual void AdjustModelMatrix();                                         // slot 12, 0x80165690
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x801651A4

    void On_80163C28() asm("AvatarRoamFlea__Cancel");
    void On_80163DAC() asm("AvatarRoamFlea__ThrowOrBite");
    void On_80163EFC() asm("AvatarRoamFlea__LetGo");
    void On_80163F9C(F32 x, F32 y) asm("AvatarRoamFlea__OnStick");
};
SIZE_CHECK(AvatarRoamFlea, 0x508);
OFFSET_CHECK(AvatarRoamFlea, anchor, 0x1A8);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarRoamFlea::BeginStep(F32 dt) {}
inline void AvatarRoamFlea::Step(F32 dt) {}
inline void AvatarRoamFlea::EndStep(F32 dt) {}
#endif

// Free look through the scope.
class AvatarRoamTelescope : public AvatarRoamState {
public:
    FunctorA<AvatarRoamTelescope> on_110; // 0x110
    FunctorB<AvatarRoamTelescope> on_120; // 0x120
    GP(CActor) telescope;               // 0x130, a CDevice
    Vec3f direction;                    // 0x134
    F32 restPitch;                      // 0x140
    F32 restYaw;                        // 0x144
    F32 pitch;                          // 0x148
    F32 yaw;                            // 0x14C
    Vec3f savedUp;                      // 0x150, of the camera
    F32 zoom;                           // 0x15C, 5 to 40
    F32 savedFov;                       // 0x160
    S32 overlay[4];                     // 0x164, effect handles of the quads

    AvatarRoamTelescope(CAvatar* avatar, AvatarModeRoam* mode); // 0x8000435C
    ~AvatarRoamTelescope();                               // 0x80004404
    virtual void Begin();                                                   // slot 5, 0x80004438
    virtual void End();                                                     // slot 6, 0x80004A90
    virtual void Think() {}                                                   // slot 7, 0x80005014
    virtual void AfterSteps() {}                                              // slot 11, 0x80005018
    virtual void BeginStep(F32 dt) {}                                         // slot 8, 0x8000501C
    virtual void Step(F32 dt) {}                                              // slot 9, 0x80005020
    virtual void EndStep(F32 dt) {}                                           // slot 10, 0x80005024
    virtual void HandleEvent(int id, void* data, CActor* sender) {}           // slot 21, 0x80005028

    void On_80004BDC() asm("AvatarRoamTelescope__OnLeave");
    void On_80004C00(F32 x, F32 y) asm("AvatarRoamTelescope__OnStick");
};
SIZE_CHECK(AvatarRoamTelescope, 0x174);

// Index of the state that runs in the roam mode, the result of AvatarModeRoam__GetStateId (descriptive names).
enum AvatarRoamStateId {
    AVATAR_ROAM_STANDARD = 0,
    AVATAR_ROAM_SHEEP = 1,
    AVATAR_ROAM_CARRY = 2,                  // AvatarRoamBoomDust
    AVATAR_ROAM_WEB = 3,
    AVATAR_ROAM_TRAMPOLINE = 4,
    AVATAR_ROAM_GO_TO = 5,                  // AvatarRoamGoTo
    AVATAR_ROAM_WALL_SPLAT = 6,
    AVATAR_ROAM_SQUIRREL = 7,
    AVATAR_ROAM_BEAR = 8,
    AVATAR_ROAM_BOAR = 9,
    AVATAR_ROAM_FROG = 10,
    AVATAR_ROAM_TRANSFORM = 11,
    AVATAR_ROAM_CHICKEN = 12,
    AVATAR_ROAM_FLEA = 13,
    AVATAR_ROAM_LOOK = 14,                  // AvatarRoamTelescope
    AVATAR_ROAM_GUARDIAN = 15
};

// Copy of the box of the avatar that is tested against the ground (descriptive name), vtable 0x8036C6F0.
class AvatarGroundVolume : public CollisionInterface {
public:
    GP(ObbShape) body;                      // 0x04, the box of the avatar
    OwnedObbShape box;                      // 0x08
    virtual void* GetCollisionShape(); // slot 0, 0x8013DBD0
};
SIZE_CHECK(AvatarGroundVolume, 0x60);

// Shape tree with that volume: remembers whether the last contact was with ground less than 35 degrees steep. The vtable
// is 0x8036C6C0.
class AvatarGroundProbe : public CollisionInterface {
public:
    S32 hit;                                // 0x04
    AvatarGroundVolume volume;              // 0x08

    AvatarGroundProbe(ObbShape* body);                      // 0x8013D680
    virtual void* GetCollisionShape();                 // slot 0, 0x8013D6F0
    virtual int RejectsPair(CollisionPair* pair); // slot 1, 0x8013D700
    virtual CollisionInterface* NextChild();   // slot 3, 0x8013D7D0
};
SIZE_CHECK(AvatarGroundProbe, 0x68);

// Mode 11, on foot, in all forms.
class AvatarModeRoam : public AvatarMode {
public:
    // Input handlers that several states put into their input maps.
    FunctorA<AvatarModeRoam> onUseDevice; // 0x8
    FunctorA<AvatarModeRoam> onStartStandard; // 0x18
    FunctorA<AvatarModeRoam> onTakeTouched; // 0x28
    FunctorA<AvatarModeRoam> onInteraction3; // 0x38
    FunctorA<AvatarModeRoam> onStartUseShrine; // 0x48
    FunctorA<AvatarModeRoam> onInteraction5; // 0x58
    FunctorA<AvatarModeRoam> onInteraction11; // 0x68
    FunctorA<AvatarModeRoam> onInteraction6; // 0x78
    FunctorA<AvatarModeRoam> onTurnDevice; // 0x88
    FunctorA<AvatarModeRoam> onInteraction8; // 0x98
    FunctorA<AvatarModeRoam> onStartSheep; // 0xA8
    FunctorA<AvatarModeRoam> onStartCarry; // 0xB8
    FunctorA<AvatarModeRoam> onStartFlea; // 0xC8
    FunctorA<AvatarModeRoam> onUseAnimalTotem; // 0xD8
    FunctorA<AvatarModeRoam> onShowAlchemyCards; // 0xE8
    FunctorA<AvatarModeRoam> onUseChooseAnimal; // 0xF8
    FunctorA<AvatarModeRoam> onStartLook; // 0x108
    FunctorA<AvatarModeRoam> onSendUseEvent; // 0x118
    AvatarRoamTuning tuning;            // 0x128
    GP(AvatarRoamState) state;          // 0x638
    GP(AvatarRoamState) next;           // 0x63C
    AvatarRoamStandard standard;        // 0x640
    AvatarRoamSheep sheep;              // 0x988
    AvatarRoamBoomDust carry;           // 0xAC8
    AvatarRoamWeb web;                  // 0xF9C
    AvatarRoamTrampoline trampoline;    // 0x10D4
    AvatarRoamGoTo goTo;             // 0x1204
    AvatarRoamWallSplat wallSplat;      // 0x137C
    AvatarRoamTransform transform;      // 0x14D0
    AvatarRoamSquirrel squirrel;        // 0x1608
    AvatarRoamBear bear;                // 0x183C
    AvatarRoamBoar boar;                // 0x1A58
    AvatarRoamFrog frog;                // 0x1BE4
    AvatarRoamChicken chicken;          // 0x1DE4
    AvatarRoamFlea flea;                // 0x1FB8
    AvatarRoamTelescope look;             // 0x24C0
    AvatarRoamGuardian guardian;        // 0x2634
    F32 maxSlopeCos;                    // 0x27D4
    F32 slickSlopeCos;                  // 0x27D8
    S32 numSampleDirections;            // 0x27DC
    GP(Vec2f) sampleDirections;         // 0x27E0, unit vectors around the feet
    S32 yawMode;                        // 0x27E4, AvatarYawMode
    F32 yawTimeScale;                   // 0x27E8, for AVATAR_YAW_SPRING
    F32 goalYaw;                        // 0x27EC
    F32 goalYawRate;                    // 0x27F0
    S32 speedMode;                      // 0x27F4, AvatarSpeedMode
    F32 goalSpeed;                      // 0x27F8
    F32 moveYaw;                        // 0x27FC, heading of the movement, see AvatarSpeedMode
    F32 fallDrag;                       // 0x2800
    F32 timeInAir;                      // 0x2804
    S32 unk_2808;
    S32 doubleJumping;                  // 0x280C, the second jump in the air
    S32 midAirDashing;                  // 0x2810
    F32 midAirDashTime;                 // 0x2814, seconds left
    S32 dashes;                         // 0x2818, mid-air dashes since the jump
    S32 rotationLocked;                 // 0x281C, by the animation script
    S32 translationLocked;              // 0x2820
    S32 onGround;                       // 0x2824
    GP(CActor) ground;                  // 0x2828, the actor stood on
    S32 surface;                        // 0x282C
    F32 heightAboveGround;              // 0x2830
    Vec3f groundNormal;                 // 0x2834
    F32 groundHeight;                   // 0x2840
    Vec3f groundPos;                    // 0x2844
    S32 steep;                          // 0x2850
    F32 forwardSpeed;                   // 0x2854
    S32 wasOnGround;                    // 0x2858
    GP(CActor) oldGround;               // 0x285C
    S32 oldSurface;                     // 0x2860
    F32 oldHeightAboveGround;           // 0x2864
    Vec3f oldGroundPos;                 // 0x2868
    F32 contactRise;                    // 0x2874, how far the contacts of this step moved the avatar up from the ground
    Vec3f localFacing;                  // 0x2878, these five in the space of the ground, from the start of the step
    Vec3f localNormal;                  // 0x2884, of the ground
    Vec3f localPos;                     // 0x2890
    Vec3f localMove;                    // 0x289C, velocity along the ground
    F32 localTurnRate;                  // 0x28A8
    F32 stepGoalSpeed;                  // 0x28AC, goalSpeed at the start of the step
    Vec3f push;                         // 0x28B0
    S32 onGroundLastFrame;              // 0x28BC
    S32 landed;                         // 0x28C0, in this frame
    S32 leftGround;                     // 0x28C4, in this frame
    S32 jumpStarted;                    // 0x28C8, a jump or a dash, in this frame
    S32 jumpTurnDue;                    // 0x28CC, the first step turns the velocity to goalYaw
    S32 unk_28D0;
    S32 trackFeet;                      // 0x28D4, use footLift
    F32 footLift;                       // 0x28D8, height of the feet above the bottom of the body, from the animation
    F32 footLiftChange;                 // 0x28DC
    U8 toesLeftBone;                    // 0x28E0
    U8 toesRightBone;                   // 0x28E1
    char unk_28E2[0x2];
    F32 stepTime;                       // 0x28E4
    F32 smoothVerticalSpeed;            // 0x28E8, a jump starts with it
    F32 lastBoostTime;                  // 0x28EC, animation time of the last speed boost of a jump
    AvatarGroundProbe probe;            // 0x28F0
    S32 lastFootprintFoot;              // 0x2958
    F32 midAirDashDrag;                 // 0x295C, gravity / MinMidAirDashDescentSpeed
    S32 thrown;                         // 0x2960, by a hit
    S32 thrownForward;                  // 0x2964
    S32 startWithoutControl;            // 0x2968, the next Begin goes to the wall splat
    S32 harmfulSurface;                 // 0x296C, the one stood on, -1 for none
    F32 harmfulSurfaceTime;             // 0x2970, until it hurts
    S32 footFireEffects[2];             // 0x2974, ids of attached emitters
    S32 slideSound;                     // 0x297C, loop
    S32 unk_2980;
    EventFunctor<AvatarModeRoam> onTrackFeet; // 0x2984
    EventFunctor<AvatarModeRoam> onGetProneOrientation; // 0x2994
    EventFunctor<AvatarModeRoam> onGetWallOrientation; // 0x29A4
    EventFunctor<AvatarModeRoam> onOverrideZVel; // 0x29B4
    LazyValue<AvatarModeRoam, RayHit> groundHit; // 0x29C4, CAvatar::groundHit
    LazyValue<AvatarModeRoam, S32> isOnGround; // 0x2A1C, CAvatar::isOnGround
    LazyValue<AvatarModeRoam, F32> floorHeight; // 0x2A34, CAvatar::floorHeight
    LazyValue<AvatarModeRoam, F32> ceilingHeight; // 0x2A4C, CAvatar::ceilingHeight
    LazyValue<AvatarModeRoam, S32> control; // 0x2A64, CAvatar::control

    AvatarModeRoam(CAvatar* avatar);                    // 0x8012FB14
    ~AvatarModeRoam();                                  // 0x8013027C
    virtual void Init();                                                    // slot 0, 0x80130334
    virtual void TuningChanged();                                           // slot 1, 0x80130564
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80130C48
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80130C50
    virtual void Appear();                                          // slot 4, 0x801310C4
    virtual void UpdateAppear();                                          // slot 5, 0x80131240
    virtual int WantsControl();                                             // slot 6, 0x80131974
    virtual AvatarState* Begin();                                           // slot 7, 0x8013134C
    virtual void End();                                                     // slot 8, 0x8013182C
    virtual AvatarState* Continue();                                        // slot 9, 0x8013197C
    virtual void Update(F32 dt);                                            // slot 10, 0x80136664
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float speed, float damage); // slot 11, 0x80138210
    virtual int GetSaveSize();                                              // slot 12, 0x8013CD54
    virtual int Save(void* data, int save);                                 // slot 13, 0x8013CD90

    bool OnSteepGround() const
    {
        bool result = false;
        if (onGround && steep) result = true;
        return result;
    }
    // How the next steps turn and move the avatar.
    void SetYaw(int mode, float yaw, float rate, float timeScale)
    {
        yawMode = mode;
        goalYaw = yaw;
        goalYawRate = rate;
        yawTimeScale = timeScale;
    }
    void SetSpeed(int mode, float speed, float yaw)
    {
        speedMode = mode;
        goalSpeed = speed;
        moveYaw = yaw;
    }

    void OnUseDevice() asm("AvatarModeRoam__UseDevice");
    void OnStartStandard() asm("AvatarModeRoam__StartStandard");
    void OnTakeTouched() asm("AvatarModeRoam__TakeTouched");
    void OnInteraction3() asm("AvatarModeRoam__StartInteraction3");
    void OnStartUseShrine() asm("AvatarModeRoam__StartUseShrine");
    void OnInteraction5() asm("AvatarModeRoam__StartInteraction5");
    void OnInteraction11() asm("AvatarModeRoam__StartInteraction11");
    void OnInteraction6() asm("AvatarModeRoam__StartInteraction6");
    void OnTurnDevice() asm("AvatarModeRoam__TurnDevice");
    void OnInteraction8() asm("AvatarModeRoam__StartInteraction8");
    void OnStartSheep() asm("AvatarModeRoam__StartSheep");
    void OnStartCarry() asm("AvatarModeRoam__StartCarry");
    void OnStartFlea() asm("AvatarModeRoam__StartFlea");
    void OnUseAnimalTotem() asm("AvatarModeRoam__UseAnimalTotem");
    void OnShowAlchemyCards() asm("AvatarModeRoam__ShowAlchemyCards");
    void OnUseChooseAnimal() asm("AvatarModeRoam__UseChooseAnimal");
    void OnStartLook() asm("AvatarModeRoam__StartLook");
    void OnSendUseEvent() asm("AvatarModeRoam__SendUseEvent");
    void TrackFeet(int thread) asm("TrackFeet_801398A4");
    void GetProneOrientation(int thread) asm("GetProneOrientation");
    void GetWallOrientation(int thread) asm("GetWallOrientation");
    void OverrideZVel(int thread) asm("OverrideZVel_80139A34");
    void ComputeGroundHit() asm("AvatarModeRoam__ComputeGroundHit");
    void ComputeIsOnGround() asm("AvatarModeRoam__ComputeIsOnGround");
    void ComputeFloorHeight() asm("AvatarModeRoam__ComputeFloorHeight");
    void ComputeCeilingHeight() asm("AvatarModeRoam__ComputeCeilingHeight");
    void ComputeControl() asm("AvatarModeRoam__ComputeControl");
#ifdef UNIT_COPIES       // see game/unit.h
    // Retail has the constants of these members; its linker dropped the code, which is a guess here.
    void Dropped1(Vec3f* out) { out->x = 1.0f; out->y = 0.0f; }
    void Dropped2(F32* out) { out[0] = 5.0f; out[1] = 0.25f; out[2] = 8.0f; out[3] = 2.0f; }
    int Dropped3(float speed) { return speed < 5.0f && (__builtin_fabsf(speed) < 1e-07f || speed > 0.0f); }
    void Dropped4(Vec3f* out) { out->x = 1.0f; out->y = 0.0f; }
    int Dropped5(const Vec3f& v) { return v.x > 0.0f; }
    int Dropped6(const Vec3f& v) { return v.y > 0.0f; }
#endif
};
SIZE_CHECK(AvatarModeRoam, 0x2A7C);
#ifdef UNIT_COPIES       // see game/unit.h
extern "C" inline void ScriptThunk_JumpLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { JumpLaunch(mode); }
extern "C" inline void ScriptThunk_MidAirDashLaunch(ts_Actor* ts, int thread, AvatarModeRoam* mode) { MidAirDashLaunch(mode); }
extern "C" inline void ScriptThunk_VariableHeightJump(ts_Actor* ts, int thread, AvatarModeRoam* mode) { VariableHeightJump(mode, thread); }
extern "C" inline void ScriptThunk_Footprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { Footprint(mode); }
extern "C" inline void ScriptThunk_RollParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { RollParticle(mode); }
extern "C" inline void ScriptThunk_SlideParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SlideParticle(mode); }
extern "C" inline void ScriptThunk_LandParticle(ts_Actor* ts, int thread, AvatarModeRoam* mode) { LandParticle(mode); }
extern "C" inline void ScriptThunk_TestFootprint(ts_Actor* ts, int thread, AvatarModeRoam* mode) { TestFootprint(mode); }
extern "C" inline void ScriptThunk_HitTripWire(ts_Actor* ts, int thread, AvatarModeRoam* mode) { HitTripWire(mode); }
extern "C" inline void ScriptThunk_SetZVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetZVel(mode); }
extern "C" inline void ScriptThunk_SetYVel(ts_Actor* ts, int thread, AvatarModeRoam* mode) { SetYVel(mode); }
#endif

// Flying in the updraft of a fan.
class AvatarUpdraftFan : public AvatarUpdraftState {
public:
    FunctorB<AvatarUpdraftFan> on_F4; // 0xF4
    FunctorA<AvatarUpdraftFan> on_104; // 0x104
    FunctorA<AvatarUpdraftFan> on_114; // 0x114
    F32 FanUpdraftMaxPitchRate;         // 0x124
    F32 FanUpdraftPitchTimeConstant;    // 0x128
    F32 FanUpdraftMaxTurnRate;          // 0x12C
    F32 FanUpdraftTimeConstant;         // 0x130
    F32 FanUpdraftForwardThrust;        // 0x134
    F32 FanUpdraftHorizontalTimeConstant; // 0x138
    F32 FanUpdraftTurnTimeConstant;     // 0x13C
    F32 FanUpdraftBottomSpeed;          // 0x140
    F32 FanUpdraftCushionHeight;        // 0x144
    F32 FanUpdraftMaxAscent;            // 0x148
    F32 FanUpdraftMaxDescent;           // 0x14C
    F32 FanUpdraftNeutralPitch;         // 0x150
    F32 FanUpdraftBreakpointHorizPitch; // 0x154
    F32 FanUpdraftBreakpointHorizSpeed; // 0x158
    F32 FanUpdraftPeakHorizPitch;       // 0x15C
    F32 FanUpdraftPeakHorizSpeed;       // 0x160
    F32 accepted[7];                    // 0x164, the last well formed curves, from FanUpdraftMaxAscent on
    F32 ascentCurve[3];                 // 0x180, polynomials fitted to the curves
    F32 slowSpeedFactor;                // 0x18C, speed / pitch squared, below the breakpoint
    F32 speedCurve[4];                  // 0x190
    F32 cushionSlope;                   // 0x1A0, of the climb speed near the bottom
    F32 unk_1A4;
    F32 thrust;                         // 0x1A8

    AvatarUpdraftFan(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x8011E7A4
    virtual void Init();                                                    // slot 0, 0x8011E8BC
    virtual void TuningChanged();                                           // slot 1, 0x8011EBC8
    virtual void Begin();                                                   // slot 5, 0x8011F058
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8011F11C
    virtual int AllowsCameraPitch();                                          // slot 23, 0x80182950

    void On_8011EFE4(F32 x, F32 y) asm("AvatarUpdraftFan__OnStick");
    void On_8011E8A0() asm("AvatarUpdraftFan__OnThrust");
    void On_8011E8AC() asm("AvatarUpdraftFan__OnThrustEnd");
};
SIZE_CHECK(AvatarUpdraftFan, 0x1AC);
#ifdef UNIT_COPIES       // see game/unit.h
// The player may pitch the follow camera while the avatar flies.
inline int AvatarUpdraftFan::AllowsCameraPitch() { return 1; }
#endif

// Flying in a fixed arena, a copy of AvatarUpdraftFan with its own limits.
class AvatarArenaUpdraft : public AvatarUpdraftState {
public:
    FunctorB<AvatarArenaUpdraft> on_F4; // 0xF4
    FunctorA<AvatarArenaUpdraft> on_104; // 0x104
    FunctorA<AvatarArenaUpdraft> on_114; // 0x114
    FunctorA<AvatarArenaUpdraft> on_124; // 0x124
    F32 FanUpdraftMaxPitchRate;         // 0x134
    F32 FanUpdraftPitchTimeConstant;    // 0x138
    F32 FanUpdraftMaxTurnRate;          // 0x13C
    F32 FanUpdraftTimeConstant;         // 0x140
    F32 FanUpdraftForwardThrust;        // 0x144
    F32 FanUpdraftHorizontalTimeConstant; // 0x148
    F32 FanUpdraftTurnTimeConstant;     // 0x14C
    F32 FanUpdraftBottomSpeed;          // 0x150
    F32 FanUpdraftCushionHeight;        // 0x154
    F32 FanUpdraftMaxAscent;            // 0x158
    F32 FanUpdraftMaxDescent;           // 0x15C
    F32 FanUpdraftNeutralPitch;         // 0x160
    F32 FanUpdraftBreakpointHorizPitch; // 0x164
    F32 FanUpdraftBreakpointHorizSpeed; // 0x168
    F32 FanUpdraftPeakHorizPitch;       // 0x16C
    F32 FanUpdraftPeakHorizSpeed;       // 0x170
    F32 accepted[7];                    // 0x174, the last well formed curves, from FanUpdraftMaxAscent on
    F32 ascentCurve[3];                 // 0x190, polynomials fitted to the curves
    F32 slowSpeedFactor;                // 0x19C, speed / pitch squared, below the breakpoint
    F32 speedCurve[4];                  // 0x1A0
    F32 cushionSlope;                   // 0x1B0, of the climb speed near the bottom
    F32 unk_1B4;
    F32 thrust;                         // 0x1B8
    S32 inWanderlands;                  // 0x1BC

    AvatarArenaUpdraft(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x8017B40C
    virtual void Init();                                                    // slot 0, 0x8017B578
    virtual void TuningChanged();                                           // slot 1, 0x8017B8B4
    virtual void UpdateAppear();                                         // slot 4, 0x8017C480
    virtual void Begin();                                                   // slot 5, 0x8017C050
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8017C23C
    virtual int AllowsCameraPitch();                                          // slot 23, 0x80182958

    void On_8017BCDC(F32 x, F32 y) asm("AvatarArenaUpdraft__OnStick");
    void On_8017B55C() asm("AvatarArenaUpdraft__ThrustOn");
    void On_8017B568() asm("AvatarArenaUpdraft__ThrustOff");
    void On_8017B558() asm("AvatarArenaUpdraft__IgnoreInput");
};
SIZE_CHECK(AvatarArenaUpdraft, 0x1C0);
#ifdef UNIT_COPIES       // see game/unit.h
inline int AvatarArenaUpdraft::AllowsCameraPitch() { return 1; }
#endif

// Updraft that carries the avatar, the value of CAvatar::updraft.
struct AvatarUpdraft {
    F32 strength;                           // negative: none
    F32 bottom;                             // heights
    F32 top;
    Vec3f pos;                              // 0x0C, the axis
};
SIZE_CHECK(AvatarUpdraft, 0x18);

// A target that a value approaches with a time constant.
struct AvatarDrive {
    S32 byAngle;                            // want is an angle, not a rate
    F32 want;
    F32 timeConstant;
};
SIZE_CHECK(AvatarDrive, 0xC);

// Mode 8, flying. The fields after the states are the flight model that all of them share.
class AvatarModeUpdraft : public AvatarMode {
public:
    GP(AvatarUpdraftState) state;       // 0x8
    GP(AvatarUpdraftState) next;        // 0xC
    AvatarUpdraftFan fan;        // 0x10
    AvatarUpdraftSquirrel squirrel;     // 0x1BC
    AvatarUpdraftChicken chicken;       // 0x354
    AvatarArenaUpdraft arena;      // 0x4C4
    F32 yawRate;                        // 0x684
    F32 pitch;                          // 0x688
    F32 pitchRate;                      // 0x68C
    F32 bank;                           // 0x690
    F32 bankRate;                       // 0x694
    F32 oldYawRate;                     // 0x698
    F32 oldPitch;                       // 0x69C
    F32 oldPitchRate;                   // 0x6A0
    F32 oldBank;                        // 0x6A4
    F32 oldBankRate;                    // 0x6A8
    AvatarDrive yawTo;                  // 0x6AC
    AvatarDrive pitchTo;                // 0x6B8
    F32 speed;                          // 0x6C4, wanted
    F32 speedTimeConstant;              // 0x6C8
    F32 climb;                          // 0x6CC, wanted
    F32 climbTimeConstant;              // 0x6D0
    AvatarDrive bankTo;                 // 0x6D4
    S32 fixedVelocity;                  // 0x6E0, use velocity, not speed and climb
    Vec3f velocity;                     // 0x6E4
    LazyValue<AvatarModeUpdraft, AvatarUpdraft> updraft; // 0x6F0, CAvatar::updraft

    AvatarModeUpdraft(CAvatar* avatar);                 // 0x80151720
    virtual void Init();                                                    // slot 0, 0x801517D4
    virtual void TuningChanged();                                           // slot 1, 0x801518D0
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80151910
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80151944
    virtual void Appear();                                          // slot 4, 0x80182960
    virtual void UpdateAppear();                                          // slot 5, 0x80152CA0
    virtual int WantsControl();                                             // slot 6, 0x80151A98
    virtual AvatarState* Begin();                                           // slot 7, 0x80151AF4
    virtual void End();                                                     // slot 8, 0x80151DA8
    virtual AvatarState* Continue();                                        // slot 9, 0x80151DF8
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float speed, float damage); // slot 11, 0x80152C38
    virtual int GetSaveSize();                                              // slot 12, 0x80152A80
    virtual int Save(void* data, int save);                                 // slot 13, 0x80152AD0
    virtual void Touch(void* other);                        // slot 14, 0x80152CD8

    void ComputeUpdraft() asm("AvatarModeUpdraft__ComputeUpdraft");
};
SIZE_CHECK(AvatarModeUpdraft, 0x71C);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeUpdraft::Appear() {}
#endif

// Water depths and constants of the swimming body, one set per form. The names are those of the settings without the
// prefix (Swim, JujuSwim, FrogSwim).
struct AvatarSwimDepths {
    F32 WadeEnterDepth;
    F32 WadeExitDepth;
    F32 NeutralSurfaceDepth;
    F32 BobThreshold;
    F32 SurfaceThreshold;
    F32 NaturalFrequency;
    F32 DampingFactor;
    F32 TimeConstant;
    F32 SubmergedLateralDrag;
    F32 CurrentViscosity;
};
SIZE_CHECK(AvatarSwimDepths, 0x28);

struct AvatarSwimLimits {
    F32 MaxTurnRate;
    F32 MaxPitchRate;
    F32 MaxPitch;
    F32 MinDragVelocity;
};
SIZE_CHECK(AvatarSwimLimits, 0x10);

// Settings of the swim mode (descriptive name).
struct AvatarSwimTuning {
    GP(AvatarSwimDepths) depths;            // the set in use
    GP(AvatarSwimLimits) limits;            // 0x04
    AvatarSwimDepths swim;                  // 0x08
    AvatarSwimDepths juju;                  // 0x30
    AvatarSwimDepths frog;                  // 0x58
    AvatarSwimLimits swimLimits;            // 0x80
    AvatarSwimLimits fishLimits;            // 0x90
    F32 SwimSubmergeThresholdVelociy;       // 0xA0, spelled like this
};
SIZE_CHECK(AvatarSwimTuning, 0xA4);
OFFSET_CHECK(AvatarSwimTuning, frog, 0x58);

// Settings for swimming at the surface, one set per form.
struct AvatarSurfaceSwimTuning {
    F32 NoThrustThreshold;
    F32 StrokeSpeed;
    F32 KickSpeed;
    F32 JumpDeltaSpeed;
    F32 JumpAngle;
    F32 MinPropulsionTime;
    F32 MaxPropulsionTime;
    F32 PropulsionThresholdBuffer;
    F32 StillSpriteEmitFrequency;
    F32 StillSpriteEmitFreqRandomness;
    F32 MoveSpriteEmitFrequency;
    F32 MoveSpriteEmitFreqRandomness;
    F32 SpriteEmitSpeedThreshold;
};
SIZE_CHECK(AvatarSurfaceSwimTuning, 0x34);

// Base of the swimming states.
class AvatarSwimState : public AvatarState {
public:
    AvatarInputMap inputs;              // 0x8
    GP(AvatarModeSwim) mode;            // 0xF0

    AvatarSwimState(CAvatar* avatar, AvatarModeSwim* mode); // 0x80150AD4
    virtual void Begin();                                                   // slot 5, 0x80150B20
    virtual void Think();                                                   // slot 7, 0x80150B4C
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80150B70
    virtual void Step(F32 dt);                                              // slot 9, 0x80150B94
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80150BB8
    virtual void AfterSteps();                                              // slot 11, 0x80150BDC
};
SIZE_CHECK(AvatarSwimState, 0xF4);

// Swimming at the surface.
class AvatarSwimSurface : public AvatarSwimState {
public:
    AvatarItemUse animalForm;           // 0xF4
    S32 jumping;                        // 0x104
    F32 splashTime;                     // 0x108, until the next splash
    FunctorB<AvatarSwimSurface> on_10C; // 0x10C
    FunctorA<AvatarSwimSurface> on_11C; // 0x11C
    FunctorA<AvatarSwimSurface> on_12C; // 0x12C
    FunctorA<AvatarSwimSurface> on_13C; // 0x13C
    FunctorA<AvatarSwimSurface> on_14C; // 0x14C
    FunctorA<AvatarSwimSurface> on_15C; // 0x15C
    EventFunctor<AvatarSwimSurface> onCompleteSurfaceStroke; // 0x16C
    EventFunctor<AvatarSwimSurface> onCompleteJump; // 0x17C
    GP(AvatarSurfaceSwimTuning) tuning; // 0x18C, the set in use
    AvatarSurfaceSwimTuning swim;       // 0x190
    AvatarSurfaceSwimTuning juju;       // 0x1C4
    AvatarSurfaceSwimTuning frog;       // 0x1F8
    F32 strokeAcceleration;             // 0x22C, holds the stroke speed against the drag
    Vec3f jumpVelocity;                 // 0x230
    S32 propulsion;                     // 0x23C, 0 glide, 1 stroke, 2 kick
    F32 wantedSpeed;                    // 0x240
    F32 speed;                          // 0x244, estimated
    F32 propulsionTime;                 // 0x248, left for this kick or glide
    F32 minWantedSpeed;                 // 0x24C, the propulsion is chosen again outside of these two
    F32 maxWantedSpeed;                 // 0x250
    F32 strokeTime;                     // 0x254, seconds
    F32 strokeDecay;                    // 0x258, share of a speed difference that is left after a stroke

    AvatarSwimSurface(CAvatar* avatar, AvatarModeSwim* mode); // 0x8014A984
    virtual void Init();                                                    // slot 0, 0x8014AB68
    virtual void TuningChanged();                                           // slot 1, 0x8014B248
    virtual void Begin();                                                   // slot 5, 0x8014B4A4
    virtual void Think();                                                   // slot 7, 0x8014B2EC
    virtual void Step(F32 dt);                                              // slot 9, 0x8014B5E4
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8014B608
    virtual void AfterSteps();                                              // slot 11, 0x8014BF64

    void On_8014B714(F32 x, F32 y) asm("AvatarSwimSurface__OnStick");
    void On_8014BB00() asm("AvatarSwimSurface__StartJump");
    void On_8014BC38() asm("AvatarSwimSurface__StartDive");
    void On_8014BC48() asm("AvatarSwimSurface__TryPickUp");
    void On_8014BCE8() asm("fn_8014BCE8");
    void On_8014BCEC() asm("fn_8014BCEC");
    void CompleteSurfaceStroke(int thread) asm("CompleteSurfaceStroke");
    void CompleteJump(int thread) asm("CompleteJump");
};
SIZE_CHECK(AvatarSwimSurface, 0x25C);

// Swimming under water.
class AvatarSwimSubmerged : public AvatarSwimState {
public:
    FunctorB<AvatarSwimSubmerged> on_F4; // 0xF4
    FunctorA<AvatarSwimSubmerged> on_104; // 0x104
    FunctorA<AvatarSwimSubmerged> on_114; // 0x114
    FunctorA<AvatarSwimSubmerged> on_124; // 0x124
    FunctorA<AvatarSwimSubmerged> on_134; // 0x134
    FunctorA<AvatarSwimSubmerged> on_144; // 0x144
    FunctorA<AvatarSwimSubmerged> on_154; // 0x154
    FunctorA<AvatarSwimSubmerged> on_164; // 0x164
    EventFunctor<AvatarSwimSubmerged> onCompleteStroke; // 0x174
    EventFunctor<AvatarSwimSubmerged> onMidDive; // 0x184
    EventFunctor<AvatarSwimSubmerged> onCompleteDive; // 0x194
    S32 command;                        // 0x1A4, 0 glide, 1 kick, 2 stroke, 3 dive
    S32 swimHeld;                       // 0x1A8
    F32 strokeWindow;                   // 0x1AC, time in which a stroke that was asked for still counts
    F32 oldStrokeWindow;                // 0x1B0, at the start of the step
    F32 SwimSubmergedKickSpeed;         // 0x1B4
    F32 SwimSubmergedStrokeSpeed;       // 0x1B8
    F32 SwimStrokeWindow;               // 0x1BC
    F32 SwimDiveSpeed;                  // 0x1C0
    F32 SwimDivePitch;                  // 0x1C4
    F32 kickAcceleration;               // 0x1C8
    F32 strokeAcceleration;             // 0x1CC
    Vec3f diveDirection;                // 0x1D0
    F32 diveAcceleration;               // 0x1DC
    F32 divePush;                       // 0x1E0, 0 before MidDive, then 1

    AvatarSwimSubmerged(CAvatar* avatar, AvatarModeSwim* mode); // 0x801238AC
    virtual void Init();                                                    // slot 0, 0x80123B04
    virtual void TuningChanged();                                           // slot 1, 0x80123C28
    virtual void Begin();                                                   // slot 5, 0x80123CB8
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801240F8
    virtual void Step(F32 dt);                                              // slot 9, 0x8012421C
    virtual void DebugDraw();                                         // slot 27, 0x801242FC

    void On_80123E18(F32 x, F32 y) asm("AvatarSwimSubmerged__OnStick");
    void On_80182964() asm("AvatarSwimSubmerged__OnSwimPressed");
    void On_80182970() asm("AvatarSwimSubmerged__OnSwimReleased");
    void On_80123E8C() asm("AvatarSwimSubmerged__StartStroke");
    void On_80123EF0() asm("AvatarSwimSubmerged__QueueStroke");
    void On_80124038() asm("AvatarSwimSubmerged__StartKick");
    void On_80124098() asm("AvatarSwimSubmerged__StartGlide");
    void On_8012425C() asm("AvatarSwimSubmerged__TryPickUp");
    void CompleteStroke(int thread) asm("CompleteStroke");
    void MidDive(int thread) asm("MidDive");
    void CompleteDive(int thread) asm("CompleteDive");
};
SIZE_CHECK(AvatarSwimSubmerged, 0x1E4);
#ifdef UNIT_COPIES       // see game/unit.h
// Input handlers: the swim button was pressed, or released. swimHeld says that it is down, a stroke then goes on with a kick.
extern "C" inline void AvatarSwimSubmerged__OnSwimPressed(AvatarSwimSubmerged* self) { self->swimHeld = 1; }
extern "C" inline void AvatarSwimSubmerged__OnSwimReleased(AvatarSwimSubmerged* self) { self->swimHeld = 0; }
#endif

// Mode 7, in the water.
class AvatarModeSwim : public AvatarMode {
public:
    AvatarSwimTuning tuning;            // 0x8
    F32 forwardDrag;                    // 0xAC, 1 / TimeConstant
    GP(AvatarSwimState) state;          // 0xB0
    GP(AvatarSwimState) next;           // 0xB4
    AvatarSwimSurface surface;          // 0xB8
    AvatarSwimSubmerged submerged;      // 0x314
    LazyValue<AvatarModeSwim, S32> inWater; // 0x4F8, CAvatar::inWater, all four are computed by the same method
    LazyValue<AvatarModeSwim, F32> waterHeight; // 0x510, CAvatar::waterHeight
    LazyValue<AvatarModeSwim, U32> waterMaterial; // 0x528, CAvatar::waterMaterial, unsigned is a guess
    LazyValue<AvatarModeSwim, Vec3f> waterFlow; // 0x540, CAvatar::waterFlow
    S32 buoyancy;                       // 0x560, 1 dives, no lift; 2 just entered; 3 free
    F32 yawInput;                       // 0x564, the heading to reach or the turn rate
    S32 yawIsTarget;                    // 0x568, 1: yawInput is a heading
    F32 wantedPitch;                    // 0x56C
    Vec3f velocity;                     // 0x570, wanted, in body space
    S32 diving;                         // 0x57C
    Vec3f acceleration;                 // 0x580
    F32 pitch;                          // 0x58C
    F32 oldPitch;                       // 0x590
    Vec3f oldFeet;                      // 0x594
    Vec3f unk_5A0;
    F32 surfaceHeight;                  // 0x5AC
    S32 atSurface;                      // 0x5B0
    S32 dragStep;                       // 0x5B4, the step was made by AvatarModeSwim__DragStep
    S32 wasDragStep;                    // 0x5B8
    S32 diveStarted;                    // 0x5BC, until CompleteDive
    F32 levelChange;                    // 0x5C0, of the pool since the last step
    S32 pool;                           // 0x5C4, number of the pool, -1 for none
    F32 poolLevel;                      // 0x5C8
    F32 spring;                         // 0x5CC, buoyancy
    F32 rise;                           // 0x5D0
    F32 drag;                           // 0x5D4
    F32 minSpeedSq;                     // 0x5D8, below it only a forced step moves the avatar
    F32 stopSpeedSq;                    // 0x5DC, below it nothing does
    S32 unk_5E0;
    Vec3f anchor;                       // 0x5E4
    F32 depth;                          // 0x5F0
    S32 unk_5F4;
    Vec3f unk_5F8;

    AvatarModeSwim(CAvatar* avatar);                    // 0x8014C13C
    ~AvatarModeSwim();                                  // 0x8014C24C
    virtual void Init();                                                    // slot 0, 0x8014C280
    virtual void TuningChanged();                                           // slot 1, 0x8014C34C
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x8014C7B8
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x8014DCC8
    virtual void Appear();                                          // slot 4, 0x8018297C
    virtual void UpdateAppear();                                          // slot 5, 0x80182980
    virtual int WantsControl();                                             // slot 6, 0x8014DFB4
    virtual AvatarState* Begin();                                           // slot 7, 0x8014E160
    virtual void End();                                                     // slot 8, 0x8014E774
    virtual AvatarState* Continue();                                        // slot 9, 0x8014E88C
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float speed, float damage); // slot 11, 0x8014F834
    virtual int GetSaveSize();                                              // slot 12, 0x801506D8
    virtual int Save(void* data, int save);                                 // slot 13, 0x801506F8

    void ComputeWater() asm("AvatarModeSwim__ComputeWater");
};
SIZE_CHECK(AvatarModeSwim, 0x604);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeSwim::Appear() {}
inline void AvatarModeSwim::UpdateAppear() {}
#endif

// Base of the states on a mount or in a vehicle.
class AvatarMountState : public AvatarState {
public:
    AvatarInputMap inputs;              // 0x8
    GP(AvatarModeMount) mode;           // 0xF0

    AvatarMountState(CAvatar* avatar, AvatarModeMount* mode); // 0x8012A4C8
    virtual void Begin();                                                   // slot 5, 0x8012A514
    virtual void Think();                                                   // slot 7, 0x8012A540
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8012A544
    virtual void Step(F32 dt);                                              // slot 9, 0x8012A568
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8012A58C
    virtual void AfterSteps();                                              // slot 11, 0x8012A5B0
};
SIZE_CHECK(AvatarMountState, 0xF4);

// Riding on a creature or in a vehicle.
class AvatarRideState : public AvatarMountState {
public:
    FunctorA<AvatarRideState> on_F4; // 0xF4
    FunctorA<AvatarRideState> on_104; // 0x104
    FunctorA<AvatarRideState> on_114; // 0x114
    FunctorA<AvatarRideState> on_124; // 0x124
    FunctorA<AvatarRideState> on_134; // 0x134
    FunctorA<AvatarRideState> on_144; // 0x144
    FunctorA<AvatarRideState> on_154; // 0x154
    FunctorB<AvatarRideState> on_164; // 0x164
    F32 speed;                          // 0x174
    F32 turn;                           // 0x178
    F32 savedCamera[3];                 // 0x17C, camera distances from before the ride
    F32 lean;                           // 0x188, frame fraction of the leaning animation
    F32 targetLean;                     // 0x18C, lean follows it
    S32 inAction;                       // 0x190, the action animation of the creature runs, no steering
    S32 hasActionAnimation;             // 0x194, on a boar or a rhino
    S32 cameraSwinging;                 // 0x198, to the back of the boar
    S32 unk_19C;
    F32 startTime;                      // 0x1A0

    AvatarRideState(CAvatar* avatar, AvatarModeMount* mode); // 0x8011F294
    virtual void Init();                                                    // slot 0, 0x8011F434
    virtual void Begin();                                                   // slot 5, 0x8011F4D0
    virtual void End();                                                     // slot 6, 0x8011F7F0
    virtual void Think();                                                   // slot 7, 0x80120C24
    virtual void Step(F32 dt);                                              // slot 9, 0x80120D60
    virtual void AfterSteps();                                              // slot 11, 0x80120D80
    virtual void FollowSupport();                                         // slot 13, 0x80120E0C
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x8011F46C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x80121098
    virtual int AllowsCameraPitch();                                          // slot 23, 0x8011F400

    void On_801209FC() asm("AvatarRideState__SendEvent18");
    void On_8011F860() asm("AvatarRideState__JumpOff");
    void On_801209BC() asm("AvatarRideState__JumpOffCreature");
    void On_80120AA4() asm("AvatarRideState__MountAction");
    void On_80120BB4() asm("AvatarRideState__LeaveRhinoOrCatapult");
    void On_80121EB4() asm("AvatarRideState__UnusedHandlerA");
    void On_80121EB8() asm("AvatarRideState__UnusedHandlerB");
    void On_80121818(F32 x, F32 y) asm("AvatarRideState__OnStick");
};
SIZE_CHECK(AvatarRideState, 0x1A4);

// Attached to a moving object.
class AvatarAttachedState : public AvatarMountState {
public:
    GP(AvatarModeMount) unk_F4;         // 0xF4, the same as mode
    Vec3f localPos;                     // 0xF8, position of the avatar in the space of the object

    AvatarAttachedState(CAvatar* avatar, AvatarModeMount* mode); // 0x80128FB0
    virtual void Begin();                                                   // slot 5, 0x80128FF4
    virtual void FollowSupport();                                         // slot 13, 0x8012920C
};
SIZE_CHECK(AvatarAttachedState, 0x104);

// Riding, the avatar takes its seat and orientation from the mount.
class AvatarCannonState : public AvatarMountState {
public:
    char unk_F4[0x4];
    LazyValue<AvatarCannonState, S32> unk_F8;
    F32 savedCameraDistance;            // 0x110
    FunctorA<AvatarCannonState> on_114; // 0x114
    char unk_124[0x4];

    AvatarCannonState(CAvatar* avatar, AvatarModeMount* mode); // 0x80155534
    virtual void Init();                                                    // slot 0, 0x801555D4
    virtual void Begin();                                                   // slot 5, 0x8015585C
    virtual void End();                                                     // slot 6, 0x80155A4C
    virtual void Step(F32 dt);                                              // slot 9, 0x80155AFC
    virtual void FollowSupport();                                         // slot 13, 0x801555D8
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x801561C0
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x801561F8

    void On_80155DCC() asm("AvatarCannonState__GetOut");
};
SIZE_CHECK(AvatarCannonState, 0x128);

#include "game/nutcracker.h"

// Riding on a throne, which takes the velocity and heading from the creature.
class AvatarThroneState : public AvatarMountState {
public:
    S32 unk_F4;                         // 0xF4, 1, the value of unk_F8
    LazyValue<AvatarThroneState, S32> unk_F8;
    F32 savedCameraDistance;            // 0x110
    FunctorA<AvatarThroneState> on_114; // 0x114
    char unk_124[0x4];

    AvatarThroneState(CAvatar* avatar, AvatarModeMount* mode); // 0x8017A808
    virtual void Init();                                                    // slot 0, 0x8017A8A8
    virtual void Begin();                                                   // slot 5, 0x8017ABD0
    virtual void End();                                                     // slot 6, 0x8017ACA4
    virtual void Step(F32 dt);                                              // slot 9, 0x8017AD04
    virtual void FollowSupport();                                         // slot 13, 0x8017A92C
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x8017B34C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8017B390

    void On_8017AFB4() asm("AvatarThroneState__GetOff");
    void ComputeUnkF8() asm("AvatarThroneState__ComputeUnkF8");
};
SIZE_CHECK(AvatarThroneState, 0x128);

// Mode 4, on a mount.
class AvatarModeMount : public AvatarMode {
public:
    GP(AvatarMountState) state;         // 0x8
    GP(AvatarMountState) next;          // 0xC
    AvatarRideState ride;       // 0x10
    AvatarAttachedState attached;   // 0x1B4
    AvatarCannonState seat;       // 0x2B8
    AvatarThroneState throne;     // 0x3E0
    LazyValue<AvatarModeMount, CActor*> onMount; // 0x508, CAvatar::mount
    LazyValue<AvatarModeMount, void*> onShape; // 0x520, CAvatar::mountShape
    GP(CActor) mount;                   // 0x538
    S32 mountIsMover;                   // 0x53C
    S32 mountIsCatapult;                // 0x540

    AvatarModeMount(CAvatar* avatar);                   // 0x80129B68
    virtual void Init();                                                    // slot 0, 0x80129C4C
    virtual void TuningChanged();                                           // slot 1, 0x80129D04
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80129D08
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80129D10
    virtual void Appear();                                          // slot 4, 0x801829E0
    virtual void UpdateAppear();                                          // slot 5, 0x801829E4
    virtual int WantsControl();                                             // slot 6, 0x80129D14
    virtual AvatarState* Begin();                                           // slot 7, 0x80129FD4
    virtual void End();                                                     // slot 8, 0x8012A03C
    virtual AvatarState* Continue();                                        // slot 9, 0x8012A0B8
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float speed, float damage); // slot 11, 0x8012A468
    virtual int GetSaveSize();                                              // slot 12, 0x8012A340
    virtual int Save(void* data, int save);                                 // slot 13, 0x8012A360

    void ComputeMount() asm("AvatarModeMount__ComputeMount");
    void ComputeMountShape() asm("AvatarModeMount__ComputeMountShape");
};
SIZE_CHECK(AvatarModeMount, 0x544);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeMount::Appear() {}
inline void AvatarModeMount::UpdateAppear() {}
#endif

// Mode 2, scripted interactions.
class AvatarModeInteract : public AvatarMode {
public:
    AvatarInteractState state;          // 0x8
    Vec3f goal;                         // 0x24C
    F32 goalSpeed;                      // 0x258, with which the avatar stumbles to the goal
    Vec3f goalVelocity;                 // 0x25C, into a rift
    Vec3f grabPos;                      // 0x268, where a gremlin takes hold of the avatar
    F32 grabHeading;                    // 0x274
    F32 grabTime;                       // 0x278, seconds left
    GP(CActor) partner;                 // 0x27C, the actor that the avatar follows, stands at or hangs on
    S32 kind;                           // 0x280, PickupKind of a pickup, 0 to 2 for a rift, -1 for none

    AvatarModeInteract(CAvatar* avatar);                // 0x80146688
    virtual void Init();                                                    // slot 0, 0x801466D4
    virtual void TuningChanged();                                           // slot 1, 0x80146714
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80146718
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80146720
    virtual void Appear();                                          // slot 4, 0x801829E8
    virtual void UpdateAppear();                                          // slot 5, 0x801829EC
    virtual int WantsControl();                                             // slot 6, 0x80146724
    virtual AvatarState* Begin();                                           // slot 7, 0x80146750
    virtual void End();                                                     // slot 8, 0x801467B8
    virtual AvatarState* Continue();                                        // slot 9, 0x8014687C
    virtual void Update(F32 dt);                                            // slot 10, 0x801468B8
    virtual int GetSaveSize();                                              // slot 12, 0x801468C4
    virtual int Save(void* data, int save);                                 // slot 13, 0x801468E4
};
SIZE_CHECK(AvatarModeInteract, 0x284);
OFFSET_CHECK(AvatarModeInteract, goal, 0x24C);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeInteract::Appear() {}
inline void AvatarModeInteract::UpdateAppear() {}
#endif

// Mode 1. Its state does nothing.
class AvatarIdleMode : public AvatarMode {
public:
    S32 active;                         // 0x8
    AvatarState state;                  // 0xC

    AvatarIdleMode(CAvatar* avatar);                 // 0x8011E73C
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x801829F0
    virtual void Appear();                                          // slot 4, 0x801829F4
    virtual void UpdateAppear();                                          // slot 5, 0x801829F8
    virtual int WantsControl();                                             // slot 6, 0x801829FC
    virtual AvatarState* Begin();                                           // slot 7, 0x8011E76C
    virtual AvatarState* Continue();                                        // slot 9, 0x80182A04
};
SIZE_CHECK(AvatarIdleMode, 0x14);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarIdleMode::Place(Vec3f* pos, float heading) {}
inline void AvatarIdleMode::Appear() {}
inline void AvatarIdleMode::UpdateAppear() {}
inline int AvatarIdleMode::WantsControl() { return active; }
inline AvatarState* AvatarIdleMode::Continue() { return &state; }
#endif

// Settings of one floating ride (descriptive name). The settings are called Kayak*, Float* and RR3*.
struct AvatarFloatTuning {
    F32 GravityStrength;
    S32 HardSurface;                    // 0x4
    S32 CollisionLayer;                 // 0x8
    F32 InverseAvatarMass;              // 0xC
    F32 FlowForceScale;                 // 0x10
    F32 AvatarHeight;                   // 0x14
    F32 AvatarWaterLineHeight;          // 0x18
    F32 WaterDepth;                     // 0x1C
    F32 AngularInertia;                 // 0x20
    F32 AngularDampening;               // 0x24
    F32 ForwardTorqueScale;             // 0x28
    F32 UpTorqueScale;                  // 0x2C
    F32 MaxJumpPressTime;               // 0x30
    F32 MaxDuckPressTime;               // 0x34
    F32 MinTimeBetweenJumps;            // 0x38
    F32 MinTimeBetweenDucks;            // 0x3C
    F32 JumpHoldForceScale;             // 0x40
    F32 DuckForceScale;                 // 0x44
    F32 MaxCrashDamageSpeed;            // 0x48
    F32 MinCrashForEffect;              // 0x4C
    F32 Min2CrashForEffect;             // 0x50
    F32 CrashDamage;                    // 0x54
    F32 JumpReleaseForceScale;          // 0x58
    F32 ControlForceOutOfWater;         // 0x5C
    F32 ControlForceInWater;            // 0x60
    F32 TurningTorqueScale;             // 0x64
    F32 LandHardLimit;                  // 0x68
    F32 AccelForceInWater;              // 0x6C
    F32 AccelForceOutOfWater;           // 0x70
    F32 BrakeForceInWater;              // 0x74
    F32 BrakeForceOutOfWater;           // 0x78
    F32 WoodCrashDamage;                // 0x7C
    F32 StoneCrashDamage;               // 0x80
    F32 SandCrashDamage;                // 0x84
    F32 DirtCrashDamage;                // 0x88
    F32 WetBeachCrashDamage;            // 0x8C
    F32 SlowCrashDamage;                // 0x90
    F32 MomentumMaintainWeight;         // 0x94
    F32 ManaBurnRate;                   // 0x98
    F32 JujuAccelStrength;              // 0x9C
    F32 TurnLeanScale;                  // 0xA0
    F32 MinTimeBetweenAttacks;          // 0xA4
    F32 RRWoodySpearDamage;             // 0xA8
};
SIZE_CHECK(AvatarFloatTuning, 0xAC);

// An effect that follows the avatar and is switched on and off.
struct FloatEmitter {
    S32 active;
    S32 emitter;                        // id of an Emitter
};
SIZE_CHECK(FloatEmitter, 0x8);

// Base of the floating states.
class AvatarFloatState : public AvatarState {
public:
    AvatarInputMap inputs;              // 0x8
    GP(AvatarModeFloat) mode;           // 0xF0

    AvatarFloatState(CAvatar* avatar, AvatarModeFloat* mode); // 0x801680C8
    virtual void Begin();                                                   // slot 5, 0x80168114
    virtual void Think();                                                   // slot 7, 0x80168140
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80168178
    virtual void Step(F32 dt);                                              // slot 9, 0x801681B0
    virtual void EndStep(F32 dt);                                           // slot 10, 0x801681E8
    virtual void AfterSteps();                                              // slot 11, 0x80168220
};
SIZE_CHECK(AvatarFloatState, 0xF4);

// Riding a kayak, a barrel or another float.
class AvatarFloatKayakState : public AvatarFloatState {
public:
    FloatEmitter emitters[3];           // 0xF4
    FunctorB<AvatarFloatKayakState> on_10C; // 0x10C
    FunctorA<AvatarFloatKayakState> on_11C; // 0x11C
    FunctorA<AvatarFloatKayakState> on_12C; // 0x12C
    FunctorA<AvatarFloatKayakState> on_13C; // 0x13C
    FunctorA<AvatarFloatKayakState> on_14C; // 0x14C
    FunctorA<AvatarFloatKayakState> on_15C; // 0x15C
    FunctorA<AvatarFloatKayakState> on_16C; // 0x16C
    S32 jumping;                        // 0x17C
    F32 jumpTime;                       // 0x180
    S32 ducking;                        // 0x184
    F32 duckTime;                       // 0x188
    F32 attackTime;                     // 0x18C
    S32 unk_190;
    Vec3f push;                         // 0x194
    S32 savedCameraMode;                // 0x1A0
    S32 unk_1A4;

    AvatarFloatKayakState(CAvatar* avatar, AvatarModeFloat* mode); // 0x801691C0
    virtual void Init();                                                    // slot 0, 0x8016934C
    virtual void Appear();                                         // slot 3, 0x80169678
    virtual void UpdateAppear();                                         // slot 4, 0x80169580
    virtual void Begin();                                                   // slot 5, 0x8016939C
    virtual void End();                                                     // slot 6, 0x8016957C
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8016A1B0
    virtual void Step(F32 dt);                                              // slot 9, 0x8016A59C
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8016A290
    virtual CollisionInterface* GetCollision(CStageEntity* other);       // slot 14, 0x8016A880
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 16, 0x8016A7B4
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x8016A8A4
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8016A964

    void On_80169D38(F32 x, F32 y) asm("AvatarFloatKayakState__Steer");
    void On_801696F8() asm("AvatarFloatKayakState__JumpPressed");
    void On_80169998() asm("AvatarFloatKayakState__JumpReleased");
    void On_80169B04() asm("AvatarFloatKayakState__DuckPressed");
    void On_80169BB0() asm("AvatarFloatKayakState__DuckReleased");
    void On_80169CA0() asm("AvatarFloatKayakState__AttackA");
    void On_80169C08() asm("AvatarFloatKayakState__AttackB");
};
SIZE_CHECK(AvatarFloatKayakState, 0x1A8);

#include "game/floating_body.h"

// Up vector: normal of the ground below an avatar.
class FCB_GroundNormal : public FCB_Behavior {
public:
    GP(CAvatar) avatar;                   // 0x8

    FCB_GroundNormal(CAvatar* a) { avatar = a; }
    virtual Vec3f Evaluate(FlexibleCamera* camera, float dt);  // 0x80168024
};
SIZE_CHECK(FCB_GroundNormal, 0xC);

// Mode 9, floating on a river.
class AvatarModeFloat : public AvatarMode {
public:
    FloatingBody body;                  // 0x8
    GP(AvatarState) current;            // 0x12C
    GP(AvatarState) next;               // 0x130
    AvatarFloatKayakState state;        // 0x134
    LazyValue<AvatarModeFloat, RayHit> hit; // 0x2DC, CAvatar::floatHit
    LazyValue<AvatarModeFloat, F32> riverDistance; // 0x334, CAvatar::riverDistance
    GP(AvatarFloatTuning) tuning;       // 0x34C, the set in use, null outside the river levels
    AvatarFloatTuning Kayak;            // 0x350
    AvatarFloatTuning Float;            // 0x3FC
    AvatarFloatTuning RR3;              // 0x4A8
    S32 available;                      // 0x554, the level has a tuning set

    AvatarModeFloat(CAvatar* avatar);                   // 0x80165AF4
    virtual void Init();                                                    // slot 0, 0x80165BC0
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80165DD8
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x8016670C
    virtual void Appear();                                          // slot 4, 0x80166BC4
    virtual void UpdateAppear();                                          // slot 5, 0x80166BFC
    virtual int WantsControl();                                             // slot 6, 0x80165D50
    virtual AvatarState* Begin();                                           // slot 7, 0x80166C34
    virtual void End();                                                     // slot 8, 0x80166C84
    virtual AvatarState* Continue();                                        // slot 9, 0x80166CBC
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float speed, float damage); // slot 11, 0x80166E84
    virtual int GetSaveSize();                                              // slot 12, 0x80166D38
    virtual int Save(void* data, int save);                                 // slot 13, 0x80166D40
    virtual void ThinkStep();                                     // slot 14, 0x80182A0C
    virtual void BeginStep();                                     // slot 15, 0x80182A10
    virtual void Step(float dt);                             // slot 16, 0x80182A44
    virtual void EndStep();                                     // slot 17, 0x80182A7C
    virtual void AfterSteps();                                     // slot 18, 0x80182A80

    void ComputeHit() asm("AvatarModeFloat__ComputeHit");
    void ComputeRiverDistance() asm("AvatarModeFloat__ComputeRiverDistance");

    // Force for one frame that changes the speed like v would in a thirtieth of a second.
    void Push(const Vec3f& v) { body.force += v * 0.03333f * (1.0f / gTime.dt); }
    void Push(const Vec3f& v, float dt) { body.force += v * 0.03333f * (1.0f / dt); }
#ifdef UNIT_COPIES       // see game/unit.h
    // Retail has the constants of these members; its linker dropped the code, which is a guess here.
    void Dropped1(const Vec3f& v) { body.velocity += v * 0.03333f * (1.0f / gTime.dt); }
    void Dropped2(const Vec3f& v, float dt) { body.velocity += v * 0.03333f * (1.0f / dt); }
#endif
};
SIZE_CHECK(AvatarModeFloat, 0x558);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeFloat::ThinkStep() {}
// Start of a step: the body takes over the place, rotation and velocity of the avatar. AvatarModeFloat__BeforeBodyStart does nothing.
inline void AvatarModeFloat::BeginStep()
{
    AvatarModeFloat__BeforeBodyStart(this);
    body.Start();
}
// Moves the body. AvatarModeFloat__AfterBodyStep does nothing.
inline void AvatarModeFloat::Step(float dt)
{
    body.Step(dt);
    AvatarModeFloat__AfterBodyStep(this);
}
inline void AvatarModeFloat::EndStep() {}
inline void AvatarModeFloat::AfterSteps() {}
#endif

// Hanging on a ledge.
class AvatarLedgeState : public AvatarState {
public:
    S32 justGrabbed;                    // 0x8
    S32 hanging;                        // 0xC
    U32 flags;                          // 0x10
    S32 noLedgeHangSurface;             // 0x14, number of the surface type NoLedgeHang
    S32 ledgeHangSurface;               // 0x18, number of the surface type LedgeHang
    GP(CActor) base;                    // 0x1C, the ledge belongs to this actor
    char unk_20[0x34];
    AvatarInputMap inputs;              // 0x54
    FunctorB<AvatarLedgeState> on_13C;  // 0x13C
    FunctorA<AvatarLedgeState> on_14C;  // 0x14C
    FunctorA<AvatarLedgeState> on_15C;  // 0x15C
    FunctorA<AvatarLedgeState> on_16C;  // 0x16C
    GP(AvatarModeLedge) mode;           // 0x17C

    AvatarLedgeState(CAvatar* avatar, AvatarModeLedge* mode); // 0x8012447C
    virtual void Init();                                                    // slot 0, 0x801245AC
    virtual void TuningChanged();                                           // slot 1, 0x80124648
    virtual void Begin();                                                   // slot 5, 0x801257EC
    virtual void Think();                                                   // slot 7, 0x8012464C
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80124658
    virtual void Step(F32 dt);                                              // slot 9, 0x8012465C
    virtual void EndStep(F32 dt);                                           // slot 10, 0x801257A4
    virtual void AfterSteps();                                              // slot 11, 0x801257A8
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 16, 0x801257AC
    virtual ActorInterface* GetIgnoredInterface();                              // slot 19, 0x801257B4
    virtual int AvatarLedgeState_v28();                                     // slot 28, 0x801245A8
    virtual void AvatarLedgeState_v29();                                    // slot 29, 0x80124640
    virtual void AvatarLedgeState_v30();                                    // slot 30, 0x80124644
    virtual int Attach();                                     // slot 31, 0x80125838

    void On_8012590C(F32 x, F32 y) asm("AvatarLedgeState__HandleStick");
    void On_80125B1C() asm("AvatarLedgeState__ClimbUp");
    void On_80125BB4() asm("AvatarLedgeState__UnusedHandlerA");
    void On_80125BB8() asm("AvatarLedgeState__UnusedHandlerB");
};
SIZE_CHECK(AvatarLedgeState, 0x180);
OFFSET_CHECK(AvatarLedgeState, inputs, 0x54);
#ifdef UNIT_COPIES       // see game/unit.h
extern "C" inline void ScriptThunk_LedgeGravity(ts_Actor* ts, int thread, AvatarLedgeState* state) { LedgeGravity(state); }
extern "C" inline void ScriptThunk_SetLedgeCriteriaGround(ts_Actor* ts, int thread, AvatarLedgeState* state) { SetLedgeCriteriaGround(state); }
#endif

// Mode 10, on a ledge.
class AvatarModeLedge : public AvatarMode {
public:
    AvatarLedgeState hang;              // 0x8
    S32 unk_188;
    GP(AvatarState) state;              // 0x18C
    GP(AvatarState) next;               // 0x190

    AvatarModeLedge(CAvatar* avatar);                   // 0x80124430
    virtual void Init();                                                    // slot 0, 0x80125E2C
    virtual void TuningChanged();                                           // slot 1, 0x80182ACC
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80125E24
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80125DE8
    virtual void Appear();                                          // slot 4, 0x80182AD0
    virtual void UpdateAppear();                                          // slot 5, 0x80182AD4
    virtual int WantsControl();                                             // slot 6, 0x80125BBC
    virtual AvatarState* Begin();                                           // slot 7, 0x80125CA4
    virtual void End();                                                     // slot 8, 0x80125D20
    virtual AvatarState* Continue();                                        // slot 9, 0x80125D98
    virtual int GetSaveSize();                                              // slot 12, 0x80128E78
    virtual int Save(void* data, int save);                                 // slot 13, 0x80128E98
#ifdef UNIT_COPIES       // see game/unit.h
    // Retail has the constants of these members; its linker dropped the code, which is a guess here.
    int Dropped(float x) { return x > 0.0f; }
#endif
};
SIZE_CHECK(AvatarModeLedge, 0x194);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeLedge::TuningChanged() {}
inline void AvatarModeLedge::Appear() {}
inline void AvatarModeLedge::UpdateAppear() {}
#endif

#include "game/avatar_weapons.h"

// How the avatar moves on each pair of avatar and level surface, a record of AvatarSurfaceTable. Vtables 0x8036ADD0 and, for the table side, 0x8036AD50.
class AvatarSurfaceRecord : public SurfaceRecord, public RecordTable<AvatarSurface> {
public:
    GP(AvatarSurface) properties;                               // 0x2C: one for every pair

    AvatarSurfaceRecord();                                      // 0x80149CE4
    virtual ~AvatarSurfaceRecord();                             // AvatarSurfaceRecord__dtor
    virtual void AllocateCells(int count);                      // 0x80149E30
    virtual int ReadProperty(const char* name, int pair);       // 0x80149F3C
    virtual void WriteProperties(int pair);                     // 0x8014A410
    virtual void FreeCells();                                   // 0x8014A6CC
    virtual void GetCellOf(int row, int column, AvatarSurface* out);        // 0x8014A714
    virtual void SetCellOf(int row, int column, const AvatarSurface* v);    // AvaSurf__SetPairProperties
    virtual int Save(const char* name);                         // AvaSurf__Save
    virtual int AddName(const char* name, int isRow);           // AvaSurf__AddName
    virtual const char* GetTypeName();                          // AvaSurf__GetTypeName, "AvaSurf"
    virtual int GetVersion();                                   // AvaSurf__GetVersion
    virtual void OnFirstChange();                             // 0x8014A710
};
SIZE_CHECK(AvatarSurfaceRecord, 0x30);
#ifdef UNIT_COPIES       // see game/unit.h
// Type name and version of the records in tables\AvaSurf.tbd.
inline const char* AvatarSurfaceRecord::GetTypeName() { return AvatarSurfaceTypeName(); }
inline int AvatarSurfaceRecord::GetVersion() { return 1; }
#endif

// Counts the tricks of the snowboard rider and shows them (descriptive name).
struct AvatarTrickTracker {
    S32 state;
    GP(void) rail;                      // 0x4, the rail that is ridden, or the animation of the trick
    Vec3f angles;                       // 0x8, roll, spin and flip, degrees
    Vec3f goalAngles;                   // 0x14, angles follows it
    GP(AvatarBoardState) owner;         // 0x20
    GP(BoardTrick) tricks;              // 0x24, list of those that can be done, newest first
    F32 speed;                          // 0x28
    GP(TextItem) text;                  // 0x2C
    GP(TextItem) label;                 // 0x30
    F32 labelTime;                      // 0x34
    Quat rotation;                      // 0x38
    S32 enabled;                        // 0x48
    S32 feathersCollected;              // 0x4C
    S32 multiplier2Score;               // 0x50
    S32 multiplier3Score;               // 0x54
    S32 multiplier4Score;               // 0x58
    GP(BoardTrick) current;             // 0x5C
    S32 nextKey;                        // 0x60
    S32 keys[32][2];                    // 0x64, ring of the last keys: id and state
    GP(TrickHold) holds;                // 0x164, list, the parts of the running combo
    Vec3f lastTurn;                     // 0x168, angles at which the last half turn was reported
    S32 total;                          // 0x174
    S32 record;                         // 0x178
    S32 feathers;                       // 0x17C
    GP(void) trickSet;                  // 0x180, where tricks came from

    AvatarTrickTracker(AvatarBoardState* owner);        // 0x80177B08
};
SIZE_CHECK(AvatarTrickTracker, 0x184);
OFFSET_CHECK(AvatarTrickTracker, enabled, 0x48);

// Riding the snowboard. Per-frame forces, tricks and the race HUD.
class AvatarBoardState : public AvatarState {
public:
    AvatarInputMap inputs;              // 0x8
    FunctorB<AvatarBoardState> on_F0;   // 0xF0
    FunctorA<AvatarBoardState> on_100;  // 0x100
    FunctorA<AvatarBoardState> on_110;  // 0x110
    FunctorA<AvatarBoardState> on_120;  // 0x120
    FunctorA<AvatarBoardState> on_130;  // 0x130
    GP(AvatarModeBoard) mode;           // 0x140
    EventFunctor<AvatarBoardState> onBoardWallSplatFreeze; // 0x144
    EventFunctor<AvatarBoardState> onBoardWallSplatRepel; // 0x154
    EventFunctor<AvatarBoardState> onGetBoardProneOrientation; // 0x164
    EventFunctor<AvatarBoardState> onGetBoardWallOrientation; // 0x174
    // The race HUD.
    TextItem countdownText;             // 0x184
    TextItem warningText;               // 0x370
    TextItem timerText;                 // 0x55C
    TextItem scoreText;                 // 0x748
    F32 totalAirTime;                   // 0x934
    F32 scoreTextTime;                  // 0x938
    S32 hasBeenGrounded;                // 0x93C
    S32 pathCameraSeen;                 // 0x940
    S32 frozen;                         // 0x944, the avatar is not moved
    S32 unk_948;
    F32 unk_94C;
    F32 unk_950;
    S32 grounded;                       // 0x954
    S32 surfaceType;                    // 0x958, avatar surface type of the board
    S32 wasGrounded;                    // 0x95C
    S32 hadTrack;                       // 0x960, a track in the snow was drawn in the last step
    S32 slipping;                       // 0x964, on ground without friction, or in a crash
    S32 crash;                          // 0x968
    S32 justBegan;                      // 0x96C
    S32 isJujuJunior;                   // 0x970, the model has the board of Juju Junior
    S32 controlled;                     // 0x974, by the player
    S32 sounds[8];                      // 0x978, loops
    U32 slopeFlags;                     // 0x998, 1 slopes along the board, 2 across it
    F32 steer;                          // 0x99C
    F32 yawRate;                        // 0x9A0
    F32 unk_9A4;
    F32 airDrag;                        // 0x9A8
    F32 airGravityScale;                // 0x9AC
    F32 unk_9B0;
    F32 airTilt;                        // 0x9B4, degrees since the board left the ground
    F32 unk_9B8;
    F32 unk_9BC;
    F32 unk_9C0;
    F32 gravity;                        // 0x9C4
    F32 slope;                          // 0x9C8
    F32 baseSpeed;                      // 0x9CC
    F32 pitch;                          // 0x9D0, degrees
    F32 roll;                           // 0x9D4, degrees
    F32 stickX;                         // 0x9D8
    F32 stickY;                         // 0x9DC
    F32 driftInput;                     // 0x9E0
    F32 friction;                       // 0x9E4
    F32 maxSpeed;                       // 0x9E8
    F32 railTime;                       // 0x9EC
    F32 railPosition;                   // 0x9F0
    F32 slopePitch;                     // 0x9F4, degrees
    F32 slopeRoll;                      // 0x9F8, degrees
    F32 liftDistance;                   // 0x9FC, above it the board has left the ground
    F32 airTime;                        // 0xA00
    S32 canFlip;                        // 0xA04
    S32 flipped;                        // 0xA08
    F32 hopDelay;                       // 0xA0C
    F32 wrongWayTime;                   // 0xA10
    S32 boosting;                       // 0xA14
    F32 boostTime;                      // 0xA18, seconds left
    F32 unk_A1C;
    F32 unk_A20;
    F32 unk_A24;
    F32 adrenaline;                     // 0xA28
    F32 boostStrength;                  // 0xA2C
    S32 adrenalineMaxScore;             // 0xA30
    F32 adrenalineDrainPerSecond;       // 0xA34
    F32 driftSpeed;                     // 0xA38
    S32 jumpArmed;                      // 0xA3C, the button was pressed, the board jumps when it is let go
    S32 featherMultiplier2;             // 0xA40
    S32 featherMultiplier3;             // 0xA44
    S32 featherMultiplier4;             // 0xA48
    S32 feathers;                       // 0xA4C
    F32 turboSpeedMultiplier;           // 0xA50
    F32 maxLean;                        // 0xA54
    F32 bodyLean;                       // 0xA58
    AvatarTrickTracker tracker;         // 0xA5C
    Vec3f modelAngles;                  // 0xBE0, angles of the trick in radians
    Vec3f velocity;                     // 0xBEC, forward, up, sideways
    Vec3f groundNormals[7];             // 0xBF8
    Vec3f groundPoints[7];              // 0xC4C
    F32 groundDistances[7];             // 0xCA0
    Vec3f groundNormal;                 // 0xCBC
    Vec3f up;                           // 0xCC8
    Vec3f direction;                    // 0xCD4
    F32 soundTimer;                     // 0xCE0
    Vec3f soundPos;                     // 0xCE4
    Vec3f soundDirection;               // 0xCF0
    S32 finished;                       // 0xCFC
    S32 done;                           // 0xD00

    AvatarBoardState(CAvatar* avatar, AvatarModeBoard* mode); // 0x8016B340
    ~AvatarBoardState();                                // 0x8016B630
    virtual void Init();                                                    // slot 0, 0x8016B868
    virtual void TuningChanged();                                           // slot 1, 0x8016BF38
    virtual void Place(Vec3f* pos, float heading);                          // slot 2, 0x8016BF3C
    virtual void Appear();                                         // slot 3, 0x8016C19C
    virtual void UpdateAppear();                                         // slot 4, 0x8016C2B4
    virtual void Begin();                                                   // slot 5, 0x80176698
    virtual void End();                                                     // slot 6, 0x801768AC
    virtual void Think();                                                   // slot 7, 0x8016D3C4
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8016DD7C
    virtual void Step(F32 dt);                                              // slot 9, 0x8016DD80
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8016F6CC
    virtual void AfterSteps();                                              // slot 11, 0x8016F8F4
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x8016C574
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8016C514
    virtual int GetSaveSize();                                              // slot 25, 0x801775F8
    virtual int Save(void* data, int save);                                 // slot 26, 0x80177620
    virtual void ResetToOrigin();                                    // slot 28, 0x8016B6F4
    virtual void AvatarBoardState_v29();                                    // slot 29, 0x8016BF30
    virtual void AvatarBoardState_v30();                                    // slot 30, 0x8016BF34
    virtual void AvatarBoardState_v31();                                    // slot 31, 0x8017697C

    void On_801772D8(F32 x, F32 y) asm("AvatarBoardState__OnStick");
    void On_801774A8() asm("AvatarBoardState__OnJumpButton");
    void On_801775EC() asm("AvatarBoardState__IgnoreB");
    void On_801775F0() asm("AvatarBoardState__IgnoreInput10Pressed");
    void On_801775F4() asm("AvatarBoardState__IgnoreInput10Released");
    void BoardWallSplatFreeze(int thread) asm("BoardWallSplatFreeze");
    void BoardWallSplatRepel(int thread) asm("BoardWallSplatRepel");
    void GetBoardProneOrientation(int thread) asm("GetBoardProneOrientation");
    void GetBoardWallOrientation(int thread) asm("GetBoardWallOrientation");
};
SIZE_CHECK(AvatarBoardState, 0xD04);
OFFSET_CHECK(AvatarBoardState, groundPoints, 0xC4C);
#ifdef UNIT_COPIES       // see game/unit.h
extern "C" inline void ScriptThunk_BoardJumpLaunch(ts_Actor* ts, int thread, AvatarBoardState* state) { BoardJumpLaunch(state); }
#endif

// Mode 3, on the snowboard.
class AvatarModeBoard : public AvatarMode {
public:
    AvatarBoardState board;             // 0x8
    S32 unk_D0C;
    GP(AvatarState) state;              // 0xD10
    GP(AvatarState) next;               // 0xD14

    AvatarModeBoard(CAvatar* avatar);                   // 0x8016B2F4
    ~AvatarModeBoard() { AvatarModeBoard::End(); }
    virtual void Init();                                                    // slot 0, 0x80177A78
    virtual void TuningChanged();                                           // slot 1, 0x80182C44
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80177A38
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x8017798C
    virtual void Appear();                                          // slot 4, 0x801779C8
    virtual void UpdateAppear();                                          // slot 5, 0x80177A00
    virtual int WantsControl();                                             // slot 6, 0x8017789C
    virtual AvatarState* Begin();                                           // slot 7, 0x801778DC
    virtual void End();                                                     // slot 8, 0x80177934
    virtual AvatarState* Continue();                                        // slot 9, 0x80182C48
    virtual int GetSaveSize();                                              // slot 12, 0x80177A9C
    virtual int Save(void* data, int save);                                 // slot 13, 0x80177AD0
#ifdef UNIT_COPIES       // see game/unit.h
    // Retail has the constants of these members; its linker dropped the code, which is a guess here.
    int Dropped1(float x) { return x > 0.0f; }
    int Dropped2(float x) { return x < 0.0f; }
#endif
};
SIZE_CHECK(AvatarModeBoard, 0xD18);
#ifdef UNIT_COPIES       // see game/unit.h
inline void AvatarModeBoard::TuningChanged() {}
inline AvatarState* AvatarModeBoard::Continue() { return state; }
#endif

// CAvatar::tripFlags (descriptive names).
enum AvatarTripFlags {
    AVATAR_TRIP_WIRE = 0x1,                 // in a trip wire, the avatar stumbles
    AVATAR_TRIP_TRAMPOLINE = 0x2,           // the last landing was on a trampoline
    AVATAR_TRIP_ROPE = 0x4                  // jumped off a rope, may jump once more in the air
};

// CAvatar::mode, also the index in CAvatar::modes (descriptive names).
enum AvatarModeId {
    AVATAR_MODE_DEAD = 0,
    AVATAR_MODE_1 = 1,
    AVATAR_MODE_INTERACT = 2,
    AVATAR_MODE_BOARD = 3,
    AVATAR_MODE_MOUNT = 4,
    AVATAR_MODE_ZIPLINE = 5,
    AVATAR_MODE_ROPE = 6,
    AVATAR_MODE_SWIM = 7,
    AVATAR_MODE_UPDRAFT = 8,
    AVATAR_MODE_FLOAT = 9,
    AVATAR_MODE_LEDGE = 10,
    AVATAR_MODE_ROAM = 11,
    AVATAR_MODE_NONE = 12
};

#endif
