#ifndef GAME_DEVICES_H
#define GAME_DEVICES_H
// What a level is furnished with: seesaws, trampolines, ropes, bridges, triggers, plants, and the things to ride.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/array.h"
#include "game/avatar_modes.h"
#include "game/chain.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/floating_body.h"
#include "game/model.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/sound.h"
#include "game/vehicle.h"
#include "game/weapons.h"

#define kNoSetting 3.39e38f         // what Attr__ReadFloat returns for a missing value

// Event to the avatars: the rider gets out, and the thing it rides goes back to its start.
enum { EVENT_DISMOUNT = 0x02C };

class CAvatar;
class Path;
struct BreakPiece;
struct Emitter;
class InputDevice;
struct ControllerMap;
class SfxPlayer;
struct SwooshGenerator;

// CDevice::kind, named after the table of device names.
enum DeviceKind {
    DEVICE_NONE = 0,
    DEVICE_SHRINE = 1,
    DEVICE_HEALTH_SHRINE = 2,
    DEVICE_WARP_SHRINE = 3,
    DEVICE_ANIMAL_TOTEM = 4,
    DEVICE_ALCHEMY_SHRINE = 5,
    DEVICE_CHOOSE_ANIMAL = 6,
    DEVICE_TELESCOPE = 7
};

struct DeviceName {
    GP(char) name;
    S32 kind;                       // DeviceKind
};
SIZE_CHECK(DeviceName, 0x8);

struct DeviceType {
    S32 kind;                       // DeviceKind
    U32 flags;                      // 4: hovers and turns
};
SIZE_CHECK(DeviceType, 0x8);

// Shrines, totems and other fixed devices. The type name is original, the C by analogy; settings: device_info.
class CDevice : public CFloater {
public:
    S32 kind;                       // 0x4EC, DeviceKind
    S32 id;                         // 0x4F0, a bit from the setting device_ID; for a totem a number from 9 to 12
    GP(const DeviceType) deviceType;// 0x4F4
    S32 extraInfo;                  // 0x4F8, setting; a totem stays locked while enemies of this group live
    char linkedInstance[32];        // 0x4FC, setting of a telescope
    Vec3f home;                     // 0x51C, a hovering device
    F32 hoverTime;                  // 0x528
    F32 spinTimeLeft;               // 0x52C
    F32 spinSpeed;                  // 0x530
    S32 used;                       // 0x534
    S32 unk_538;
    S32 enemiesLeft;                // 0x53C
    S32 needsSaveValue;             // 0x540, a totem of some levels waits for saveValueName
    char saveValueName[32];         // 0x544, "<level directory>TotemsActivated"
    U32 emitter;                    // 0x564, id of an Emitter
    char unk_568[0x30];

    CDevice();                                                          // 0x80086B0C
    virtual const char* GetTypeName();                                  // slot 4, 0x8008737C
    virtual ~CDevice();                                                 // slot 6, 0x80086B80
    virtual void Actor_v14();                                           // slot 14, 0x8008711C
    virtual int Actor_v22();                                            // slot 22, 0x80087390
    virtual int Actor_v23(void* record, int save);                      // slot 23, 0x800873CC
    virtual int Simple_v45();                                           // slot 45, 0x80086BD4
    virtual void Simple_v46();                                          // slot 46, 0x80086EB4
};
SIZE_CHECK(CDevice, 0x598);
OFFSET_CHECK(CDevice, home, 0x51C);
OFFSET_CHECK(CDevice, saveValueName, 0x544);
OFFSET_CHECK(CDevice, emitter, 0x564);

// A seesaw that tilts under the weight of its riders. Original name; settings: teeter_info.
class CTeeter : public CFloater {
public:
    S32 seesaw;                     // 0x4EC, tilts about one axis only
    F32 unk_4F0;
    F32 mass;                       // 0x4F4, moment of inertia of the empty board
    F32 minXAngle;                  // 0x4F8, radians
    F32 maxXAngle;                  // 0x4FC
    F32 minZAngle;                  // 0x500
    F32 maxZAngle;                  // 0x504
    F32 initXAngle;                 // 0x508
    F32 maxRotationSpeed;           // 0x50C
    F32 lastHeading;                // 0x510, heading that the plane was made for
    Vec3f normal;                   // 0x514, plane through the axis: the distance to it is the lever of a rider
    F32 offset;                     // 0x520
    GP(CActor) riders[5];           // 0x524
    S32 riderCount;                 // 0x538
    F32 torqueX;                    // 0x53C
    F32 lastSpeedX;                 // 0x540
    F32 torqueZ;                    // 0x544
    F32 lastSpeedZ;                 // 0x548
    U32 creakTime;                  // 0x54C, milliseconds
    S32 swinging;                   // 0x550, the next stop thumps
    Vec3f lastAngles;               // 0x554
    S32 tiltSent;                   // 0x560, message 0x20138 went out

    CTeeter();                                                          // 0x800A5E60
    virtual const char* GetTypeName();                                  // slot 4, 0x800A7054
    virtual ~CTeeter();                                                 // slot 6, 0x80184200
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x800A621C
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x800A6748
    virtual int Simple_v45();                                           // slot 45, 0x800A5EC8
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800A63DC
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800A6678
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800A7060
};
SIZE_CHECK(CTeeter, 0x564);
OFFSET_CHECK(CTeeter, normal, 0x514);
OFFSET_CHECK(CTeeter, riders, 0x524);
OFFSET_CHECK(CTeeter, lastAngles, 0x554);

// Tuning values of a trampoline (original names, but the angular frequency and the rates).
struct TrampolineTuning {
    F32 EmptyMass;
    F32 DefaultRiderMass;           // 0x04
    F32 RestPosition;               // 0x08
    F32 Frequency;                  // 0x0C, per second
    F32 angularFrequency;           // 0x10, 2 pi times frequency
    F32 DecayTimeConstant;          // 0x14
    F32 decayRate;                  // 0x18, 1 / DecayTimeConstant
    F32 GrowTimeConstant;           // 0x1C
    F32 growRate;                   // 0x20
    F32 AsymptoteSpeed;             // 0x24
    F32 MaxSpeed;                   // 0x28
};
SIZE_CHECK(TrampolineTuning, 0x2C);

// Where a trampoline throws its riders (original names).
struct TrampolineTarget {
    S32 HasTarget;
    Vec3f Target;                   // 0x04
    F32 MinHeight;                  // 0x10
    F32 MaxSpeed;                   // 0x14, horizontal
    F32 MaxMiss;                    // 0x18
};
SIZE_CHECK(TrampolineTarget, 0x1C);

