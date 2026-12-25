#ifndef GAME_AVATAR_MODES_H
#define GAME_AVATAR_MODES_H
// The modes of the avatar (on foot, swimming, on a rope, ...) and the states inside them. CAvatar holds one object of every
// mode; each frame the first mode that wants control gets it and picks one of its states.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/actor.h"
#include "game/array.h"
#include "game/floating_body.h"
#include "game/functor.h"
#include "game/query.h"
#include "game/text.h"

class CActor;
class CAvatar;
class CRope;
class CZipline;
class Path;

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
    GP(Functor) stick;                  // 0xE4, called with the stick position (x, y)

    AvatarInputMap();                                   // 0x80119EA8, all null
};
SIZE_CHECK(AvatarInputMap, 0xE8);

// Base of the avatar modes (descriptive name). A mode holds its states and tells the avatar which one runs.
class AvatarMode {
public:
    GP(CAvatar) avatar;
    // vtable pointer at 0x04

    AvatarMode(CAvatar* a) { avatar = a; }
    virtual void Init();                                                    // slot 0
    virtual void TuningChanged();                                           // slot 1, after the tunables were read again
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, may it start here in this mode
    virtual void Place(Vec3f* pos, float heading);                          // slot 3
    virtual void AvatarMode_v04();                                          // slot 4, to slot 3 of the state
    virtual void AvatarMode_v05();                                          // slot 5, every frame, to slot 4 of the state
    virtual int WantsControl();                                             // slot 6, the first mode that says 1 becomes current
    virtual AvatarState* Begin();                                           // slot 7, returns the state that runs
    virtual void End();                                                     // slot 8
    virtual AvatarState* Continue();                                        // slot 9, Begin when the mode does not change
    virtual void Update(F32 dt);                                            // slot 10, every frame, for all modes
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power);// slot 11
    virtual int GetSaveSize();                                              // slot 12
    virtual int Save(void* data, int save);                                 // slot 13, save 0: reads data
};
SIZE_CHECK(AvatarMode, 0x8);

// Base of the avatar states (descriptive name): one way to move, for example standing on a rope.
class AvatarState {
public:
    GP(CAvatar) avatar;
    // vtable pointer at 0x04

    AvatarState(CAvatar* a) { avatar = a; }
    virtual void Init();                                                    // slot 0
    virtual void TuningChanged();                                           // slot 1
    virtual void Place(Vec3f* pos, float heading);                          // slot 2
    virtual void AvatarState_v03();                                         // slot 3
    virtual void AvatarState_v04();                                         // slot 4
    virtual void Begin();                                                   // slot 5, installs the input map
    virtual void End();                                                     // slot 6
    virtual void Think();                                                   // slot 7, every frame, after the mode was chosen
    virtual void BeginStep(F32 dt);                                         // slot 8, from slot 25 of the avatar
    virtual void Step(F32 dt);                                              // slot 9, from slot 26 of the avatar
    virtual void EndStep(F32 dt);                                           // slot 10, from slot 27 of the avatar
    virtual void AfterSteps();                                              // slot 11, from slot 16 of the avatar
    virtual void AvatarState_v12();                                         // slot 12, from slot 21 of the avatar
    virtual void AvatarState_v13();                                         // slot 13, every frame, from slot 12 of the avatar
    virtual CollisionInterface* AvatarState_v14(CStageEntity* other);       // slot 14, from slot 1 of the avatar
    virtual int AvatarState_v15(CActor* other, Contact* contact, U32* mine, U32* theirs);// slot 15, from slot 30 of the avatar
    virtual int AvatarState_v16(CActor* other, Contact* contact, int arg);  // slot 16, from slot 31 of the avatar
    virtual int AvatarState_v17(CActor* other, Contact* contact);           // slot 17, from slot 32 of the avatar
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, from slot 33 of the avatar
    virtual ActorInterface* AvatarState_v19();                              // slot 19, from slot 18 of the ActorInterface
    virtual void AvatarState_v20(int arg);                                  // slot 20, from slot 43 of the avatar
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21
    virtual int AvatarState_v22();                                          // slot 22
    virtual int AvatarState_v23();                                          // slot 23
    virtual int AvatarState_v24(int a, int b, int kind, int c, float d, float amount, U32* flags);// slot 24
    virtual int GetSaveSize();                                              // slot 25
    virtual int Save(void* data, int save);                                 // slot 26
    virtual void AvatarState_v27();                                         // slot 27
};
SIZE_CHECK(AvatarState, 0x8);

// Dead: falls to the ground and stays there.
class AvatarState_344D60 : public AvatarState {
public:
    S32 landed;                         // 0x8
    F32 stopTime;                       // 0xC, game time at which the animation is stopped

    AvatarState_344D60(CAvatar* avatar);                // 0x800034A0
    virtual void Begin();                                                   // slot 5, 0x800042F0
    virtual void Step(F32 dt);                                              // slot 9, 0x800034B4
};
SIZE_CHECK(AvatarState_344D60, 0x10);

// Mode 0, dead or taken out of the game.
class AvatarMode_344CE0 : public AvatarMode {
public:
    S32 previous;                       // 0x8, mode before this one, 12 for none
    AvatarState_344D60 state;           // 0xC

    AvatarMode_344CE0(CAvatar* avatar);                 // 0x80003AF4
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80004314
    virtual void AvatarMode_v04();                                          // slot 4, 0x80004318
    virtual void AvatarMode_v05();                                          // slot 5, 0x8000431C
    virtual int WantsControl();                                             // slot 6, 0x80003BAC
    virtual AvatarState* Begin();                                           // slot 7, 0x80003B44
    virtual void End();                                                     // slot 8, 0x80003BA0
    virtual AvatarState* Continue();                                        // slot 9, 0x80004320
};
SIZE_CHECK(AvatarMode_344CE0, 0x1C);

// Mode 1. Its state does nothing.
class AvatarMode_36B3A0 : public AvatarMode {
public:
    S32 active;                         // 0x8
    AvatarState state;                  // 0xC

    AvatarMode_36B3A0(CAvatar* avatar);                 // 0x8011E73C
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x801829F0
    virtual void AvatarMode_v04();                                          // slot 4, 0x801829F4
    virtual void AvatarMode_v05();                                          // slot 5, 0x801829F8
    virtual int WantsControl();                                             // slot 6, 0x801829FC
    virtual AvatarState* Begin();                                           // slot 7, 0x8011E76C
    virtual void End();                                                     // slot 8, 0x801825B0
    virtual AvatarState* Continue();                                        // slot 9, 0x80182A04
};
SIZE_CHECK(AvatarMode_36B3A0, 0x14);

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
class AvatarMountState_36BC58 : public AvatarMountState {
public:
    FunctorA<AvatarMountState_36BC58> on_F4; // 0xF4
    FunctorA<AvatarMountState_36BC58> on_104; // 0x104
    FunctorA<AvatarMountState_36BC58> on_114; // 0x114
    FunctorA<AvatarMountState_36BC58> on_124; // 0x124
    FunctorA<AvatarMountState_36BC58> on_134; // 0x134
    FunctorA<AvatarMountState_36BC58> on_144; // 0x144
    FunctorA<AvatarMountState_36BC58> on_154; // 0x154
    FunctorB<AvatarMountState_36BC58> on_164; // 0x164
    F32 speed;                          // 0x174
    F32 turn;                           // 0x178
    F32 savedCamera[3];                 // 0x17C, camera distances from before the ride
    F32 unk_188;
    F32 unk_18C;
    S32 unk_190;
    S32 unk_194;
    S32 unk_198;
    S32 unk_19C;
    F32 unk_1A0;

    AvatarMountState_36BC58(CAvatar* avatar, AvatarModeMount* mode); // 0x8011F294
    virtual void Init();                                                    // slot 0, 0x8011F434
    virtual void Begin();                                                   // slot 5, 0x8011F4D0
    virtual void End();                                                     // slot 6, 0x8011F7F0
    virtual void Think();                                                   // slot 7, 0x80120C24
    virtual void Step(F32 dt);                                              // slot 9, 0x80120D60
    virtual void AfterSteps();                                              // slot 11, 0x80120D80
    virtual void AvatarState_v13();                                         // slot 13, 0x80120E0C
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x8011F46C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x80121098
    virtual int AvatarState_v23();                                          // slot 23, 0x8011F400

    void On_801209FC() asm("AvatarRideState__SendEvent18");
    void On_8011F860() asm("AvatarRideState__JumpOff");
    void On_801209BC() asm("AvatarRideState__JumpOffCreature");
    void On_80120AA4() asm("AvatarRideState__MountAction");
    void On_80120BB4() asm("AvatarRideState__LeaveRhinoOrCatapult");
    void On_80121EB4() asm("fn_80121EB4");
    void On_80121EB8() asm("fn_80121EB8");
    void On_80121818() asm("AvatarRideState__OnStick");
};
SIZE_CHECK(AvatarMountState_36BC58, 0x1A4);

// Attached to a moving object.
class AvatarMountState_36BB68 : public AvatarMountState {
public:
    GP(AvatarModeMount) unk_F4;         // 0xF4, the same as mode
    Vec3f localPos;                     // 0xF8, position of the avatar in the space of the object

    AvatarMountState_36BB68(CAvatar* avatar, AvatarModeMount* mode); // 0x80128FB0
    virtual void Begin();                                                   // slot 5, 0x80128FF4
    virtual void AvatarState_v13();                                         // slot 13, 0x8012920C
};
SIZE_CHECK(AvatarMountState_36BB68, 0x104);

// Riding, the avatar takes its seat and orientation from the mount.
class AvatarMountState_36BA40 : public AvatarMountState {
public:
    char unk_F4[0x4];
    LazyValue<AvatarMountState_36BA40, S32> unk_F8;
    F32 unk_110;
    FunctorA<AvatarMountState_36BA40> on_114; // 0x114
    char unk_124[0x4];

    AvatarMountState_36BA40(CAvatar* avatar, AvatarModeMount* mode); // 0x80155534
    virtual void Init();                                                    // slot 0, 0x801555D4
    virtual void Begin();                                                   // slot 5, 0x8015585C
    virtual void End();                                                     // slot 6, 0x80155A4C
    virtual void Step(F32 dt);                                              // slot 9, 0x80155AFC
    virtual void AvatarState_v13();                                         // slot 13, 0x801555D8
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x801561C0
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x801561F8

    void On_80155DCC() asm("AvatarMountState_36BA40__GetOut");
};
SIZE_CHECK(AvatarMountState_36BA40, 0x128);

// Riding on a throne, which takes the velocity and heading from the creature.
class AvatarMountState_36B560 : public AvatarMountState {
public:
    char unk_F4[0x4];
    LazyValue<AvatarMountState_36B560, S32> unk_F8;
    F32 unk_110;
    FunctorA<AvatarMountState_36B560> on_114; // 0x114
    char unk_124[0x4];

    AvatarMountState_36B560(CAvatar* avatar, AvatarModeMount* mode); // 0x8017A808
    virtual void Init();                                                    // slot 0, 0x8017A8A8
    virtual void Begin();                                                   // slot 5, 0x8017ABD0
    virtual void End();                                                     // slot 6, 0x8017ACA4
    virtual void Step(F32 dt);                                              // slot 9, 0x8017AD04
    virtual void AvatarState_v13();                                         // slot 13, 0x8017A92C
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x8017B34C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8017B390

    void On_8017AFB4() asm("AvatarThroneState__GetOff");
};
SIZE_CHECK(AvatarMountState_36B560, 0x128);

// Mode 4, on a mount.
class AvatarModeMount : public AvatarMode {
public:
    GP(AvatarMountState) state;         // 0x8
    GP(AvatarMountState) next;          // 0xC
    AvatarMountState_36BC58 ride;       // 0x10
    AvatarMountState_36BB68 attached;   // 0x1B4
    AvatarMountState_36BA40 seat;       // 0x2B8
    AvatarMountState_36B560 throne;     // 0x3E0
    LazyValue<AvatarModeMount, CActor*> onMount; // 0x508, CAvatar::mount
    LazyValue<AvatarModeMount, void*> onShape; // 0x520, CAvatar::mountShape
    GP(CActor) mount;                   // 0x538
    S32 unk_53C;
    S32 unk_540;

    AvatarModeMount(CAvatar* avatar);                   // 0x80129B68
    virtual void Init();                                                    // slot 0, 0x80129C4C
    virtual void TuningChanged();                                           // slot 1, 0x80129D04
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80129D08
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80129D10
    virtual void AvatarMode_v04();                                          // slot 4, 0x801829E0
    virtual void AvatarMode_v05();                                          // slot 5, 0x801829E4
    virtual int WantsControl();                                             // slot 6, 0x80129D14
    virtual AvatarState* Begin();                                           // slot 7, 0x80129FD4
    virtual void End();                                                     // slot 8, 0x8012A03C
    virtual AvatarState* Continue();                                        // slot 9, 0x8012A0B8
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power); // slot 11, 0x8012A468
    virtual int GetSaveSize();                                              // slot 12, 0x8012A340
    virtual int Save(void* data, int save);                                 // slot 13, 0x8012A360

    void ComputeMount() asm("AvatarModeMount__ComputeMount");
    void ComputeMountShape() asm("AvatarModeMount__ComputeMountShape");
};
SIZE_CHECK(AvatarModeMount, 0x544);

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
    char unk_F4[0x10];
    S32 unk_104;
    F32 unk_108;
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
    F32 unk_22C;
    Vec3f jumpVelocity;                 // 0x230
    S32 unk_23C;
    F32 unk_240;
    F32 unk_244;
    F32 unk_248;
    F32 unk_24C;
    F32 unk_250;
    F32 unk_254;
    F32 unk_258;

    AvatarSwimSurface(CAvatar* avatar, AvatarModeSwim* mode); // 0x8014A984
    virtual void Init();                                                    // slot 0, 0x8014AB68
    virtual void TuningChanged();                                           // slot 1, 0x8014B248
    virtual void Begin();                                                   // slot 5, 0x8014B4A4
    virtual void Think();                                                   // slot 7, 0x8014B2EC
    virtual void Step(F32 dt);                                              // slot 9, 0x8014B5E4
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8014B608
    virtual void AfterSteps();                                              // slot 11, 0x8014BF64

    void On_8014B714() asm("AvatarSwimSurface__OnStick");
    void On_8014BB00() asm("AvatarSwimSurface__StartJump");
    void On_8014BC38() asm("AvatarSwimSurface__StartDive");
    void On_8014BC48() asm("AvatarSwimSurface__TryPickUp");
    void On_8014BCE8() asm("fn_8014BCE8");
    void On_8014BCEC() asm("fn_8014BCEC");
    void CompleteSurfaceStroke() asm("CompleteSurfaceStroke");
    void CompleteJump() asm("CompleteJump");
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
    S32 unk_1A4;
    S32 unk_1A8;
    F32 unk_1AC;
    F32 unk_1B0;
    F32 SwimSubmergedKickSpeed;         // 0x1B4
    F32 SwimSubmergedStrokeSpeed;       // 0x1B8
    F32 SwimStrokeWindow;               // 0x1BC
    F32 SwimDiveSpeed;                  // 0x1C0
    F32 SwimDivePitch;                  // 0x1C4
    F32 unk_1C8;
    F32 unk_1CC;
    Vec3f unk_1D0;
    F32 unk_1DC;
    F32 unk_1E0;

    AvatarSwimSubmerged(CAvatar* avatar, AvatarModeSwim* mode); // 0x801238AC
    virtual void Init();                                                    // slot 0, 0x80123B04
    virtual void TuningChanged();                                           // slot 1, 0x80123C28
    virtual void Begin();                                                   // slot 5, 0x80123CB8
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801240F8
    virtual void Step(F32 dt);                                              // slot 9, 0x8012421C
    virtual void AvatarState_v27();                                         // slot 27, 0x801242FC

    void On_80123E18() asm("AvatarSwimSubmerged__OnStick");
    void On_80182964() asm("AvatarSwimSubmerged__OnSwimPressed");
    void On_80182970() asm("AvatarSwimSubmerged__OnSwimReleased");
    void On_80123E8C() asm("AvatarSwimSubmerged__StartStroke");
    void On_80123EF0() asm("AvatarSwimSubmerged__QueueStroke");
    void On_80124038() asm("AvatarSwimSubmerged__StartKick");
    void On_80124098() asm("AvatarSwimSubmerged__StartGlide");
    void On_8012425C() asm("AvatarSwimSubmerged__TryPickUp");
    void CompleteStroke() asm("CompleteStroke");
    void MidDive() asm("MidDive");
    void CompleteDive() asm("CompleteDive");
};
SIZE_CHECK(AvatarSwimSubmerged, 0x1E4);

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
    LazyValue<AvatarModeSwim, S32> waterMaterial; // 0x528, CAvatar::waterMaterial
    LazyValue<AvatarModeSwim, Vec3f> waterFlow; // 0x540, CAvatar::waterFlow
    S32 unk_560;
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
    S32 underWater;                     // 0x5B0
    S32 unk_5B4;
    S32 unk_5B8;
    S32 unk_5BC;
    F32 unk_5C0;
    S32 material;                       // 0x5C4, of the water
    F32 unk_5C8;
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
    virtual void AvatarMode_v04();                                          // slot 4, 0x8018297C
    virtual void AvatarMode_v05();                                          // slot 5, 0x80182980
    virtual int WantsControl();                                             // slot 6, 0x8014DFB4
    virtual AvatarState* Begin();                                           // slot 7, 0x8014E160
    virtual void End();                                                     // slot 8, 0x8014E774
    virtual AvatarState* Continue();                                        // slot 9, 0x8014E88C
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power); // slot 11, 0x8014F834
    virtual int GetSaveSize();                                              // slot 12, 0x801506D8
    virtual int Save(void* data, int save);                                 // slot 13, 0x801506F8

    void ComputeWater() asm("AvatarModeSwim__ComputeWater");
};
SIZE_CHECK(AvatarModeSwim, 0x604);

// Base of the states in an updraft.
class AvatarUpdraftState : public AvatarState {
public:
    AvatarInputMap inputs;              // 0x8
    GP(AvatarModeUpdraft) mode;         // 0xF0

    AvatarUpdraftState(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x80152D40
    virtual void AvatarState_v04();                                         // slot 4, 0x801827A4
    virtual void Begin();                                                   // slot 5, 0x80152D8C
    virtual void Think();                                                   // slot 7, 0x80152DB8
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80152DBC
    virtual void Step(F32 dt);                                              // slot 9, 0x80152DE0
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80152E04
    virtual void AfterSteps();                                              // slot 11, 0x80152E08
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x80152E0C
};
SIZE_CHECK(AvatarUpdraftState, 0xF4);

// Flying in the updraft of a fan.
class AvatarUpdraftFan_36C490 : public AvatarUpdraftState {
public:
    FunctorB<AvatarUpdraftFan_36C490> on_F4; // 0xF4
    FunctorA<AvatarUpdraftFan_36C490> on_104; // 0x104
    FunctorA<AvatarUpdraftFan_36C490> on_114; // 0x114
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
    F32 ascentSlope;                    // 0x18C
    F32 speedCurve[4];                  // 0x190
    F32 speedSlope;                     // 0x1A0
    F32 unk_1A4;
    F32 unk_1A8;

    AvatarUpdraftFan_36C490(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x8011E7A4
    virtual void Init();                                                    // slot 0, 0x8011E8BC
    virtual void TuningChanged();                                           // slot 1, 0x8011EBC8
    virtual void Begin();                                                   // slot 5, 0x8011F058
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8011F11C
    virtual int AvatarState_v23();                                          // slot 23, 0x80182950

    void On_8011EFE4() asm("AvatarUpdraftFan__OnStick");
    void On_8011E8A0() asm("AvatarUpdraftFan__OnThrust");
    void On_8011E8AC() asm("AvatarUpdraftFan__OnThrustEnd");
};
SIZE_CHECK(AvatarUpdraftFan_36C490, 0x1AC);

// Flying in a fixed arena, a copy of AvatarUpdraftFan_36C490 with its own limits.
class AvatarUpdraftFan_36C370 : public AvatarUpdraftState {
public:
    FunctorB<AvatarUpdraftFan_36C370> on_F4; // 0xF4
    FunctorA<AvatarUpdraftFan_36C370> on_104; // 0x104
    FunctorA<AvatarUpdraftFan_36C370> on_114; // 0x114
    FunctorA<AvatarUpdraftFan_36C370> on_124; // 0x124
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
    F32 ascentSlope;                    // 0x19C
    F32 speedCurve[4];                  // 0x1A0
    F32 speedSlope;                     // 0x1B0
    F32 unk_1B4;
    F32 unk_1B8;
    S32 unk_1BC;