struct TrampolineRider {
    GP(CActor) actor;
    F32 mass;
};
struct TrampolineRiders {
    TrampolineRider rider[3];
};
SIZE_CHECK(TrampolineRiders, 0x18);

// Phase of the oscillation, see CTrampoline__Move.
enum TrampolineMode {
    kTrampolineDriven = 0,          // grows towards the asymptote speed
    kTrampolineFree = 1,
    kTrampolineDamped = 2
};

// A platform on a spring. The type name is original, the C by analogy; settings: trampoline_info.
class CTrampoline : public CSimple {
public:
    GP(TrampolineTuning) tuning;    // 0x40C
    GP(TrampolineTarget) target;    // 0x410
    S32 movingPlatform;             // 0x414, its model follows the spring
    Vec3f axis;                     // 0x418, of the spring, in the frame of the platform
    Vec3f anchor;                   // 0x424
    Mtx33 frame;                    // 0x430
    S32 empty;                      // 0x454
    F32 mass;                       // 0x458, with the riders
    F32 jumpScale;                  // 0x45C, factor of the two speeds of the tuning, cleared after the step
    F32 extension;                  // 0x460, along the axis
    F32 extensionSpeed;             // 0x464
    F32 impactSpeed;                // 0x468, when the extension came back to 0
    Vec3f worldAnchor;              // 0x46C
    Mtx33 worldFrame;               // 0x478
    Vec3f worldVelocity;            // 0x49C
    S32 mode;                       // 0x4A8, TrampolineMode
    F32 speedLimitSq;               // 0x4AC
    F32 asymptoteSpeed;             // 0x4B0
    F32 decayingPart;               // 0x4B4, the three terms of the driven oscillation
    F32 sinePart;                   // 0x4B8
    F32 cosinePart;                 // 0x4BC
    TrampolineRiders lastRiders;    // 0x4C0
    TrampolineRiders riders;        // 0x4D8
    S32 ridersChanged;              // 0x4F0, recompute the mass after the step
    F32 startExtension;             // 0x4F4, at the start of the step
    F32 startExtensionSpeed;        // 0x4F8
    char unk_4FC[4];

    CTrampoline();                                                      // 0x800A70F8
    virtual void StageEntity_v03(Contact* contact);                     // slot 3, 0x800A9800
    virtual const char* GetTypeName();                                  // slot 4, 0x800A98C8
    virtual void StageEntity_v05(char* text);                           // slot 5, 0x800A98D4
    virtual ~CTrampoline();                                             // slot 6, 0x80183E6C
    virtual void Actor_v16();                                           // slot 16, 0x800A94DC
    virtual void Actor_v21();                                           // slot 21, 0x800A9514
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x800A8A48
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x800A8C2C
    virtual void Protagonist_v27(F32 dt);                               // slot 27, 0x800A94A4
    virtual int Simple_v45();                                           // slot 45, 0x800A7154
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800A7F48
    virtual void Simple_v48(CActor* who, F32 mass);                     // slot 48, 0x800A7F84
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800A833C
    virtual Vec3f ActorInterface_v06(const Vec3f& point);               // ActorInterface slot 6, 0x80183EB4
    virtual Vec3f ActorInterface_v07(const Vec3f& point);               // ActorInterface slot 7, 0x80183F5C
    virtual Vec3f ActorInterface_v08(const Vec3f& point);               // ActorInterface slot 8, 0x801840DC
    virtual Vec3f ActorInterface_v09(const Vec3f& dir);                 // ActorInterface slot 9, 0x80184004
    virtual Vec3f ActorInterface_v10(const Vec3f& dir);                 // ActorInterface slot 10, 0x80184070
};
SIZE_CHECK(CTrampoline, 0x500);
OFFSET_CHECK(CTrampoline, frame, 0x430);
OFFSET_CHECK(CTrampoline, worldFrame, 0x478);
OFFSET_CHECK(CTrampoline, riders, 0x4D8);

// TriggerType::flags and CTriggerBox::flags.
enum TriggerFlags {
    kTriggerOnce = 0x1,
    kTriggerRemove = 0x2,           // removed after it fired
    kTriggerSteppedOn = 0x4,        // only by a contact from above
    kTriggerSendToAll = 0x8,        // how the events are sent
    kTriggerSend = 0x10,
    kTriggerSendToToucher = 0x20,
    kTriggerVolumetric = 0x40,      // watches the volume and knows when it is left
    kTriggerAvatar = 0x80,          // fired by avatars
    kTriggerEnvActor = 0x100,       // fired by other actors
    kTriggerStartsDisabled = 0x400,
    kTriggerListens = 0x800,
    kTriggerInsideBox = 0x1000,     // the position in the box counts, not the shape
    kTriggerBehindPath = 0x2000,
    kTriggerMissile = 0x4000,       // fired by missiles
    kTriggerNoContacts = 0x8000,    // collides with none of those that may fire it
    kTriggerAlwaysAwake = 0x10000,
    kTriggerWatchesActors = 0x20000,// keeps the list of the actors inside
    kTriggerWatchesPlayers = 0x40000,   // with more than one player: kTriggerWatchesActors
    kTriggerPressurePlate = 0x80000
};

// TriggerType::kind
enum TriggerKind {
    kTriggerKindVolume = 0,
    kTriggerKindPlate = 1,
    kTriggerKindCheckPoint = 2,
    kTriggerKindParticle = 3
};

// Row of the trigger table.
struct TriggerType {
    GP(char) name;
    S32 kind;                       // 0x04, TriggerKind
    U32 flags;                      // 0x08, TriggerFlags
    S32 actorType;                  // 0x0C, the actor type that fires it, -1: any
    S32 eventData;                  // 0x10, the data of the events is its address; -1: the actor that fired it instead
    S32 enterEvent;                 // 0x14
    S32 leaveEvent;                 // 0x18
    S32 surface;                    // 0x1C, index of a surface name, -1: none
};
SIZE_CHECK(TriggerType, 0x20);

// A trigger with a shape. Name from the debug print of the class sizes; settings: trigger_info.
class CTriggerBox : public CFloater {
public:
    S32 typeIndex;                  // 0x4EC, row of the trigger table
    F32 delay;                      // 0x4F0, until the event is sent
    GP(CActor) toucher;             // 0x4F4
    Vec3f cameraLocation;           // 0x4F8
    Vec3f cameraFocus;              // 0x504
    F32 cameraTime;                 // 0x510, setting trigger_camera_time
    F32 cameraTimeLeft;             // 0x514
    S32 savedCameraMode;            // 0x518
    GP(Path) splinePath;            // 0x51C, setting spline_path
    S32 enabled;                    // 0x520
    S32 fired;                      // 0x524
    S32 hasCamera;                  // 0x528
    S32 occupied;                   // 0x52C
    S32 touchedNow;                 // 0x530, in this frame
    S32 protagonistsOn;             // 0x534, those that stand on it
    U32 flags;                      // 0x538, TriggerFlags
    S32 checkpointOnce;             // 0x53C, setting Checkpoint_Trigger_Once
    GP(GP(CActor)) actorsInside;    // 0x540, up to 16, a null pointer ends the list
    S32 eventData;                  // 0x544, replaces that of the type when it is not 0

    CTriggerBox();                                                      // 0x800A98D8
    virtual const char* GetTypeName();                                  // slot 4, 0x800ABF00
    virtual ~CTriggerBox();                                             // slot 6, 0x800A9960
    virtual void Actor_v14();                                           // slot 14, 0x800ABA04
    virtual void Actor_v19(const F32* rect);                            // slot 19, 0x800AB954
    virtual int Actor_v22();                                            // slot 22, 0x800ABF14
    virtual int Actor_v23(void* record, int save);                      // slot 23, 0x800ABF50
    virtual int Protagonist_v30(CActor* other, Contact* contact, U32* mine, U32* theirs);   // slot 30, 0x800ABC88
    virtual void Protagonist_v33(CActor* other, Contact* contact);      // slot 33, 0x800ABCE4
    virtual int Simple_v45();                                           // slot 45, 0x800A99D8
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800AB680
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800AB7AC
    virtual void Simple_v50();                                          // slot 50, 0x800AB8D4
    virtual int Simple_v55();                                           // slot 55, 0x800ABD6C
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800ABDC8
};
SIZE_CHECK(CTriggerBox, 0x548);
OFFSET_CHECK(CTriggerBox, cameraTime, 0x510);
OFFSET_CHECK(CTriggerBox, enabled, 0x520);
OFFSET_CHECK(CTriggerBox, flags, 0x538);
OFFSET_CHECK(CTriggerBox, actorsInside, 0x540);

// CVolTrigger::action, named after the table of the setting triggeraction.
enum VolTriggerAction {
    VOLTRIGGER_UPDRAFT = 1,
    VOLTRIGGER_WATER_GEYSER = 2,
    VOLTRIGGER_NOTIFY_SCRIPT = 10,
    VOLTRIGGER_NOTIFY_LEVEL = 11
};

struct VolTriggerActionName {
    GP(char) name;
    S32 action;                     // VolTriggerAction
};
SIZE_CHECK(VolTriggerActionName, 0x8);

enum GeyserPhase {
    kGeyserBottom = 0,
    kGeyserRising = 1,
    kGeyserTop = 2,
    kGeyserSinking = 3
};

// A volume that acts on the avatar inside: an updraft, a geyser or a message. Name from the debug print of the class
// sizes; settings: voltrigger_info.
class CVolTrigger : public CSimple {
public:
    char unk_40C[4];
    S32 triggerType;                // 0x410: 0 "AABB", 3 "Path", -1 neither
    S32 action;                     // 0x414, VolTriggerAction
    S32 entered;                    // 0x418
    S32 enabled;                    // 0x41C
    U32 bottomEmitter;              // 0x420, id of an Emitter
    U32 topEmitter;                 // 0x424, id of an Emitter
    GP(SwooshGenerator) swooshes;   // 0x428
    Vec3f topPosition;              // 0x42C
    Vec3f bottomPosition;           // 0x438
    F32 bottomOffset;               // 0x444, negative when the box is lower than the effect
    S32 sound;                      // 0x448, handle
    F32 radiusSq;                   // 0x44C
    F32 maxUpdraft;                 // 0x450, updraft
    F32 updraftRate;                // 0x454, maxUpdraft by the setting falloff
    F32 triggerDelay;               // 0x458, geyser
    F32 riseSpeed;                  // 0x45C
    F32 maxRiseSpeed;               // 0x460
    F32 acceleration;               // 0x464
    F32 activeTime;                 // 0x468
    F32 riseHeight;                 // 0x46C
    F32 topHeight;                  // 0x470
    F32 phaseTime;                  // 0x474
    S32 phase;                      // 0x478, GeyserPhase
    S32 id;                         // 0x47C, sent with the message to the level
    S32 avatarIndex;                // 0x480, the avatar inside, -1: none

    CVolTrigger();                                                      // 0x800AC0BC
    virtual const char* GetTypeName();                                  // slot 4, 0x800AD724
    virtual ~CVolTrigger();                                             // slot 6, 0x800AC118
    virtual void Actor_v12();                                           // slot 12, 0x80183288
    virtual void Actor_v14();                                           // slot 14, 0x800AC568
    virtual void Actor_v19(const F32* rect);                            // slot 19, 0x800AC4AC
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x800AC714
    virtual int Simple_v45();                                           // slot 45, 0x800AC1AC
    virtual int Simple_v55();                                           // slot 55, 0x80183294
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800AD5F4
};
SIZE_CHECK(CVolTrigger, 0x484);
OFFSET_CHECK(CVolTrigger, action, 0x414);
OFFSET_CHECK(CVolTrigger, topPosition, 0x42C);
OFFSET_CHECK(CVolTrigger, maxUpdraft, 0x450);
OFFSET_CHECK(CVolTrigger, topHeight, 0x470);

// A cable to slide along. The type name is original, the C by analogy; settings: zipline_info.
class CZipline : public CSimple {
public:
    S32 pitch;                      // 0x40C, string of the guitar chord it plays, -1: none
    ZiplineChain chain;             // 0x410
    Mtx33 boxRotation;              // 0x4E0
    U32 level : 1;                  // 0x504, both ends are at the same height
    U32 unk_504 : 31;

    CZipline();                                                         // 0x800AD730
    virtual const char* GetTypeName();                                  // slot 4, 0x800B1620
    virtual ~CZipline();                                                // slot 6, 0x80183DF8
    virtual void Actor_v12();                                           // slot 12, 0x80183E60
    virtual void Actor_v14();                                           // slot 14, 0x800AE5F8
    virtual void Actor_v16();                                           // slot 16, 0x800AE840
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x800AE7B0
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x800AE7E0
    virtual void Protagonist_v27(F32 dt);                               // slot 27, 0x800AE810
    virtual int Simple_v45();                                           // slot 45, 0x800AD794
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800AE88C
};
SIZE_CHECK(CZipline, 0x508);
OFFSET_CHECK(CZipline, chain, 0x410);
OFFSET_CHECK(CZipline, boxRotation, 0x4E0);

// CRope::attachFlags
enum RopeAttachFlags {
    kRopeAttached = 0x1,            // hangs on a second point
    kRopeTimedReset = 0x2,
    kRopeLeaveSceneReset = 0x4,
    kRopeSendEvent = 0x8,           // setting attach_event
    kRopeAllowRelease = 0x10
};