    AvatarUpdraftFan_36C370(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x8017B40C
    virtual void Init();                                                    // slot 0, 0x8017B578
    virtual void TuningChanged();                                           // slot 1, 0x8017B8B4
    virtual void AvatarState_v04();                                         // slot 4, 0x8017C480
    virtual void Begin();                                                   // slot 5, 0x8017C050
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8017C23C
    virtual int AvatarState_v23();                                          // slot 23, 0x80182958

    void On_8017BCDC() asm("AvatarArenaUpdraft__OnStick");
    void On_8017B55C() asm("AvatarArenaUpdraft__ThrustOn");
    void On_8017B568() asm("AvatarArenaUpdraft__ThrustOff");
    void On_8017B558() asm("AvatarArenaUpdraft__IgnoreInput");
};
SIZE_CHECK(AvatarUpdraftFan_36C370, 0x1C0);

// Flapping up in an updraft.
class AvatarUpdraftChicken : public AvatarUpdraftState {
public:
    FunctorB<AvatarUpdraftChicken> on_F4; // 0xF4
    FunctorA<AvatarUpdraftChicken> on_104; // 0x104
    FunctorA<AvatarUpdraftChicken> on_114; // 0x114
    F32 speed;                          // 0x124, running average
    F32 unk_128;
    S32 unk_12C;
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
    virtual int AvatarState_v23();                                          // slot 23, 0x801827B0
    virtual int GetSaveSize();                                              // slot 25, 0x80156E20
    virtual int Save(void* data, int save);                                 // slot 26, 0x80156E28

    void On_80156AD4() asm("AvatarUpdraftChicken__Stick");
    void On_801565DC() asm("AvatarUpdraftChicken__FlapPressed");
    void On_801566A4() asm("AvatarUpdraftChicken__FlapReleased");
};
SIZE_CHECK(AvatarUpdraftChicken, 0x170);

// Gliding in an updraft.
class AvatarUpdraftSquirrel : public AvatarUpdraftState {
public:
    char unk_F4[0x10];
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
    F32 unk_190;
    S32 onGround;                       // 0x194

    AvatarUpdraftSquirrel(CAvatar* avatar, AvatarModeUpdraft* mode); // 0x80156ED8
    virtual void Init();                                                    // slot 0, 0x80156FA4
    virtual void TuningChanged();                                           // slot 1, 0x80157380
    virtual void Begin();                                                   // slot 5, 0x80157434
    virtual void End();                                                     // slot 6, 0x80157AD8
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801575CC
    virtual void Step(F32 dt);                                              // slot 9, 0x801576EC
    virtual void AfterSteps();                                              // slot 11, 0x801579A0
    virtual int AvatarState_v23();                                          // slot 23, 0x801827A8

    void On_80157B38() asm("AvatarUpdraftSquirrel__Stick");
    void On_80157384() asm("AvatarUpdraftSquirrel__FlapPressed");
    void On_80157404() asm("AvatarUpdraftSquirrel__FlapReleased");
};
SIZE_CHECK(AvatarUpdraftSquirrel, 0x198);
OFFSET_CHECK(AvatarUpdraftSquirrel, on_104, 0x104);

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
    AvatarUpdraftFan_36C490 fan;        // 0x10
    AvatarUpdraftSquirrel squirrel;     // 0x1BC
    AvatarUpdraftChicken chicken;       // 0x354
    AvatarUpdraftFan_36C370 arena;      // 0x4C4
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
    virtual void AvatarMode_v04();                                          // slot 4, 0x80182960
    virtual void AvatarMode_v05();                                          // slot 5, 0x80152CA0
    virtual int WantsControl();                                             // slot 6, 0x80151A98
    virtual AvatarState* Begin();                                           // slot 7, 0x80151AF4
    virtual void End();                                                     // slot 8, 0x80151DA8
    virtual AvatarState* Continue();                                        // slot 9, 0x80151DF8
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power); // slot 11, 0x80152C38
    virtual int GetSaveSize();                                              // slot 12, 0x80152A80
    virtual int Save(void* data, int save);                                 // slot 13, 0x80152AD0
    virtual void AvatarModeUpdraft_v14(void* other);                        // slot 14, 0x80152CD8

    void ComputeUpdraft() asm("AvatarModeUpdraft__ComputeUpdraft");
};
SIZE_CHECK(AvatarModeUpdraft, 0x71C);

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

// Loop sound handle with the volume it was started with.
struct AvatarLoopSound {
    S32 handle;
    F32 unk_4;
};
SIZE_CHECK(AvatarLoopSound, 0x8);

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
    AvatarLoopSound sounds[3];          // 0xF4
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
    virtual void AvatarState_v03();                                         // slot 3, 0x80169678
    virtual void AvatarState_v04();                                         // slot 4, 0x80169580
    virtual void Begin();                                                   // slot 5, 0x8016939C
    virtual void End();                                                     // slot 6, 0x8016957C
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8016A1B0
    virtual void Step(F32 dt);                                              // slot 9, 0x8016A59C
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8016A290
    virtual CollisionInterface* AvatarState_v14(CStageEntity* other);       // slot 14, 0x8016A880
    virtual int AvatarState_v16(CActor* other, Contact* contact, int arg);  // slot 16, 0x8016A7B4
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x8016A8A4
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8016A964

    void On_80169D38() asm("AvatarFloatKayakState__Steer");
    void On_801696F8() asm("AvatarFloatKayakState__JumpPressed");
    void On_80169998() asm("AvatarFloatKayakState__JumpReleased");
    void On_80169B04() asm("AvatarFloatKayakState__DuckPressed");
    void On_80169BB0() asm("AvatarFloatKayakState__DuckReleased");
    void On_80169CA0() asm("AvatarFloatKayakState__AttackA");
    void On_80169C08() asm("AvatarFloatKayakState__AttackB");
};
SIZE_CHECK(AvatarFloatKayakState, 0x1A8);

// Mode 9, floating on a river.
class AvatarModeFloat : public AvatarMode {
public:
    FloatingBody body;                  // 0x8
    char unk_12C[0x8];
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
    virtual void AvatarMode_v04();                                          // slot 4, 0x80166BC4
    virtual void AvatarMode_v05();                                          // slot 5, 0x80166BFC
    virtual int WantsControl();                                             // slot 6, 0x80165D50
    virtual AvatarState* Begin();                                           // slot 7, 0x80166C34
    virtual void End();                                                     // slot 8, 0x80166C84
    virtual AvatarState* Continue();                                        // slot 9, 0x80166CBC
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power); // slot 11, 0x80166E84
    virtual int GetSaveSize();                                              // slot 12, 0x80166D38
    virtual int Save(void* data, int save);                                 // slot 13, 0x80166D40
    virtual void AvatarModeFloat_v14();                                     // slot 14, 0x80182A0C
    virtual void AvatarModeFloat_v15();                                     // slot 15, 0x80182A10
    virtual void AvatarModeFloat_v16(float dt);                             // slot 16, 0x80182A44
    virtual void AvatarModeFloat_v17();                                     // slot 17, 0x80182A7C
    virtual void AvatarModeFloat_v18();                                     // slot 18, 0x80182A80

    void ComputeHit() asm("AvatarModeFloat__ComputeHit");
    void ComputeRiverDistance() asm("AvatarModeFloat__ComputeRiverDistance");
};
SIZE_CHECK(AvatarModeFloat, 0x558);

// Hanging on a rope.
class AvatarRopeState : public AvatarState {
public:
    S32 stopped;                        // 0x8
    GP(AvatarModeRope) mode;            // 0xC
    AvatarInputMap inputs;              // 0x10
    FunctorA<AvatarRopeState> on_F8;    // 0xF8
    FunctorA<AvatarRopeState> on_108;   // 0x108
    FunctorA<AvatarRopeState> on_118;   // 0x118
    FunctorA<AvatarRopeState> on_128;   // 0x128
    FunctorB<AvatarRopeState> on_138;   // 0x138
    FunctorA<AvatarRopeState> on_148;   // 0x148
    FunctorA<AvatarRopeState> on_158;   // 0x158
    S32 locked;                         // 0x168
    S32 gear;                           // 0x16C
    S32 sound;                          // 0x170, loop

    AvatarRopeState(CAvatar* avatar, AvatarModeRope* mode); // 0x801458FC
    virtual void Init();                                                    // slot 0, 0x80145AB4
    virtual void Begin();                                                   // slot 5, 0x80145AE4
    virtual void Think();                                                   // slot 7, 0x80145BB4
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80145BD4
    virtual void Step(F32 dt);                                              // slot 9, 0x80145CE0
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80145D04
    virtual void AfterSteps();                                              // slot 11, 0x80145D28
    virtual int AvatarState_v16(CActor* other, Contact* contact, int arg);  // slot 16, 0x80145D4C
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x80145D70
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x80145D74

    void On_80145D90() asm("AvatarRopeState__LockClimb");
    void On_80145D9C() asm("AvatarRopeState__StartSwing");
    void On_801825BC() asm("AvatarRopeState__StopReleased");
    void On_80145DC4() asm("fn_80145DC4");
    void On_80146380() asm("AvatarRopeState__Climb");
    void On_80145DFC() asm("fn_80145DFC");
    void On_80145E00() asm("fn_80145E00");
};
SIZE_CHECK(AvatarRopeState, 0x174);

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
    S32 unk_60;
    S16 segment;                        // 0x64, of the rope, with the distance along it
    char unk_66[0x2];
    S32 unk_68;
    S16 unk_6C;
    char unk_6E[0x2];
    F32 distance;                       // 0x70
    F32 unk_74;
    GP(CRope) next;                     // 0x78, the rope to take
    GP(CRope) rope;                     // 0x7C, held
    S32 unk_80;
    F32 unk_84;
    F32 unk_88;
    F32 savedCameraDistance;            // 0x8C
    F32 savedCameraHeight;              // 0x90
    F32 heading;                        // 0x94
    F32 headingRate;                    // 0x98
    F32 speed;                          // 0x9C, up is negative
    S16 oldSegment;                     // 0xA0
    char unk_A2[0x2];
    F32 oldDistance;                    // 0xA4
    S32 unk_A8;
    GP(CRope) retrieved;                // 0xAC, the rope that is being pulled in
    S32 retrieveState;                  // 0xB0
    F32 retrieveLength;                 // 0xB4
    F32 unk_B8;
    F32 retrieveTime;                   // 0xBC
    S32 unk_C0;
    S32 unk_C4;
    S32 sound;                          // 0xC8, loop
    Vec3f unk_CC;
    Vec3f unk_D8;
    AvatarRopeState state;              // 0xE4

    AvatarModeRope(CAvatar* avatar);                    // 0x8014264C
    ~AvatarModeRope();                                  // 0x80142708
    virtual void Init();                                                    // slot 0, 0x80142770
    virtual void TuningChanged();                                           // slot 1, 0x80142A44
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80142A48
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80142A50
    virtual void AvatarMode_v04();                                          // slot 4, 0x801825C8
    virtual void AvatarMode_v05();                                          // slot 5, 0x801825CC
    virtual int WantsControl();                                             // slot 6, 0x80142A54
    virtual AvatarState* Begin();                                           // slot 7, 0x80142A6C
    virtual void End();                                                     // slot 8, 0x80142D40
    virtual AvatarState* Continue();                                        // slot 9, 0x80142E6C
    virtual void Update(F32 dt);                                            // slot 10, 0x80142E74
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power); // slot 11, 0x80145568
    virtual int GetSaveSize();                                              // slot 12, 0x80145610
    virtual int Save(void* data, int save);                                 // slot 13, 0x80145630
};
SIZE_CHECK(AvatarModeRope, 0x258);
OFFSET_CHECK(AvatarModeRope, RopeTargetSnapAngle, 0x5C);
OFFSET_CHECK(AvatarModeRope, distance, 0x70);
OFFSET_CHECK(AvatarModeRope, oldDistance, 0xA4);

// Hanging on a ledge.
class AvatarLedgeState : public AvatarState {
public:
    char unk_8[0x4];
    S32 unk_C;
    U32 flags;                          // 0x10
    S32 unk_14;
    S32 unk_18;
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
    virtual int AvatarState_v16(CActor* other, Contact* contact, int arg);  // slot 16, 0x801257AC
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x801257B4
    virtual int AvatarLedgeState_v28();                                     // slot 28, 0x801245A8
    virtual void AvatarLedgeState_v29();                                    // slot 29, 0x80124640
    virtual void AvatarLedgeState_v30();                                    // slot 30, 0x80124644
    virtual int AvatarLedgeState_v31();                                     // slot 31, 0x80125838

    void On_8012590C() asm("AvatarLedgeState__HandleStick");
    void On_80125B1C() asm("AvatarLedgeState__ClimbUp");
    void On_80125BB4() asm("fn_80125BB4");
    void On_80125BB8() asm("fn_80125BB8");
};
SIZE_CHECK(AvatarLedgeState, 0x180);
OFFSET_CHECK(AvatarLedgeState, inputs, 0x54);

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
    virtual void AvatarMode_v04();                                          // slot 4, 0x80182AD0
    virtual void AvatarMode_v05();                                          // slot 5, 0x80182AD4
    virtual int WantsControl();                                             // slot 6, 0x80125BBC
    virtual AvatarState* Begin();                                           // slot 7, 0x80125CA4
    virtual void End();                                                     // slot 8, 0x80125D20
    virtual AvatarState* Continue();                                        // slot 9, 0x80125D98
    virtual int GetSaveSize();                                              // slot 12, 0x80128E78
    virtual int Save(void* data, int save);                                 // slot 13, 0x80128E98
};
SIZE_CHECK(AvatarModeLedge, 0x194);

// Sliding on a zipline.
class AvatarZiplineState : public AvatarState {
public:
    GP(AvatarModeZipline) mode;         // 0x8
    AvatarInputMap inputs;              // 0xC
    FunctorA<AvatarZiplineState> on_F4; // 0xF4
    FunctorB<AvatarZiplineState> on_104; // 0x104
    S32 unk_114;
    F32 unk_118;

    AvatarZiplineState(CAvatar* avatar, AvatarModeZipline* mode); // 0x8015445C
    virtual void Init();                                                    // slot 0, 0x801544FC
    virtual void Begin();                                                   // slot 5, 0x80154514
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x801545C4
    virtual void Step(F32 dt);                                              // slot 9, 0x80154674
    virtual void AfterSteps();                                              // slot 11, 0x80154698
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x801546D8
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x801546BC

    void On_80154BA0() asm("AvatarZiplineState__OnLetGo");
    void On_80154BCC() asm("AvatarZiplineState__OnStick");
};
SIZE_CHECK(AvatarZiplineState, 0x11C);

// Mode 5, on a zipline (CZipline).
class AvatarModeZipline : public AvatarMode {
public:
    U32 flags;                          // 0x8, 0x80000000 at full speed, 0x40000000 faces along the line
    GP(CZipline) zipline;               // 0xC
    GP(CZipline) next;                  // 0x10
    F32 distance;                       // 0x14, along the line
    F32 unk_18;
    F32 unk_1C;
    Vec3f acceleration;                 // 0x20
    F32 speed;                          // 0x2C
    Vec3f direction;                    // 0x30
    GP(char) effect;                    // 0x3C
    GP(char) unk_40;
    F32 unk_44;
    Vec3f grip;                         // 0x48, point of the line that is held
    S32 sound;                          // 0x54, loop
    AvatarZiplineState state;           // 0x58

    AvatarModeZipline(CAvatar* avatar);                 // 0x80152E44
    ~AvatarModeZipline();                               // 0x80152EB8
    virtual void Init();                                                    // slot 0, 0x80152F14
    virtual void TuningChanged();                                           // slot 1, 0x80152F38
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80152F3C
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80152F44
    virtual void AvatarMode_v04();                                          // slot 4, 0x801825B4
    virtual void AvatarMode_v05();                                          // slot 5, 0x801825B8
    virtual int WantsControl();                                             // slot 6, 0x80152F48
    virtual AvatarState* Begin();                                           // slot 7, 0x80152F60
    virtual void End();                                                     // slot 8, 0x801534F0
    virtual AvatarState* Continue();                                        // slot 9, 0x801535D4
    virtual void Update(F32 dt);                                            // slot 10, 0x801535FC
    virtual int GetSaveSize();                                              // slot 12, 0x8015436C
    virtual int Save(void* data, int save);                                 // slot 13, 0x8015438C
};
SIZE_CHECK(AvatarModeZipline, 0x174);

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
    S32 step;                           // 0xF4, the move that runs, 0 for none
    S32 active;                         // 0xF8
    S32 unk_FC;
    Vec3f transitionVelocity;           // 0x100
    F32 transitionTurn;                 // 0x10C
    F32 transitionEnd;                  // 0x110
    F32 transitionLast;                 // 0x114
    U8 bone;                            // 0x118
    char unk_119[0x3];
    GP(AvatarModeInteract) mode;        // 0x11C
    AvatarInputMap inputs;              // 0x120
    S32 unk_208;
    F32 timer;                          // 0x20C
    F32 rate;                           // 0x210
    F32 distance;                       // 0x214
    Vec3f from;                         // 0x218
    char unk_224[0x20];
    Vec3f goal;                         // 0x244
    F32 goalDistance;                   // 0x250
    Vec3f goalVelocity;                 // 0x254
    char unk_260[0x18];
    S32 unk_278;                        // 0x278, the actor to follow in step 13, a timer in step 21

    AvatarInteractState(CAvatar* avatar, AvatarModeInteract* mode); // 0x80146904
    virtual void Init();                                                    // slot 0, 0x80146CD8
    virtual void Begin();                                                   // slot 5, 0x80146D88
    virtual void End();                                                     // slot 6, 0x801478A8
    virtual void Think();                                                   // slot 7, 0x80147940
    virtual void Step(F32 dt);                                              // slot 9, 0x80149A30
    virtual void AfterSteps();                                              // slot 11, 0x80147944
    virtual void AvatarState_v13();                                         // slot 13, 0x80147DC4
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x80149A04

    void On_801475E8() asm("fn_801475E8");
    void On_80147678() asm("fn_80147678");
    void On_801476C8() asm("AvatarInteractState__Cancel");
    void On_801477F4() asm("AvatarInteractState__OnStick");
    void ComputeSmoothTransition() asm("ComputeSmoothTransition_80148234");
    void SmoothTransition() asm("SmoothTransition_80148510");
    void SmoothTransitionFinish() asm("SmoothTransitionFinish_80148648");
    void SetPickupObjectVisibility() asm("SetPickupObjectVisibility_801486A4");
    void ShowPlaceObject() asm("ShowPlaceObject_80148760");
    void DoActionPickup() asm("DoActionPickup_80148810");
    void PickupObject() asm("PickupObject_80148834");
    void SetCamera() asm("SetCamera_80148FE8");
    void GremlinAttack() asm("GremlinAttack_8014900C");
    void StumbleToTarget() asm("StumbleToTarget_80149434");
};
SIZE_CHECK(AvatarInteractState, 0x27C);
OFFSET_CHECK(AvatarInteractState, savedCameraMode, 0xEC);
OFFSET_CHECK(AvatarInteractState, mode, 0x11C);
OFFSET_CHECK(AvatarInteractState, goal, 0x244);

// Mode 2, scripted interactions.
class AvatarModeInteract : public AvatarMode {
public:
    AvatarInteractState state;          // 0x8

    AvatarModeInteract(CAvatar* avatar);                // 0x80146688
    virtual void Init();                                                    // slot 0, 0x801466D4
    virtual void TuningChanged();                                           // slot 1, 0x80146714
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80146718
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x80146720
    virtual void AvatarMode_v04();                                          // slot 4, 0x801829E8
    virtual void AvatarMode_v05();                                          // slot 5, 0x801829EC
    virtual int WantsControl();                                             // slot 6, 0x80146724
    virtual AvatarState* Begin();                                           // slot 7, 0x80146750
    virtual void End();                                                     // slot 8, 0x801467B8
    virtual AvatarState* Continue();                                        // slot 9, 0x8014687C
    virtual void Update(F32 dt);                                            // slot 10, 0x801468B8
    virtual int GetSaveSize();                                              // slot 12, 0x801468C4
    virtual int Save(void* data, int save);                                 // slot 13, 0x801468E4
};
SIZE_CHECK(AvatarModeInteract, 0x284);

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
    char unk_510[0x8];
};
SIZE_CHECK(AvatarRoamTuning, 0x518);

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
    virtual void AvatarState_v12();                                         // slot 12, 0x80182618
    virtual void AvatarState_v13();                                         // slot 13, 0x8018261C
    virtual CollisionInterface* AvatarState_v14(CStageEntity* other);       // slot 14, 0x8013DD70
    virtual int AvatarState_v16(CActor* other, Contact* contact, int arg);  // slot 16, 0x8013DD94
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x8013DDB8
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x8013DDDC
    virtual void AvatarState_v20(int arg);                                  // slot 20, 0x8013DE14
    virtual void AvatarState_v27();                                         // slot 27, 0x8013DE38
    virtual const U32* AvatarRoamState_v28();                               // slot 28, 0x80182620

    void On_8013DE5C() asm("AvatarRoamState__OnStick");
};
SIZE_CHECK(AvatarRoamState, 0x110);