// CRope::attachState
enum RopeAttachState {
    kRopeFixed = 0,                 // the node stays at the attach point
    kRopeHeld = 1,                  // it follows heldPosition
    kRopeReleased = 2,
    kRopeWaitLeaveScene = 3,        // fixed again when the rope is out of sight
    kRopeWaitTime = 4               // fixed again after resetTime
};

// CRope::motion
enum RopeMotion {
    kRopeMoving = 0,
    kRopeSwinging = 1,              // by itself, setting rope_autoSwinger
    kRopeSettling = 2,
    kRopeResting = 3                // not simulated
};

// A rope to climb and swing on. The type name is original, the C by analogy; settings: rope_info.
class CRope : public CSimple {
public:
    RopeChain chain;                // 0x40C
    Colliders hits;                 // 0x588, shapes that touched the rope
    GP(CollisionShape) hitItems[20];// 0x598, storage of hits
    S32 attachFlags;                // 0x5E8, RopeAttachFlags
    S32 attachState;                // 0x5EC, RopeAttachState
    S32 attachNode;                 // 0x5F0, setting attach_node
    GP(Vec3f) attachPositions;      // 0x5F4, of all nodes while the rope is attached
    GP(Vec3f) heldPosition;         // 0x5F8
    S32 attachEvent;                // 0x5FC, event id
    F32 resetTime;                  // 0x600
    F32 resetTimeLeft;              // 0x604
    S32 slippery;                   // 0x608
    S32 pump;                       // 0x60C
    S32 grabable;                   // 0x610, an avatar may pull it in; argument of Rope__SetGrabable
    S32 hasSwingTarget;             // 0x614, setting rope_target
    F32 targetHeading;              // 0x618, direction of the swing
    S32 autoSwinger;                // 0x61C
    F32 swingSide;                  // 0x620, 1 or -1
    F32 swingTime;                  // 0x624, since the last push
    S32 swingStart;                 // 0x628, push in the next update
    F32 autoSwingStrength;          // 0x62C
    S32 motion;                     // 0x630, RopeMotion
    F32 settleTime;                 // 0x634, when it began to settle
    GP(Path) unk_638;               // the destructor deletes it; most likely a path
    S32 unk_63C;                    // not zero: the box is drawn
    S32 unk_640;
    S32 unk_644;

    CRope();                                                            // 0x801FF9B0
    virtual const char* GetTypeName();                                  // slot 4, 0x80201C78
    virtual void StageEntity_v05(char* text);                           // slot 5, 0x80201C84
    virtual ~CRope();                                                   // slot 6, 0x801FFA54
    virtual void Actor_v12();                                           // slot 12, 0x80201848
    virtual void Actor_v14();                                           // slot 14, 0x80200F6C
    virtual void Actor_v16();                                           // slot 16, 0x80201804
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x80201694
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x802016C4
    virtual void Protagonist_v27(F32 dt);                               // slot 27, 0x80201770
    virtual void Protagonist_v33(CActor* other, Contact* contact);      // slot 33, 0x80201914
    virtual int Simple_v45();                                           // slot 45, 0x801FFAF4
    virtual int Simple_v55();                                           // slot 55, 0x8020C468
};
SIZE_CHECK(CRope, 0x648);
OFFSET_CHECK(CRope, hits, 0x588);
OFFSET_CHECK(CRope, attachFlags, 0x5E8);
OFFSET_CHECK(CRope, resetTime, 0x600);
OFFSET_CHECK(CRope, motion, 0x630);

// The four points of a cubic Bezier curve between the two ends of a suspension bridge (compare BezierCurve).
struct HangingCurve {
    Vec3f nearEnd;
    Vec3f nearInner;                // 0x0C
    Vec3f farInner;                 // 0x18
    Vec3f farEnd;                   // 0x24
};
SIZE_CHECK(HangingCurve, 0x30);

// One side of a suspension bridge: a curve whose inner points hang on the ends. The pairs of values belong to the
// near and the far end: angle and length of the arm from the end to its inner point.
struct BridgeCable {
    HangingCurve curve;
    F32 restAngle[2];               // 0x30
    F32 restLength[2];              // 0x38
    F32 angle[2];                   // 0x40
    F32 angleSpeed[2];              // 0x48
    F32 length[2];                  // 0x50
    F32 lengthSpeed[2];             // 0x58
    F32 goalAngle[2];               // 0x60
    F32 goalLength[2];              // 0x68
    F32 lastAngle[2];               // 0x70
    F32 lastAngleSpeed[2];          // 0x78
    F32 lastLength[2];              // 0x80
    F32 lastLengthSpeed[2];         // 0x88
};
SIZE_CHECK(BridgeCable, 0x90);
OFFSET_CHECK(BridgeCable, goalAngle, 0x60);

// Rest pose of a bridge model, shared by all bridges with the same number of boards.
struct BridgeModelInfo {
    S32 ready;
    U8 boardBones[16];              // 0x004
    Mtx44 boardMatrices[15];        // 0x014
    Vec3f boardPositions[15];       // 0x3D4
    Vec3f railOffsets[2][16];       // 0x488, from the deck to each rail at the posts
};
SIZE_CHECK(BridgeModelInfo, 0x608);
OFFSET_CHECK(BridgeModelInfo, railOffsets, 0x488);

// CSuspensionBridge::flags as a word
enum BridgeFlags {
    kBridgeMoving = 0x80000000,
    kBridgeWindy = 0x40000000,
    kBridgeLoadOnLeft = 0x20000000
};

// A hanging bridge. The type name is original, the C by analogy; settings: suspension_bridge_info.
class CSuspensionBridge : public CSimple {
public:
    F32 loadPosition;               // 0x40C, 0 to 1 along the bridge
    GP(CActor) user;                // 0x410, the avatar on it
    GP(CActor) lastUser;            // 0x414, stepped off while it still moves
    Vec3f start;                    // 0x418
    Vec3f end;                      // 0x424
    Vec3f side;                     // 0x430
    F32 heading;                    // 0x43C
    S32 boardCount;                 // 0x440, 10 or 15
    F32 length;                     // 0x444
    BridgeCable cables[2];          // 0x448
    F32 sway;                       // 0x568
    F32 swaySpeed;                  // 0x56C
    F32 lastSway;                   // 0x570
    F32 lastSwaySpeed;              // 0x574
    S32 modelIndex;                 // 0x578
    GP(BridgeModelInfo) modelInfo;  // 0x57C
    F32 sagAngle;                   // 0x580, degrees, from the setting sag
    F32 sag;                        // 0x584
    GP(BoneChain) rails[2];         // 0x588, made of the bones "railb1".. and "raila1"..
    S32 postCount;                  // 0x590
    Bone userBone;                  // 0x594, stands for the board under the user
    BoneDef userBoneDef;            // 0x674
    F32 windScale;                  // 0x764, 0: no wind
    union {
        U32 flags;                  // 0x768, BridgeFlags
        struct {
            U32 moving : 1;
            U32 windy : 1;
            U32 loadOnLeft : 1;     // the load is on the side that side points away from
            U32 unk_768 : 29;
        };
    };

    CSuspensionBridge();                                                // 0x800A1D18
    virtual const char* GetTypeName();                                  // slot 4, 0x800A5E54
    virtual ~CSuspensionBridge();                                       // slot 6, 0x800A1DE4
    virtual void Actor_v14();                                           // slot 14, 0x800A5484
    virtual void Actor_v16();                                           // slot 16, 0x800A5B50
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x800A5528
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x800A55DC
    virtual void Protagonist_v27(F32 dt);                               // slot 27, 0x800A57CC
    virtual int Simple_v45();                                           // slot 45, 0x800A1EB0
    virtual void Simple_v46();                                          // slot 46, 0x800A29D0
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800A52F0
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800A53F4
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800A5B9C
};
SIZE_CHECK(CSuspensionBridge, 0x76C);
OFFSET_CHECK(CSuspensionBridge, cables, 0x448);
OFFSET_CHECK(CSuspensionBridge, modelInfo, 0x57C);
OFFSET_CHECK(CSuspensionBridge, userBone, 0x594);
OFFSET_CHECK(CSuspensionBridge, windScale, 0x764);

// A disc that tips under its riders. Descriptive name; adds no data to a floater.
class CTippyDisc : public CFloater {
public:
    CTippyDisc();                                                       // 0x800E1A5C
    virtual ~CTippyDisc();                                              // slot 6, 0x800E1ABC
    virtual int ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part); // ActorInterface slot 11, 0x800E1B10
};
SIZE_CHECK(CTippyDisc, 0x4EC);

// Tuning values with a second copy behind each: PlantParams__ApplyParameters compares the two to find a change.
struct PlantFloat {
    F32 value;
    F32 last;
};
struct PlantInt {
    S32 value;
    S32 last;
};
struct PlantVec {
    Vec3f value;
    Vec3f last;
};

class CPlant;
struct PlantUser {
    GP(CPlant) plant;
    GP(PlantUser) prev;             // 0x04, never set
    GP(PlantUser) next;             // 0x08
};
SIZE_CHECK(PlantUser, 0xC);

// How the plants of one model swing. Member names from the settings file.
struct PlantParams {
    GP(PlantParams) prev;           // never set
    GP(PlantParams) next;           // 0x04
    GP(PlantUser) users;            // 0x08
    char name[12];                  // 0x0C, from the model name
    S32 userCount;                  // 0x18
    PlantFloat iterationRate;       // 0x1C
    PlantFloat globalDamping;       // 0x24
    PlantInt freeSwinging;          // 0x2C
    PlantFloat baseMass;            // 0x34, the values of the first and of the last link of a chain
    PlantFloat tipMass;             // 0x3C
    PlantFloat baseNatFreq;         // 0x44
    PlantFloat tipNatFreq;          // 0x4C
    PlantFloat baseDampFact;        // 0x54
    PlantFloat tipDampFact;         // 0x5C
    PlantFloat baseDragCoeff;       // 0x64
    PlantFloat tipDragCoeff;        // 0x6C
    PlantInt boxActive;             // 0x74
    PlantInt boxDisplay;            // 0x7C
    PlantVec boxLocation;           // 0x84
    PlantVec boxRotation;           // 0x9C
    PlantVec boxExtent;             // 0xB4
    PlantFloat obbInflateTime;      // 0xCC
    PlantFloat constraintScale;     // 0xD4
    char touchedSound[16];          // 0xDC
};
SIZE_CHECK(PlantParams, 0xEC);
OFFSET_CHECK(PlantParams, boxLocation, 0x84);
OFFSET_CHECK(PlantParams, touchedSound, 0xDC);

// A plant whose leaves swing when something passes. Name from the debug print of the class sizes.
class CPlant : public CSimple {
public:
    GP(PlantParams) params;         // 0x40C
    Mtx33 trunkRotation;            // 0x410
    GP(Bone) trunk;                 // 0x434, the bone "Trunk", or the root of the first chain
    S32 hidden;                     // 0x438
    F32 plantScale;                 // 0x43C
    S32 outOfSight;                 // 0x440, the box inflates again when it is back
    F32 inflateTimeLeft;            // 0x444
    GP(CActor) toucher;             // 0x448
    F32 soundDelay;                 // 0x44C
    S32 showTrunkBox;               // 0x450, debug display
    S32 feathersDone;               // 0x454, for the present touch
    S32 settling;                   // 0x458, first update after the setup

    CPlant();                                                           // 0x8009C584
    virtual void StageEntity_v03(Contact* contact);                     // slot 3, 0x8009F958
    virtual const char* GetTypeName();                                  // slot 4, 0x8009FB94
    virtual void StageEntity_v05(char* text);                           // slot 5, 0x8009FBA0
    virtual ~CPlant();                                                  // slot 6, 0x8009C5F0
    virtual void Actor_v12();                                           // slot 12, 0x8009DD10
    virtual void Actor_v15(F32 dt);                                     // slot 15, 0x8018329C
    virtual void Actor_v18();                                           // slot 18, 0x8009DC48
    virtual void Actor_v21();                                           // slot 21, 0x8009F374
    virtual int Simple_v45();                                           // slot 45, 0x8009C65C
    virtual int Simple_v55();                                           // slot 55, 0x8009DCE8
};
SIZE_CHECK(CPlant, 0x45C);
OFFSET_CHECK(CPlant, trunk, 0x434);
OFFSET_CHECK(CPlant, toucher, 0x448);

// One bee of a swarm: a particle that follows a point near the swarm.
struct SwarmBee {
    U32 particle;                   // id of a Particle
    Vec3f position;                 // 0x04
    Vec3f goal;                     // 0x10
    Vec3f velocity;                 // 0x1C
    F32 speed;                      // 0x28, the start value of the particle
    F32 leash;                      // 0x2C, the longest step in one frame
};
SIZE_CHECK(SwarmBee, 0x30);