// Walking, jumping and fighting on foot.
class AvatarRoamStandard : public AvatarRoamState {
public:
    FunctorA<AvatarRoamStandard> on_110; // 0x110
    FunctorA<AvatarRoamStandard> on_120; // 0x120
    FunctorA<AvatarRoamStandard> on_130; // 0x130
    FunctorA<AvatarRoamStandard> on_140; // 0x140
    FunctorA<AvatarRoamStandard> on_150; // 0x150
    FunctorA<AvatarRoamStandard> on_160; // 0x160
    FunctorA<AvatarRoamStandard> on_170; // 0x170
    FunctorA<AvatarRoamStandard> on_180; // 0x180
    FunctorA<AvatarRoamStandard> on_190; // 0x190
    FunctorA<AvatarRoamStandard> on_1A0; // 0x1A0
    FunctorA<AvatarRoamStandard> on_1B0; // 0x1B0
    FunctorA<AvatarRoamStandard> on_1C0; // 0x1C0
    FunctorA<AvatarRoamStandard> on_1D0; // 0x1D0
    FunctorA<AvatarRoamStandard> on_1E0; // 0x1E0
    FunctorA<AvatarRoamStandard> on_1F0; // 0x1F0
    FunctorA<AvatarRoamStandard> on_200; // 0x200
    FunctorA<AvatarRoamStandard> on_210; // 0x210
    FunctorA<AvatarRoamStandard> on_220; // 0x220
    FunctorA<AvatarRoamStandard> on_230; // 0x230
    FunctorA<AvatarRoamStandard> on_240; // 0x240
    FunctorA<AvatarRoamStandard> on_250; // 0x250
    FunctorA<AvatarRoamStandard> on_260; // 0x260
    FunctorA<AvatarRoamStandard> on_270; // 0x270
    FunctorA<AvatarRoamStandard> on_280; // 0x280
    FunctorA<AvatarRoamStandard> on_290; // 0x290
    FunctorA<AvatarRoamStandard> on_2A0; // 0x2A0
    FunctorA<AvatarRoamStandard> on_2B0; // 0x2B0
    FunctorA<AvatarRoamStandard> on_2C0; // 0x2C0
    FunctorA<AvatarRoamStandard> on_2D0; // 0x2D0
    S32 unk_2E0;
    F32 unk_2E4;
    F32 leftGroundTime;                 // 0x2E8
    F32 jumpStartTime;                  // 0x2EC
    S32 unk_2F0;
    Vec3f goal;                         // 0x2F4
    F32 history[3];                     // 0x300
    S32 unk_30C;
    S32 unk_310;
    S32 unk_314;
    S32 jumping;                        // 0x318
    S32 canDoubleJump;                  // 0x31C
    S32 unk_320;
    S32 unk_324;
    F32 unk_328;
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

    void On_8012B7A8() asm("AvatarRoamStandard__OnJump");
    void On_8012B850() asm("AvatarRoamStandard__JumpAtMount");
    void On_8012D504() asm("AvatarRoamStandard__ReleaseAirAttack");
    void On_8012C6E0() asm("AvatarRoamStandard__Swing");
    void On_8012CE74() asm("AvatarRoamStandard__PressThrow");
    void On_8012D098() asm("AvatarRoamStandard__PressAction");
    void On_8012D26C() asm("AvatarRoamStandard__AirAttack");
    void On_8012D508() asm("AvatarRoamStandard__HoldSwing");
    void On_8012DA74() asm("AvatarRoamStandard__ReleaseThrow");
    void On_8012DCDC() asm("AvatarRoamStandard__HoldThrow");
    void On_8012DF40() asm("AvatarRoamStandard__ReleaseJujuThrow");
    void On_8012C250() asm("AvatarRoamStandard__OnBolaRelease");
    void On_8012C274() asm("AvatarRoamStandard__OnBolaReleaseAlt");
    void On_8012C0E4() asm("AvatarRoamStandard__StartBolaMode2");
    void On_8012C018() asm("AvatarRoamStandard__StartBolaThrow");
    void On_8012C58C() asm("AvatarRoamStandard__ReleaseBolaMode2");
    void On_8012E19C() asm("AvatarRoamStandard__UseBlowgun");
    void On_8012B7A4() asm("fn_8012B7A4");
    void On_8012B6F4() asm("fn_8012B6F4");
    void On_8012B7A0() asm("fn_8012B7A0");
    void On_8012B63C() asm("fn_8012B63C");
    void On_8012BF78() asm("AvatarRoamStandard__SelectNextItem");
    void On_8012BFC8() asm("AvatarRoamStandard__SelectPreviousItem");
    void On_8012E33C() asm("AvatarRoamStandard__ThrowMagicSphere");
    void On_8012E3D8() asm("AvatarRoamStandard__ToggleBolas");
    void On_8012E5A8() asm("AvatarRoamStandard__SendGo");
    void On_8012ED8C() asm("AvatarRoamStandard__PressSpiritAttack");
    void On_8012EE60() asm("AvatarRoamStandard__HoldSpiritAttack");
    void On_8012EF10() asm("AvatarRoamStandard__ReleaseSpiritAttack");
};
SIZE_CHECK(AvatarRoamStandard, 0x348);

// Carrying a sheep. The scripts call MoveSheepToTarget, MoveSheepFromTarget, SheepIsOn and SheepIsOff.
class AvatarRoamSheep : public AvatarRoamState {
public:
    FunctorA<AvatarRoamSheep> on_110;   // 0x110
    FunctorA<AvatarRoamSheep> on_120;   // 0x120
    S32 unk_130;
    U32 flags;                          // 0x134
    F32 distance;                       // 0x138
    GP(char) emitter;                   // 0x13C

    AvatarRoamSheep(CAvatar* avatar, AvatarModeRoam* mode); // 0x8014100C
    ~AvatarRoamSheep();                                 // 0x80141144
    virtual void Init();                                                    // slot 0, 0x801411A0
    virtual void Begin();                                                   // slot 5, 0x801411D4
    virtual void End();                                                     // slot 6, 0x801413B0
    virtual void Think();                                                   // slot 7, 0x80141508
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x80141AF8
    virtual void AfterSteps();                                              // slot 11, 0x80141BF0
    virtual ActorInterface* AvatarState_v19();                              // slot 19, 0x80141FFC
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8014200C
    virtual int GetSaveSize();                                              // slot 25, 0x801425BC
    virtual int Save(void* data, int save);                                 // slot 26, 0x801425C4

    void On_8014233C() asm("AvatarRoamSheep__OnPutDown");
    void On_801423F0() asm("AvatarRoamSheep__OnBleat");
};
SIZE_CHECK(AvatarRoamSheep, 0x140);

// Projectile thrown by AvatarRoamBoomDust: flies down to a height and splashes there.
struct AvatarThrownPuff {
    S32 effect;
    F32 life;
    F32 floorHeight;
    Vec3f velocity;                         // 0x0C
    GP(CActor) target;                      // 0x18
};
SIZE_CHECK(AvatarThrownPuff, 0x1C);

// Carrying and throwing an object.
class AvatarRoamBoomDust : public AvatarRoamState {
public:
    FunctorA<AvatarRoamBoomDust> on_110; // 0x110
    GP(CActor) carried;                 // 0x120
    S32 charging;                       // 0x124
    S32 breaksTarget;                   // 0x128
    U8 bone;                            // 0x12C
    char unk_12D[0x3];
    S32 slowed;                         // 0x130
    Vec3f splashPos;                    // 0x134
    S32 splashSound;                    // 0x140
    F32 splashSoundTime;                // 0x144
    AvatarThrownPuff puffs[32];         // 0x148
    S32 puffsActive;                    // 0x4C8
    F32 unk_4CC;
    F32 charge;                         // 0x4D0, 0 to 3

    AvatarRoamBoomDust(CAvatar* avatar, AvatarModeRoam* mode); // 0x8015AE54
    ~AvatarRoamBoomDust();                              // 0x8015AEC8
    virtual void Init();                                                    // slot 0, 0x8015AEFC
    virtual void Begin();                                                   // slot 5, 0x8015AF5C
    virtual void End();                                                     // slot 6, 0x8015B394
    virtual void Think();                                                   // slot 7, 0x8015B434
    virtual void AfterSteps();                                              // slot 11, 0x8015BD70
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8015C1E8

    void On_8015C718() asm("AvatarRoamBoomDust__Throw");
};
SIZE_CHECK(AvatarRoamBoomDust, 0x4D4);
OFFSET_CHECK(AvatarRoamBoomDust, slowed, 0x130);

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

// Thrown by a trampoline or a catapult.
class AvatarRoamTrampoline : public AvatarRoamState {
public:
    F32 savedCameraDistance;            // 0x110
    GP(CActor) pad;                     // 0x114, the trampoline or catapult
    S32 unk_118;
    S32 step;                           // 0x11C
    S32 unk_120;
    F32 timer;                          // 0x124
    F32 fallSpeed;                      // 0x128
    S32 unk_12C;

    AvatarRoamTrampoline(CAvatar* avatar, AvatarModeRoam* mode); // 0x80157BD8
    virtual void Begin();                                                   // slot 5, 0x80157C2C
    virtual void End();                                                     // slot 6, 0x801580D8
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8015810C
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x80158E2C
};
SIZE_CHECK(AvatarRoamTrampoline, 0x130);

// Point that the avatar is sent to, the value of CAvatar::goal.
struct AvatarGoal {
    Vec3f pos;
    S32 kind;                               // 0x0C, 0 for none
    F32 radius;                             // 0x10
    S32 unk_14;
};
SIZE_CHECK(AvatarGoal, 0x18);

// Goes to the point in CAvatar::goal. The stick can move the point.
class AvatarRoam_36D4E0 : public AvatarRoamState {
public:
    FunctorB<AvatarRoam_36D4E0> on_110; // 0x110
    LazyValue<AvatarRoam_36D4E0, AvatarGoal> sentTo; // 0x120, CAvatar::goal
    char unk_14C[0x10];
    Vec3f goal;                         // 0x15C
    F32 distance;                       // 0x168
    F32 heading;                        // 0x16C
    S32 active;                         // 0x170
    GP(CActor) target;                  // 0x174

    AvatarRoam_36D4E0(CAvatar* avatar, AvatarModeRoam* mode); // 0x8010936C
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

    void On_801095B4() asm("AvatarRoamGoTo__OnStick");
    void ComputeGoal() asm("fn_8010AB70");
};
SIZE_CHECK(AvatarRoam_36D4E0, 0x178);
OFFSET_CHECK(AvatarRoam_36D4E0, goal, 0x15C);

// Lying on the ground after hitting a wall.
class AvatarRoamWallSplat : public AvatarRoamState {
public:
    EventFunctor<AvatarRoamWallSplat> onWallSplatFreeze; // 0x110
    EventFunctor<AvatarRoamWallSplat> onWallSplatRepel; // 0x120
    EventFunctor<AvatarRoamWallSplat> onBeginProneGetup; // 0x130
    EventFunctor<AvatarRoamWallSplat> onEndProneGetup; // 0x140
    S32 gettingUp;                      // 0x150

    AvatarRoamWallSplat(CAvatar* avatar, AvatarModeRoam* mode); // 0x80129374
    virtual void Init();                                                    // slot 0, 0x801294E4
    virtual void Begin();                                                   // slot 5, 0x801294F0
    virtual void End();                                                     // slot 6, 0x80129590
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8012959C
    virtual void AfterSteps();                                              // slot 11, 0x801295FC
    virtual void Touch(CActor* other, Contact* contact);                    // slot 18, 0x80129620
    virtual int GetSaveSize();                                              // slot 25, 0x80129B40
    virtual int Save(void* data, int save);                                 // slot 26, 0x80129B48

    void WallSplatFreeze() asm("WallSplatFreeze");
    void WallSplatRepel() asm("WallSplatRepel");
    void BeginProneGetup() asm("BeginProneGetup");
    void EndProneGetup() asm("EndProneGetup");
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
    virtual void AvatarState_v13();                                         // slot 13, 0x8013E828
    virtual int GetSaveSize();                                              // slot 25, 0x8013EA68
    virtual int Save(void* data, int save);                                 // slot 26, 0x8013EA70

    void On_8013E82C() asm("AvatarRoamTransform__OnStick");
    void On_8013E620() asm("AvatarRoamTransform__OnButton");
};
SIZE_CHECK(AvatarRoamTransform, 0x138);

// Item in the hand of an avatar in an animal form (descriptive name).
struct AvatarItemUse {
    GP(void) item;                      // for example the path of a warp mast
    GP(AvatarInputMap) inputs;          // 0x4
    GP(CAvatar) avatar;                 // 0x8
    S32 active;                         // 0xC

    AvatarItemUse(CAvatar* avatar, AvatarInputMap* inputs); // 0x80154C30
};
SIZE_CHECK(AvatarItemUse, 0x10);

// Squirrel form: flaps, or glides along a path.
class AvatarRoamSquirrel : public AvatarRoamState {
public:
    AvatarItemUse item;                 // 0x110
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
    F32 meter;                          // 0x1DC
    F32 shownMeter;                     // 0x1E0
    F32 savedMeter;                     // 0x1E4
    F32 unk_1E8;
    F32 unk_1EC;
    F32 unk_1F0;
    F32 unk_1F4;
    S32 unk_1F8;
    S32 unk_1FC;
    S32 unk_200;
    GP(char) effect;                    // 0x204
    U8 footBones[4];                    // 0x208, left and right, for the foot effects
    GP(Path) path;                      // 0x20C
    F32 pathTime;                       // 0x210
    S32 onPath;                         // 0x214
    char unk_218[0x4];
    S32 unk_21C;
    GP(char) unk_220;
    S32 unk_224;
    F32 unk_228;
    F32 unk_22C;
    F32 unk_230;

    AvatarRoamSquirrel(CAvatar* avatar, AvatarModeRoam* mode); // 0x80160770
    virtual void Init();                                                    // slot 0, 0x80160970
    virtual void TuningChanged();                                           // slot 1, 0x801609F4
    virtual void Begin();                                                   // slot 5, 0x80160FEC
    virtual void End();                                                     // slot 6, 0x80161798
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8016122C
    virtual void AfterSteps();                                              // slot 11, 0x80161274
    virtual int GetSaveSize();                                              // slot 25, 0x80161C00
    virtual int Save(void* data, int save);                                 // slot 26, 0x80161C08

    void On_801618D0() asm("AvatarRoamSquirrel__OnStick");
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

// Bear form: pushes blocks and slides.
class AvatarRoamBear : public AvatarRoamState {
public:
    AvatarItemUse item;                 // 0x110
    FunctorB<AvatarRoamBear> on_120;    // 0x120
    FunctorA<AvatarRoamBear> on_130;    // 0x130
    FunctorA<AvatarRoamBear> on_140;    // 0x140
    FunctorA<AvatarRoamBear> on_150;    // 0x150
    FunctorA<AvatarRoamBear> on_160;    // 0x160
    FunctorA<AvatarRoamBear> on_170;    // 0x170
    FunctorA<AvatarRoamBear> on_180;    // 0x180
    F32 unk_190;
    F32 unk_194;
    U8 footBones[4];                    // 0x198, left and right, for the foot effects
    S32 canPush;                        // 0x19C
    GP(CActor) target;                  // 0x1A0, the object to push
    S32 unk_1A4;
    S32 unk_1A8;
    GP(CActor) unk_1AC;
    GP(CActor) unk_1B0;
    S32 unk_1B4;
    S32 unk_1B8;
    S32 unk_1BC;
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
    virtual int AvatarState_v15(CActor* other, Contact* contact, U32* mine, U32* theirs); // slot 15, 0x8015A304
    virtual int AvatarState_v16(CActor* other, Contact* contact, int arg);  // slot 16, 0x8015A40C
    virtual int GetSaveSize();                                              // slot 25, 0x8015A854
    virtual int Save(void* data, int save);                                 // slot 26, 0x8015A85C

    void On_80159954() asm("AvatarRoamBear__Stick");
    void On_801591CC() asm("AvatarRoamBear__Jump");
    void On_8015A27C() asm("AvatarRoamBear__Attack");
    void On_80159254() asm("AvatarRoamBear__PushBlock");
    void On_801592C8() asm("AvatarRoamBear__PushTreeOver");
    void On_8015935C() asm("AvatarRoamBear__StartShakeTree");
    void On_801593E8() asm("AvatarRoamBear__StopShakeTree");
};
SIZE_CHECK(AvatarRoamBear, 0x21C);

// Boar form.
class AvatarRoamBoar : public AvatarRoamState {
public:
    AvatarItemUse item;                 // 0x110
    FunctorB<AvatarRoamBoar> on_120;    // 0x120
    FunctorA<AvatarRoamBoar> on_130;    // 0x130
    FunctorA<AvatarRoamBoar> on_140;    // 0x140
    FunctorA<AvatarRoamBoar> on_150;    // 0x150
    FunctorA<AvatarRoamBoar> on_160;    // 0x160
    FunctorA<AvatarRoamBoar> on_170;    // 0x170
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

    void On_8015ADB0() asm("AvatarRoamBoar__Stick");
    void On_8015AA30() asm("AvatarRoamBoar__Jump");
    void On_8015AAA4() asm("fn_8015AAA4");
    void On_8015AB24() asm("fn_8015AB24");
    void On_8015AAEC() asm("fn_8015AAEC");
    void On_8015AB6C() asm("fn_8015AB6C");
};
SIZE_CHECK(AvatarRoamBoar, 0x18C);

// Point that the tongue of the frog form can take hold of (descriptive name).
struct AvatarTonguePoint {
    Vec3f pos;
    char unk_0C[0x14];
};
SIZE_CHECK(AvatarTonguePoint, 0x20);

// Frog form: swings on its tongue.
class AvatarRoamFrog : public AvatarRoamState {
public:
    AvatarItemUse item;                 // 0x110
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
    GP(char) tongue;                    // 0x18C
    Vec3f tip;                          // 0x190
    Vec3f target;                       // 0x19C
    S32 targetKind;                     // 0x1A8
    F32 rangeSq;                        // 0x1AC
    Vec3f direction;                    // 0x1B0
    U8 unk_1BC;
    char unk_1BD[0x3];
    F32 length;                         // 0x1C0
    F32 reach;                          // 0x1C4
    F32 unk_1C8;
    Vec3f axis;                         // 0x1CC
    F32 angle;                          // 0x1D8
    Vec3f arm;                          // 0x1DC
    F32 swingSpeed;                     // 0x1E8
    F32 swingSide;                      // 0x1EC, 1 or -1
    F32 unk_1F0;
    F32 turn;                           // 0x1F4
    S32 unk_1F8;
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

    void On_8015FEA0() asm("AvatarRoamFrog__OnStick");
    void On_8015E1B0() asm("AvatarRoamFrog__OnJumpPressed");
    void On_8015E2A8() asm("AvatarRoamFrog__OnTonguePressed");
    void On_8015E29C() asm("AvatarRoamFrog__OnTongueReleased");
};
SIZE_CHECK(AvatarRoamFrog, 0x200);
OFFSET_CHECK(AvatarRoamFrog, length, 0x1C0);

// Chicken suit: flaps, glides and throws eggs.
class AvatarRoamChicken : public AvatarRoamState {
public:
    FunctorB<AvatarRoamChicken> on_110; // 0x110
    FunctorA<AvatarRoamChicken> on_120; // 0x120
    FunctorA<AvatarRoamChicken> on_130; // 0x130
    FunctorA<AvatarRoamChicken> on_140; // 0x140
    FunctorA<AvatarRoamChicken> on_150; // 0x150
    FunctorA<AvatarRoamChicken> on_160; // 0x160
    FunctorA<AvatarRoamChicken> on_170; // 0x170
    LazyValue<AvatarRoamChicken, F32> glide; // 0x180, CAvatar::chickenMeter
    F32 startTime;                      // 0x198
    F32 unk_19C;
    F32 unk_1A0;
    F32 unk_1A4;
    F32 glideSpeed;                     // 0x1A8
    F32 unk_1AC;
    F32 unk_1B0;
    F32 unk_1B4;
    F32 unk_1B8;
    F32 flapTimer;                      // 0x1BC
    F32 throwCooldown;                  // 0x1C0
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

    void On_8015DCBC() asm("AvatarRoamChicken__Stick");
    void On_8015CA54() asm("AvatarRoamChicken__DropEgg");
    void On_8015CBF4() asm("AvatarRoamChicken__Flap");
    void On_8015CD04() asm("AvatarRoamChicken__FlapReleased");
    void On_8015CD8C() asm("AvatarRoamChicken__Jump");
    void On_8015CD14() asm("AvatarRoamChicken__CameraPressed");
    void On_8015CD58() asm("AvatarRoamChicken__CameraReleased");
    void ComputeGlide() asm("AvatarRoamChicken__ComputeGlide");
};
SIZE_CHECK(AvatarRoamChicken, 0x1D4);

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
    GP(CActor) flea;                    // 0x154
    Vec3f direction;                    // 0x158
    GP(CActor) target;                  // 0x164
    Vec3f grip;                         // 0x168, offset of the flea from the hand
    F32 timer;                          // 0x174
    S32 accepted;                       // 0x178
    F32 lean;                           // 0x17C
    F32 hintTime;                       // 0x180
    S32 hints;                          // 0x184
    S32 hintShown;                      // 0x188
    S32 unk_18C;
    GP(char) reticle;                   // 0x190
    Vec3f aimPoint;                     // 0x194
    GP(char) effect;                    // 0x1A0
    U8 bone;                            // 0x1A4
    char unk_1A5[0x3];
    Vec3f anchor;                       // 0x1A8
    Vec3f unk_1B4;
    F32 unk_1C0;
    F32 unk_1C4;
    F32 aimPitch;                       // 0x1C8
    F32 aimYaw;                         // 0x1CC
    F32 shownPitch;                     // 0x1D0
    F32 shownYaw;                       // 0x1D4
    F32 roll;                           // 0x1D8
    F32 rollTarget;                     // 0x1DC
    F32 rollRate;                       // 0x1E0
    F32 distance;                       // 0x1E4
    Vec3f savedView;                    // 0x1E8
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
    virtual void AvatarState_v12();                                         // slot 12, 0x80165690
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x801651A4