// A swarm of bees. Descriptive name (the type table calls it "bees").
class CBeeSwarm : public CMover {
public:
    Array<SwarmBee> bees;           // 0x5CC
    S32 maxBees;                    // 0x5E4
    F32 radius;                     // 0x5E8
    Vec3f lastPosition;             // 0x5EC
    Vec3f startPosition;            // 0x5F8, new bees appear here
    S32 gone;                       // 0x604
    S32 leaving;                    // 0x608
    S32 arriving;                   // 0x60C

    CBeeSwarm();                                                        // 0x800B162C
    virtual ~CBeeSwarm();                                               // slot 6, 0x800B16D0
    virtual int Actor_v08();                                            // slot 8, 0x800B259C
    virtual int Actor_v22();                                            // slot 22, 0x800B25E0
    virtual int Actor_v23(void* record, int save);                      // slot 23, 0x800B25C0
    virtual void Protagonist_v27(F32 dt);                               // slot 27, 0x800B206C
    virtual int Simple_v45();                                           // slot 45, 0x800B1FE4
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800B1F78
};
SIZE_CHECK(CBeeSwarm, 0x610);
OFFSET_CHECK(CBeeSwarm, maxBees, 0x5E4);
OFFSET_CHECK(CBeeSwarm, gone, 0x604);

// Driftwood and other things that float down a river. Descriptive name (the type table calls it "River Floater").
class CRiverFloater : public CSimple {
public:
    FloatingBody body;              // 0x40C
    AvatarFloatTuning tuning;       // 0x530
    F32 lifeTime;                   // 0x5DC, then it sinks
    F32 age;                        // 0x5E0
    S32 unk_5E4;
    S32 collides;                   // 0x5E8, setting river_floaters_collide of the exploder that made it; nothing reads it
    S32 removing;                   // 0x5EC
    S32 started;                    // 0x5F0

    CRiverFloater();                                                    // 0x800DF2D0
    virtual ~CRiverFloater();                                           // slot 6, 0x800DF380
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x800DF4BC
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x800DF510
    virtual int Simple_v45();                                           // slot 45, 0x800DF3C8
};
SIZE_CHECK(CRiverFloater, 0x5F4);
OFFSET_CHECK(CRiverFloater, tuning, 0x530);
OFFSET_CHECK(CRiverFloater, lifeTime, 0x5DC);

// Tuning of the Woodies on the river, section "RiverRunWoodies" (original names).
struct RiverRunWoodyTuning {
    F32 min_distance_between_buddies;               // 0x00
    F32 buddy_push_force;                           // 0x04
    F32 far_push_force_with_tiki;                   // 0x08
    F32 far_push_force;                             // 0x0C
    F32 near_push_force;                            // 0x10
    F32 max_distance_aheadof_avatar;                // 0x14
    F32 max_distance_behind_avatar;                 // 0x18
    F32 max_distance_behind_avatar_with_tiki;       // 0x1C
    F32 min_distance_from_avatar;                   // 0x20
    F32 extreme_distance_from_avatar;               // 0x24
    F32 respawn_distance_from_avatar;               // 0x28
    F32 to_tak_push_force;                          // 0x2C
    F32 attack_distance;                            // 0x30
    S32 chance_to_die_when_colliding;               // 0x34, percent
    F32 tak_death_blossom_radius;                   // 0x38
    F32 collision_box_y_scale;                      // 0x3C
    S32 chance_to_die_when_hit_by_tak;              // 0x40, percent
};
SIZE_CHECK(RiverRunWoodyTuning, 0x44);

// A Woody in a kayak. Descriptive name (the type table calls it "GolumGruntKayak").
class CRiverRunWoody : public CFighter {
public:
    FloatingBody body;              // 0x7C8
    AvatarFloatTuning floatTuning;  // 0x8EC
    S32 unk_998;
    S32 unk_99C;
    S32 dieWanted;                  // 0x9A0
    S32 onRiver;                    // 0x9A4
    GP(RiverRunWoodyTuning) tuning; // 0x9A8
    AvatarVoice voice;              // 0x9AC
    F32 lastHitTime;                // 0x9C8
    S32 deathStarted;               // 0x9CC

    CRiverRunWoody();                                                   // 0x800DF6B8
    virtual ~CRiverRunWoody();                                          // slot 6, 0x800DF8B4
    virtual int Actor_v22();                                            // slot 22, 0x80184510
    virtual int Actor_v23(void* record, int save);                      // slot 23, 0x80184518
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x800DFA4C
    virtual void Protagonist_v26(F32 dt);                               // slot 26, 0x800DFAA8
    virtual void Protagonist_v27(F32 dt);                               // slot 27, 0x800DFBE4
    virtual int Protagonist_v31(CActor* other, Contact* contact, int arg);  // slot 31, 0x800E15B4
    virtual void Protagonist_v33(CActor* other, Contact* contact);      // slot 33, 0x800E15D8
    virtual int Simple_v45();                                           // slot 45, 0x800DF9F0
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800E132C
};
SIZE_CHECK(CRiverRunWoody, 0x9D0);
OFFSET_CHECK(CRiverRunWoody, floatTuning, 0x8EC);
OFFSET_CHECK(CRiverRunWoody, onRiver, 0x9A4);

// The cannon that an avatar gets into. Descriptive name (the type table calls it "powercannon").
class CPowerCannon : public CFighter {
public:
    S32 nextWatcher;                // 0x7C8
    Vec3f unk_7CC[4];
    Vec3f mountPosition;            // 0x7FC, seat of the rider in the frame of the cannon
    Mtx33 mountRotation;            // 0x808
    GP(ControllerMap) aimPad;       // 0x82C, of the gunner
    Vec3f moveVelocity;             // 0x830, given to the gunner, who faces that way; always zero
    Vec3f unk_83C;                  // the velocity of the gunner between the steps
    Vec3f startPosition;            // 0x848
    Vec3f aimAngles;                // 0x854, pitch, heading, roll
    S32 manned;                     // 0x860
    S32 unk_864;
    S32 unk_868;
    S32 unk_86C;
    S32 mountSet;                   // 0x870, mountPosition is valid
    F32 turnInput;                  // 0x874
    F32 tiltInput;                  // 0x878
    F32 lastHeading;                // 0x87C
    F32 unk_880;
    F32 unk_884;
    F32 unk_888;
    S32 large;                      // 0x88C
    S32 occupied;                   // 0x890
    S32 resetting;                  // 0x894
    F32 resetTime;                  // 0x898
    F32 turnRange;                  // 0x89C, degrees, 360: no limit
    F32 startHeading;               // 0x8A0
    S32 unk_8A4;
    S32 unk_8A8;
    S32 turnSound;                  // 0x8AC, handle
    S32 firing;                     // 0x8B0
    S32 shotWeapon;                 // 0x8B4, weapon type of the shot, -1: none yet
    F32 cooldown;                   // 0x8B8
    S32 unk_8BC;
    GP(CAvatar) gunner;             // 0x8C0
    GP(CActor) watchers[3];         // 0x8C4, get message 0x200F1 when they are replaced

    CPowerCannon();                                                     // 0x800DDDD4
    virtual ~CPowerCannon();                                            // slot 6, 0x800DDE48
    virtual void Actor_v12();                                           // slot 12, 0x800DE228
    virtual void Actor_v14();                                           // slot 14, 0x800DE248
    virtual void Actor_v16();                                           // slot 16, 0x800DEBF0
    virtual int Actor_v22();                                            // slot 22, 0x800DF18C
    virtual int Actor_v23(void* record, int save);                      // slot 23, 0x800DF1C8
    virtual int Simple_v45();                                           // slot 45, 0x800DDECC
    virtual void Mover_v59(Vec3f* out);                                 // slot 59, 0x800DEC10
    virtual void Mover_v60(Mtx33* out);                                 // slot 60, 0x800DEE38
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800DE0C4
};
SIZE_CHECK(CPowerCannon, 0x8D0);
OFFSET_CHECK(CPowerCannon, mountPosition, 0x7FC);
OFFSET_CHECK(CPowerCannon, aimAngles, 0x854);
OFFSET_CHECK(CPowerCannon, large, 0x88C);
OFFSET_CHECK(CPowerCannon, watchers, 0x8C4);

// A throne that an avatar rides down a path. Descriptive name (the type table calls it "nutcracker").
class CNutcracker : public CMover {
public:
    Vec3f unk_5CC[4];
    Vec3f mountPosition;            // 0x5FC, seat of the rider in the frame of the throne
    Mtx33 mountRotation;            // 0x608
    GP(ControllerMap) ridePad;      // 0x62C, of the rider
    Vec3f moveVelocity;             // 0x630, given to the rider, who faces that way; always zero
    Vec3f unk_63C;                  // the velocity of the rider between the steps
    Vec3f startPosition;            // 0x648
    S32 ridden;                     // 0x654
    S32 unk_658;
    S32 unk_65C;
    S32 unk_660;
    char unk_664[8];
    F32 startHeading;               // 0x66C
    F32 unk_670;
    F32 unk_674;
    F32 unk_678;
    S32 resetting;                  // 0x67C
    F32 resetTime;                  // 0x680
    F32 lastSpeed;                  // 0x684
    F32 steering;                   // 0x688, 0 to 1 by the stick, forward to back, middle 0.5
    F32 lean;                       // 0x68C, 0 to 1 by the sideways motion, middle 0.5
    S32 unk_690;
    F32 rideSpeed;                  // 0x694
    F32 rideDistance;               // 0x698, PathFollower::distance in this frame
    GP(Path) guidePath;             // 0x69C, the throne turns towards it
    F32 guideRatio;                 // 0x6A0, length of guidePath by that of its own path
    S32 released;                   // 0x6A4, the rider pressed the button
    F32 unk_6A8;
    char unk_6AC[8];
    F32 speedChange;                // 0x6B4, by the stick, for one step
    F32 startSpeed;                 // 0x6B8
    F32 uphillGain;                 // 0x6BC
    F32 downhillGain;               // 0x6C0
    F32 speedKept;                  // 0x6C4
    F32 unk_6C8;
    F32 minSpeed;                   // 0x6CC
    F32 maxSpeed;                   // 0x6D0
    F32 brakeGain;                  // 0x6D4
    F32 accelerationGain;           // 0x6D8
    F32 unk_6DC;
    Mtx33 startRotation;            // 0x6E0
    U32 emitter;                    // 0x704, id of an Emitter
    char unk_708[0xC];

    CNutcracker();                                                      // 0x800F3330
    virtual ~CNutcracker();                                             // slot 6, 0x80182984
    virtual void Actor_v14();                                           // slot 14, 0x800F3940
    virtual void Actor_v16();                                           // slot 16, 0x800F3E38
    virtual int Simple_v45();                                           // slot 45, 0x800F33A4
    virtual void Mover_v59(Vec3f* out);                                 // slot 59, 0x800F3E90
    virtual void Mover_v60(Mtx33* out);                                 // slot 60, 0x800F3F48
    virtual int Nutcracker_v65();                                      // slot 65, 0x801829D8, 5
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800F3764
};
SIZE_CHECK(CNutcracker, 0x714);
OFFSET_CHECK(CNutcracker, mountRotation, 0x608);
OFFSET_CHECK(CNutcracker, startPosition, 0x648);
OFFSET_CHECK(CNutcracker, rideSpeed, 0x694);
OFFSET_CHECK(CNutcracker, startRotation, 0x6E0);

// Weapon types of the stones that a catapult throws.
enum CatapultWeapon {
    kWeaponCatapultStone = 0x3D,
    kWeaponChaosStone = 0x4F,           // the two of the mini game Catapult Chaos
    kWeaponChaosStoneBackwards = 0x50   // thrown to the rear
};

// Labels in the animation script of the arm.
enum CatapultAnimation {
    kCatapultAnimIdle = 0,
    kCatapultAnimWind = 0x200,
    kCatapultAnimFire = 0x300,
    kCatapultAnimMounted = 0x400,
    kCatapultAnimReleased = 0x500,
    kCatapultAnimFireBackwards = 0x600
};

#define kCatapultNoShot 1000.0f     // CCatapult::fireTime of a catapult that does not shoot

// Two words of a catapult that only its constructor touches.
struct CatapultPair {
    S32 unk_00;
    S32 unk_04;
    void Clear() { unk_04 = 0; }
};