    void On_80163C28() asm("AvatarRoamFlea__Cancel");
    void On_80163DAC() asm("AvatarRoamFlea__ThrowOrBite");
    void On_80163EFC() asm("AvatarRoamFlea__LetGo");
    void On_80163F9C() asm("AvatarRoamFlea__OnStick");
};
SIZE_CHECK(AvatarRoamFlea, 0x508);
OFFSET_CHECK(AvatarRoamFlea, anchor, 0x1A8);

// Free look through the scope.
class AvatarRoam_345088 : public AvatarRoamState {
public:
    FunctorA<AvatarRoam_345088> on_110; // 0x110
    FunctorB<AvatarRoam_345088> on_120; // 0x120
    GP(CActor) target;                  // 0x130, looked at first
    Vec3f direction;                    // 0x134
    F32 restPitch;                      // 0x140
    F32 restYaw;                        // 0x144
    F32 pitch;                          // 0x148
    F32 yaw;                            // 0x14C
    Vec3f eye;                          // 0x150
    F32 zoom;                           // 0x15C, 5 to 40
    F32 savedFov;                       // 0x160
    GP(void) overlay[4];                // 0x164, quads

    AvatarRoam_345088(CAvatar* avatar, AvatarModeRoam* mode); // 0x8000435C
    ~AvatarRoam_345088();                               // 0x80004404
    virtual void Begin();                                                   // slot 5, 0x80004438
    virtual void End();                                                     // slot 6, 0x80004A90
    virtual void Think();                                                   // slot 7, 0x80005014
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8000501C
    virtual void Step(F32 dt);                                              // slot 9, 0x80005020
    virtual void EndStep(F32 dt);                                           // slot 10, 0x80005024
    virtual void AfterSteps();                                              // slot 11, 0x80005018
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x80005028

    void On_80004BDC() asm("AvatarRoamTelescope__OnLeave");
    void On_80004C00() asm("AvatarRoamTelescope__OnStick");
};
SIZE_CHECK(AvatarRoam_345088, 0x174);

// Guardian form.
class AvatarRoamGuardian : public AvatarRoamState {
public:
    FunctorB<AvatarRoamGuardian> on_110; // 0x110
    FunctorA<AvatarRoamGuardian> on_120; // 0x120
    FunctorA<AvatarRoamGuardian> on_130; // 0x130
    FunctorA<AvatarRoamGuardian> on_140; // 0x140
    F32 unk_150;
    F32 unk_154;
    U8 footBones[2];                    // 0x158
    U8 handleBones[2];                  // 0x15A
    S32 unk_15C;
    S32 unk_160;
    S32 coolingDown;                    // 0x164
    F32 cooldown;                       // 0x168
    S32 armed;                          // 0x16C
    S32 unk_170;
    GP(char) unk_174;
    Vec3f unk_178;
    S32 savedCameraMode;                // 0x184
    F32 unk_188;
    S32 item;                           // 0x18C
    S32 loaded;                         // 0x190
    S32 count;                          // 0x194
    GP(char) light;                     // 0x198
    GP(char) unk_19C;

    AvatarRoamGuardian(CAvatar* avatar, AvatarModeRoam* mode); // 0x8017C568
    virtual void Init();                                                    // slot 0, 0x8017C644
    virtual void TuningChanged();                                           // slot 1, 0x8017C674
    virtual void Begin();                                                   // slot 5, 0x8017C7B4
    virtual void End();                                                     // slot 6, 0x8017CC58
    virtual void BeginStep(F32 dt);                                         // slot 8, 0x8017CA30
    virtual void EndStep(F32 dt);                                           // slot 10, 0x8017CAC8
    virtual void AfterSteps();                                              // slot 11, 0x8017CA84
    virtual void HandleEvent(int id, void* data, CActor* sender);           // slot 21, 0x8017CF48
    virtual int AvatarState_v24(int a, int b, int kind, int c, float d, float amount, U32* flags); // slot 24, 0x8017CFAC
    virtual int GetSaveSize();                                              // slot 25, 0x8017D508
    virtual int Save(void* data, int save);                                 // slot 26, 0x8017D510

    void On_8017CE34() asm("AvatarRoamGuardian__OnStick");
    void On_8017C678() asm("fn_8017C678");
    void On_8017C6D0() asm("fn_8017C6D0");
    void On_8017C720() asm("AvatarRoamGuardian__EndCatch");
};
SIZE_CHECK(AvatarRoamGuardian, 0x1A0);

// Index of the state that runs in the roam mode, the result of AvatarModeRoam__GetStateId (descriptive names).
enum AvatarRoamStateId {
    AVATAR_ROAM_STANDARD = 0,
    AVATAR_ROAM_SHEEP = 1,
    AVATAR_ROAM_CARRY = 2,                  // AvatarRoamBoomDust
    AVATAR_ROAM_WEB = 3,
    AVATAR_ROAM_TRAMPOLINE = 4,
    AVATAR_ROAM_GO_TO = 5,                  // AvatarRoam_36D4E0
    AVATAR_ROAM_WALL_SPLAT = 6,
    AVATAR_ROAM_SQUIRREL = 7,
    AVATAR_ROAM_BEAR = 8,
    AVATAR_ROAM_BOAR = 9,
    AVATAR_ROAM_FROG = 10,
    AVATAR_ROAM_TRANSFORM = 11,
    AVATAR_ROAM_CHICKEN = 12,
    AVATAR_ROAM_FLEA = 13,
    AVATAR_ROAM_LOOK = 14,                  // AvatarRoam_345088
    AVATAR_ROAM_GUARDIAN = 15
};

// Copy of the box of the avatar that is tested against the ground (descriptive name), vtable 0x8036C6F0.
class AvatarGroundVolume : public CollisionInterface {
public:
    GP(ObbShape) body;                      // 0x04, the box of the avatar
    OwnedObbShape box;                      // 0x08
    virtual void* CollisionInterface_v00(); // slot 0, 0x8013DBD0
};
SIZE_CHECK(AvatarGroundVolume, 0x60);

// Shape tree with that volume: remembers whether the last contact was with ground less than 35 degrees steep. The vtable
// is 0x8036C6C0.
class AvatarGroundProbe : public CollisionInterface {
public:
    S32 hit;                                // 0x04
    AvatarGroundVolume volume;              // 0x08

    AvatarGroundProbe(ObbShape* body);                      // 0x8013D680
    virtual void* CollisionInterface_v00();                 // slot 0, 0x8013D6F0
    virtual int CollisionInterface_v01(CollisionPair* pair); // slot 1, 0x8013D700
    virtual CollisionInterface* CollisionInterface_v03();   // slot 3, 0x8013D7D0
};
SIZE_CHECK(AvatarGroundProbe, 0x68);