// The drivable catapult. Name from the script function Catapult__Create.
class CCatapult : public CRigidBody, public EventHandler, public PathFollower {
public:
    S32 unk_408;
    S32 unk_40C;
    F32 unk_410;
    F32 unk_414;
    S32 unk_418;
    S32 unk_41C;
    S32 creationTime;               // 0x420
    S32 bodySurface;                // 0x424, surface types of the body
    S32 undercarriageSurface;       // 0x428
    GP(ControllerMap) pad;          // 0x42C, of the driver
    S32 hasPad;                     // 0x430
    S32 fireWanted;                 // 0x434
    CatapultTuning tuning;          // 0x438
    F32 speedSquared;               // 0x578, scales the drag and reduces the steering angle
    F32 steering;                   // 0x57C
    F32 engineTorque;               // 0x580
    F32 clock;                      // 0x584, time since a wheel last left the ground
    F32 unk_588;
    F32 unk_58C;
    Mtx33 bodyBoneInverse;          // 0x590, rotation from the bone that carries the wheels
    Vec3f bodyBonePosition;         // 0x5B4
    Axle axles[2];                  // 0x5C0
    Mat33 frontWheelRotation[2];    // 0x2880, without the steering
    Vec3f startPosition;            // 0x28C8
    Mtx33 startRotation;            // 0x28D4
    GP(ControlSurface) cannon;      // 0x28F8, turns the bone "cannon"
    F32 tilt;                       // 0x28FC
    F32 tiltSpeed;                  // 0x2900
    F32 unk_2904;
    WeaponInventory weapons;        // 0x2908
    S32 shotPart;                   // 0x2AB8, hand of Weapon::Update
    Vec3f shotDirection;            // 0x2ABC
    F32 health;                     // 0x2AC8
    GP(void) shadow;                // 0x2ACC
    S32 unk_2AD0;
    S32 shotPending;                // 0x2AD4
    S32 unk_2AD8;
    U32 avatarIndex;                // 0x2ADC, of the driver, 2 or more: nobody
    F32 tension;                    // 0x2AE0, 1 relaxed, 0.25 ready
    S32 unk_2AE4;
    Vec3f turnTorque;               // 0x2AE8, for the next step, world space
    S32 unk_2AF4;
    GP(SfxPlayer) soundPlayer;           // 0x2AF8, "Sfx3D"
    S32 rollSound;                  // 0x2AFC, handle
    S32 tensionSound;               // 0x2B00, handle
    S32 wheelSurfaces[4];           // 0x2B04, surface under each wheel in the last frame, -1: none
    S32 rollSurface;                // 0x2B14, surface that rollSound was chosen for
    F32 driveSpeed;                 // 0x2B18
    Vec3f hitForce;                 // 0x2B1C, for the next step
    Vec3f hitTorque;                // 0x2B28
    Vec3f hitPosition;              // 0x2B34
    GP(BreakPiece) pieces;          // 0x2B40
    F32 bumpTime;                   // 0x2B44, of the last impact sound
    S32 latched;                    // 0x2B48, ready to fire
    F32 tensionPitch;               // 0x2B4C
    F32 unk_2B50;
    S32 unk_2B54;
    S32 dirtSurface;                // 0x2B58, surface types by name
    S32 stoneSurface;               // 0x2B5C
    S32 woodSurface;                // 0x2B60
    S32 grassSurface;               // 0x2B64
    S32 bounceSurface;              // 0x2B68
    S32 snowSurface;                // 0x2B6C
    S32 iceSurface;                 // 0x2B70
    CatapultPair unk_2B74;
    char unk_2B7C[0x3C];
    S32 wheelsMoved;                // 0x2BB8
    GP(CActor) rider;               // 0x2BBC
    S32 jujuShot;                   // 0x2BC0, paid for with juju: the shot is stronger
    S32 canMount;                   // 0x2BC4, an avatar may get in
    S32 automatic;                  // 0x2BC8, stands still and shoots at the avatar by itself
    F32 fireTime;                   // 0x2BCC, seconds until it shoots, or kCatapultNoShot
    F32 wakeTime;                   // 0x2BD0
    GP(CActor) ground[4];           // 0x2BD4, what the wheels stand on
    S32 groundWheels[4];            // 0x2BE4, number of wheels on each of them
    S32 maxGroundWheels;            // 0x2BF4
    S32 mainGround;                 // 0x2BF8, index of the one with the most wheels, -1: none
    GP(CActor) platform;            // 0x2BFC, the one it rides on
    S32 fireBackwards;              // 0x2C00
    F32 fallHeight;                 // 0x2C04, height at which the wheels left the ground
    S32 grounded;                   // 0x2C08

    // 0x800E1B18; prefix: of the tuning section "<prefix>catapult", weapons: for its inventory
    CCatapult(int unused, const char* prefix, InputDevice* pad, void* shadowMgr, void* shadowTexture, WeaponRegistry* weapons,
              Vec3f* position, float heading, int avatarIndex);
    virtual ~CCatapult();                                               // slot 6, 0x800E1D28
    virtual void Actor_v12();                                           // slot 12, 0x800E69CC
    virtual void Actor_v14();                                           // slot 14, 0x800E3E6C
    virtual void Actor_v16();                                           // slot 16, 0x800E5700
    virtual void Protagonist_v25(F32 dt);                               // slot 25, 0x800E45F4
    virtual void Protagonist_v27(F32 dt);                               // slot 27, 0x800E5578
    virtual int Protagonist_v31(CActor* other, Contact* contact, int arg);  // slot 31, 0x800E83B4
    virtual int Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b,
                    char* xf, S32* result, int surface);                // slot 35, 0x800E6C98
    virtual void Catapult_v48(ActorInterface* other, const Vec3f& point, const Vec3f& dir); // slot 48, 0x800E6AF0, bump
    virtual void Catapult_v49();                                       // slot 49, 0x801843A0
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800E3250
    virtual CActor* ActorInterface_v05();                               // RigidBodyInterface slot 5, 0x8018439C
    virtual int ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part); // RigidBodyInterface slot 11, 0x800E6724
    virtual ActorInterface* ActorInterface_v18();                       // RigidBodyInterface slot 18, 0x80184394

    int HasDriver() const { return avatarIndex <= 1; }
};
SIZE_CHECK(CCatapult, 0x2C0C);
OFFSET_CHECK(CCatapult, tuning, 0x438);
OFFSET_CHECK(CCatapult, axles, 0x5C0);
OFFSET_CHECK(CCatapult, startPosition, 0x28C8);
OFFSET_CHECK(CCatapult, weapons, 0x2908);
OFFSET_CHECK(CCatapult, avatarIndex, 0x2ADC);
OFFSET_CHECK(CCatapult, pieces, 0x2B40);
OFFSET_CHECK(CCatapult, dirtSurface, 0x2B58);
OFFSET_CHECK(CCatapult, rider, 0x2BBC);
OFFSET_CHECK(CCatapult, grounded, 0x2C08);

extern "C" {
extern DeviceName lbl_803A0198[];               // the last row has an empty name
extern DeviceType lbl_803A01D8[];
extern TriggerType lbl_803A0E18[];              // the last row has an empty name
extern VolTriggerActionName lbl_803A1338[];     // the last row has action 0
extern GP(PlantParams) lbl_80405070;            // list of all plant parameters
extern S32 lbl_80405078;                        // number of suspension bridges, the last one frees the next table
extern GP(BridgeModelInfo) lbl_8040507C;        // one for each modelIndex
extern S32 lbl_804050A0;                        // chord that the next zipline plays, 0 to 3
extern Array<GP(CRiverRunWoody)> lbl_803C6098;  // all Woodies on the river
}

#endif