// Mode 11, on foot, in all forms.
class AvatarModeRoam : public AvatarMode {
public:
    // Input handlers that several states put into their input maps.
    FunctorA<AvatarModeRoam> on_8;      // 0x8
    FunctorA<AvatarModeRoam> on_18;     // 0x18
    FunctorA<AvatarModeRoam> on_28;     // 0x28
    FunctorA<AvatarModeRoam> on_38;     // 0x38
    FunctorA<AvatarModeRoam> on_48;     // 0x48
    FunctorA<AvatarModeRoam> on_58;     // 0x58
    FunctorA<AvatarModeRoam> on_68;     // 0x68
    FunctorA<AvatarModeRoam> on_78;     // 0x78
    FunctorA<AvatarModeRoam> on_88;     // 0x88
    FunctorA<AvatarModeRoam> on_98;     // 0x98
    FunctorA<AvatarModeRoam> on_A8;     // 0xA8
    FunctorA<AvatarModeRoam> on_B8;     // 0xB8
    FunctorA<AvatarModeRoam> on_C8;     // 0xC8
    FunctorA<AvatarModeRoam> on_D8;     // 0xD8
    FunctorA<AvatarModeRoam> on_E8;     // 0xE8
    FunctorA<AvatarModeRoam> on_F8;     // 0xF8
    FunctorA<AvatarModeRoam> on_108;    // 0x108
    FunctorA<AvatarModeRoam> on_118;    // 0x118
    AvatarRoamTuning tuning;            // 0x128
    AvatarRoamStandard standard;        // 0x640
    AvatarRoamSheep sheep;              // 0x988
    AvatarRoamBoomDust carry;           // 0xAC8
    AvatarRoamWeb web;                  // 0xF9C
    AvatarRoamTrampoline trampoline;    // 0x10D4
    AvatarRoam_36D4E0 goTo;             // 0x1204
    AvatarRoamWallSplat wallSplat;      // 0x137C
    AvatarRoamTransform transform;      // 0x14D0
    AvatarRoamSquirrel squirrel;        // 0x1608
    AvatarRoamBear bear;                // 0x183C
    AvatarRoamBoar boar;                // 0x1A58
    AvatarRoamFrog frog;                // 0x1BE4
    AvatarRoamChicken chicken;          // 0x1DE4
    AvatarRoamFlea flea;                // 0x1FB8
    AvatarRoam_345088 look;             // 0x24C0
    AvatarRoamGuardian guardian;        // 0x2634
    F32 maxSlopeCos;                    // 0x27D4
    F32 slickSlopeCos;                  // 0x27D8
    S32 numSampleDirections;            // 0x27DC
    GP(Vec2f) sampleDirections;         // 0x27E0, unit vectors around the feet
    S32 yawMode;                        // 0x27E4
    F32 unk_27E8;
    F32 goalYaw;                        // 0x27EC
    F32 unk_27F0;
    S32 speedMode;                      // 0x27F4
    F32 goalSpeed;                      // 0x27F8
    F32 unk_27FC;
    F32 unk_2800;
    F32 unk_2804;
    S32 unk_2808;
    S32 airborne;                       // 0x280C
    S32 swinging;                       // 0x2810, a weapon
    F32 swingTime;                      // 0x2814
    S32 jumps;                          // 0x2818
    S32 unk_281C;
    S32 unk_2820;
    S32 onGround;                       // 0x2824
    GP(CActor) ground;                  // 0x2828, the actor stood on
    S32 surface;                        // 0x282C
    F32 unk_2830;
    Vec3f groundNormal;                 // 0x2834
    F32 groundHeight;                   // 0x2840
    Vec3f groundPos;                    // 0x2844
    S32 steep;                          // 0x2850
    F32 unk_2854;
    S32 wasOnGround;                    // 0x2858
    GP(CActor) oldGround;               // 0x285C
    S32 oldSurface;                     // 0x2860
    F32 unk_2864;
    Vec3f oldGroundPos;                 // 0x2868
    F32 unk_2874;
    Vec3f slideDirection;               // 0x2878
    Vec3f slideNormal;                  // 0x2884
    Vec3f unk_2890;
    Vec3f unk_289C;
    F32 unk_28A8;
    F32 unk_28AC;
    Vec3f push;                         // 0x28B0
    S32 unk_28BC;
    S32 unk_28C0;
    S32 unk_28C4;
    S32 unk_28C8;
    S32 unk_28CC;
    S32 unk_28D0;
    S32 unk_28D4;
    F32 unk_28D8;
    F32 unk_28DC;
    U8 toesLeftBone;                    // 0x28E0
    U8 toesRightBone;                   // 0x28E1
    char unk_28E2[0x2];
    F32 unk_28E4;
    F32 unk_28E8;
    F32 unk_28EC;
    AvatarGroundProbe probe;            // 0x28F0
    S32 unk_2958;
    F32 unk_295C;                       // 0x295C, gravity / MinMidAirDashDescentSpeed
    S32 unk_2960;
    S32 unk_2964;
    S32 unk_2968;
    S32 unk_296C;
    F32 unk_2970;
    S32 drainEffects[2];                // 0x2974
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
    virtual void AvatarMode_v04();                                          // slot 4, 0x801310C4
    virtual void AvatarMode_v05();                                          // slot 5, 0x80131240
    virtual int WantsControl();                                             // slot 6, 0x80131974
    virtual AvatarState* Begin();                                           // slot 7, 0x8013134C
    virtual void End();                                                     // slot 8, 0x8013182C
    virtual AvatarState* Continue();                                        // slot 9, 0x8013197C
    virtual void Update(F32 dt);                                            // slot 10, 0x80136664
    virtual void Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power); // slot 11, 0x80138210
    virtual int GetSaveSize();                                              // slot 12, 0x8013CD54
    virtual int Save(void* data, int save);                                 // slot 13, 0x8013CD90

    void On_8013070C() asm("AvatarModeRoam__UseDevice");
    void On_80130734() asm("AvatarModeRoam__StartStandard");
    void On_80130828() asm("fn_80130828");
    void On_80130854() asm("fn_80130854");
    void On_80130880() asm("AvatarModeRoam__StartUseShrine");
    void On_801308AC() asm("fn_801308AC");
    void On_801308D8() asm("fn_801308D8");
    void On_80130904() asm("fn_80130904");
    void On_80130930() asm("fn_80130930");
    void On_80130AAC() asm("fn_80130AAC");
    void On_80130740() asm("AvatarModeRoam__StartSheep");
    void On_8013079C() asm("AvatarModeRoam__StartCarry");
    void On_801307F8() asm("AvatarModeRoam__StartFlea");
    void On_80130B44() asm("AvatarModeRoam__UseAnimalTotem");
    void On_80130BBC() asm("fn_80130BBC");
    void On_80130BE4() asm("AvatarModeRoam__UseChooseAnimal");
    void On_80130C3C() asm("AvatarModeRoam__StartLook");
    void On_80130978() asm("AvatarModeRoam__SendUseEvent");
    void TrackFeet() asm("TrackFeet_801398A4");
    void GetProneOrientation() asm("GetProneOrientation");
    void GetWallOrientation() asm("GetWallOrientation");
    void OverrideZVel() asm("OverrideZVel_80139A34");
    void ComputeGroundHit() asm("AvatarModeRoam__ComputeGroundHit");
    void ComputeIsOnGround() asm("AvatarModeRoam__ComputeIsOnGround");
    void ComputeFloorHeight() asm("AvatarModeRoam__ComputeFloorHeight");
    void ComputeCeilingHeight() asm("AvatarModeRoam__ComputeCeilingHeight");
    void ComputeControl() asm("AvatarModeRoam__ComputeControl");
};
SIZE_CHECK(AvatarModeRoam, 0x2A7C);

// Counts the tricks of the snowboard rider and shows them (descriptive name).
struct AvatarTrickTracker {
    S32 state;
    GP(void) rail;                      // 0x4, the rail that is ridden, or the animation of the trick
    Vec3f angles;                       // 0x8
    Vec3f unk_14;
    GP(AvatarBoardState) owner;         // 0x20
    GP(void) combos;                    // 0x24, list, newest first
    F32 speed;                          // 0x28
    GP(TextItem) text;                  // 0x2C
    GP(TextItem) label;                 // 0x30
    F32 labelTime;                      // 0x34
    char unk_38[0x10];
    S32 enabled;                        // 0x48
    S32 unk_4C;
    S32 multiplier2Score;               // 0x50
    S32 multiplier3Score;               // 0x54
    S32 multiplier4Score;               // 0x58
    GP(void) combo;                     // 0x5C, the current one
    S32 nextKey;                        // 0x60
    S32 keys[32][2];                    // 0x64, ring of the last keys: id and state
    GP(void) holds;                     // 0x164, list
    F32 unk_168;
    F32 unk_16C;
    F32 unk_170;
    S32 total;                          // 0x174
    S32 record;                         // 0x178
    S32 feathers;                       // 0x17C
    GP(void) lanes;                     // 0x180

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
    F32 unk_934;
    F32 unk_938;
    S32 unk_93C;
    S32 unk_940;
    S32 unk_944;
    S32 unk_948;
    F32 unk_94C;
    F32 unk_950;
    S32 grounded;                       // 0x954
    S32 unk_958;
    S32 wasGrounded;                    // 0x95C
    S32 unk_960;
    S32 unk_964;
    S32 crash;                          // 0x968
    S32 unk_96C;
    S32 unk_970;
    S32 unk_974;
    S32 sounds[8];                      // 0x978, loops
    U32 slopeFlags;                     // 0x998, 1 leans across, 2 along the slope
    F32 steer;                          // 0x99C
    F32 lean;                           // 0x9A0
    F32 unk_9A4;
    F32 unk_9A8;
    F32 unk_9AC;
    F32 unk_9B0;
    F32 unk_9B4;
    F32 unk_9B8;
    F32 unk_9BC;
    F32 unk_9C0;
    F32 gravity;                        // 0x9C4
    F32 slope;                          // 0x9C8
    F32 baseSpeed;                      // 0x9CC
    F32 pitch;                          // 0x9D0, degrees
    F32 roll;                           // 0x9D4, degrees
    F32 turn;                           // 0x9D8
    F32 unk_9DC;
    F32 unk_9E0;
    F32 friction;                       // 0x9E4
    F32 maxSpeed;                       // 0x9E8
    F32 railTime;                       // 0x9EC
    F32 railPosition;                   // 0x9F0
    F32 slopePitch;                     // 0x9F4, degrees
    F32 slopeRoll;                      // 0x9F8, degrees
    F32 unk_9FC;
    F32 airTime;                        // 0xA00
    S32 unk_A04;
    S32 flipped;                        // 0xA08
    F32 unk_A0C;
    F32 unk_A10;
    S32 boosting;                       // 0xA14
    F32 boostTime;                      // 0xA18, seconds left
    F32 unk_A1C;
    F32 unk_A20;
    F32 unk_A24;
    F32 adrenaline;                     // 0xA28
    F32 unk_A2C;
    S32 adrenalineMaxScore;             // 0xA30
    F32 adrenalineDrainPerSecond;       // 0xA34
    F32 driftSpeed;                     // 0xA38
    S32 unk_A3C;
    S32 featherMultiplier2;             // 0xA40
    S32 featherMultiplier3;             // 0xA44
    S32 featherMultiplier4;             // 0xA48
    S32 lives;                          // 0xA4C
    F32 turboSpeedMultiplier;           // 0xA50
    F32 maxLean;                        // 0xA54
    F32 bodyLean;                       // 0xA58
    AvatarTrickTracker tracker;         // 0xA5C
    Vec3f acceleration;                 // 0xBE0
    Vec3f velocity;                     // 0xBEC, side, up, forward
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
    virtual void AvatarState_v03();                                         // slot 3, 0x8016C19C
    virtual void AvatarState_v04();                                         // slot 4, 0x8016C2B4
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
    virtual void AvatarBoardState_v28();                                    // slot 28, 0x8016B6F4
    virtual void AvatarBoardState_v29();                                    // slot 29, 0x8016BF30
    virtual void AvatarBoardState_v30();                                    // slot 30, 0x8016BF34
    virtual void AvatarBoardState_v31();                                    // slot 31, 0x8017697C

    void On_801772D8() asm("AvatarBoardState__OnStick");
    void On_801774A8() asm("AvatarBoardState__OnJumpButton");
    void On_801775EC() asm("fn_801775EC");
    void On_801775F0() asm("fn_801775F0");
    void On_801775F4() asm("fn_801775F4");
    void BoardWallSplatFreeze() asm("BoardWallSplatFreeze");
    void BoardWallSplatRepel() asm("BoardWallSplatRepel");
    void GetBoardProneOrientation() asm("GetBoardProneOrientation");
    void GetBoardWallOrientation() asm("GetBoardWallOrientation");
};
SIZE_CHECK(AvatarBoardState, 0xD04);
OFFSET_CHECK(AvatarBoardState, groundPoints, 0xC4C);

// Mode 3, on the snowboard.
class AvatarModeBoard : public AvatarMode {
public:
    AvatarBoardState board;             // 0x8
    S32 unk_D0C;
    GP(AvatarState) state;              // 0xD10
    GP(AvatarState) next;               // 0xD14

    AvatarModeBoard(CAvatar* avatar);                   // 0x8016B2F4
    virtual void Init();                                                    // slot 0, 0x80177A78
    virtual void TuningChanged();                                           // slot 1, 0x80182C44
    virtual int AcceptsStart(Vec3f* pos, float heading);                    // slot 2, 0x80177A38
    virtual void Place(Vec3f* pos, float heading);                          // slot 3, 0x8017798C
    virtual void AvatarMode_v04();                                          // slot 4, 0x801779C8
    virtual void AvatarMode_v05();                                          // slot 5, 0x80177A00
    virtual int WantsControl();                                             // slot 6, 0x8017789C
    virtual AvatarState* Begin();                                           // slot 7, 0x801778DC
    virtual void End();                                                     // slot 8, 0x80177934
    virtual AvatarState* Continue();                                        // slot 9, 0x80182C48
    virtual int GetSaveSize();                                              // slot 12, 0x80177A9C
    virtual int Save(void* data, int save);                                 // slot 13, 0x80177AD0
};
SIZE_CHECK(AvatarModeBoard, 0xD18);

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
