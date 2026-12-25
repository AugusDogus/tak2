#ifndef GAME_CATAPULT_H
#define GAME_CATAPULT_H
// The drivable catapult.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/array.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/model.h"
#include "game/rigid_body.h"
#include "game/sound.h"
#include "game/vehicle.h"
#include "game/weapons.h"

struct BreakPiece;
struct Emitter;
class InputDevice;
struct ControllerMap;
class SfxPlayer;
struct SwooshGenerator;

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

// A wheel and the bone that shows it (descriptive name).
struct WheelSlot {
    GP(Bone) bone;
    Wheel wheel; // 0x04

    // 0x80184254, the constructor of the compiler
};
SIZE_CHECK(WheelSlot, 0x8AC);

// The two wheels of an axle; the catapult has two axles at 0x5C0 (descriptive name).
struct Axle {
    F32 wheelRadius;
    S32 unk_0004;
    WheelSlot side[2]; // 0x08
};
SIZE_CHECK(Axle, 0x1160);

// The drivable catapult. Name from the script function Catapult__Create.
class CCatapult : public CRigidBody, public EventHandler, public PathFollower {
public:
    S32 unk_408;                    // 0x408, only CCatapult__Reset sets these six, nothing reads them
    S32 unk_40C;
    F32 unk_410;
    F32 unk_414;
    S32 unk_418;
    S32 unk_41C;
    S32 creationFrame;              // 0x420, Clock::frame
    S32 bodySurface;                // 0x424, surface types of the body
    S32 undercarriageSurface;       // 0x428
    GP(ControllerMap) pad;          // 0x42C, of the driver
    S32 hasPad;                     // 0x430
    S32 fireWanted;                 // 0x434
    CatapultTuning tuning;          // 0x438
    F32 speedSquared;               // 0x578, scales the drag and reduces the steering angle
    F32 steering;                   // 0x57C
    F32 engineTorque;               // 0x580
    F32 airTime;                    // 0x584, seconds since a wheel was last on the ground
    F32 unk_588;                    // 0x588, set to 0, never read; so are unk_58C, unk_2AD0 and unk_2AE4
    F32 unk_58C;
    Mtx33 bodyBoneInverse;          // 0x590, rotation from the bone that carries the wheels
    Vec3f bodyBonePosition;         // 0x5B4
    Axle axles[2];                  // 0x5C0
    Mat33 frontWheelRotation[2];    // 0x2880, without the steering
    Vec3f startPosition;            // 0x28C8
    Mtx33 startRotation;            // 0x28D4
    GP(ControlSurface) cannon;      // 0x28F8, turns the bone "cannon"
    F32 tilt;                       // 0x28FC, runs between 0 and -180 degrees, nothing uses it
    F32 tiltSpeed;                  // 0x2900
    F32 unusedTimer;                // 0x2904, counts down from 0, nothing reads it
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
    Vec3f turnTorque;               // 0x2AE8, for the next step, in the space of the body
    S32 unk_2AF4;
    GP(SfxPlayer) soundPlayer;           // 0x2AF8, "Sfx3D"
    S32 rollSound;                  // 0x2AFC, handle
    S32 tensionSound;               // 0x2B00, handle
    S32 wheelSurfaces[4];           // 0x2B04, surface under each wheel in the last frame, -1: none
    S32 rollSurface;                // 0x2B14, surface that rollSound was chosen for
    F32 driveSpeed;                 // 0x2B18, length of vel in any direction
    Vec3f hitForce;                 // 0x2B1C, for the next step; taken as in the space of the body, though the shot gives a world direction
    Vec3f hitTorque;                // 0x2B28
    Vec3f hitPosition;              // 0x2B34
    GP(BreakPiece) pieces;          // 0x2B40
    F32 bumpTime;                   // 0x2B44, of the last contact, with a sound or without
    S32 latched;                    // 0x2B48, ready to fire
    F32 tensionPitch;               // 0x2B4C
    F32 blockedDirection;           // 0x2B50, below -0.6 it does not drive forward, above 0.6 not backwards; always 0
    S32 firingLocked;               // 0x2B54, the arm does not move; nothing sets it
    S32 dirtSurface;                // 0x2B58, surface types by name
    S32 stoneSurface;               // 0x2B5C
    S32 woodSurface;                // 0x2B60
    S32 grassSurface;               // 0x2B64
    S32 bounceSurface;              // 0x2B68
    S32 snowSurface;                // 0x2B6C
    S32 iceSurface;                 // 0x2B70
    CatapultPair unk_2B74;
    char unk_2B7C[0x3C];
    S32 wheelsMoved;                // 0x2BB8, cleared after the wheels are posed; nothing sets it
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
    S32 wasOnGround;                // 0x2C08, a wheel has touched the ground since the setup

    // 0x800E1B18; prefix: of the tuning section "<prefix>catapult", weapons: for its inventory
    CCatapult(int unused, const char* prefix, InputDevice* pad, void* shadowMgr, void* shadowTexture, WeaponRegistry* weapons,
              Vec3f* position, float heading, int avatarIndex);
    virtual ~CCatapult();                                               // slot 6, 0x800E1D28
    virtual void UpdateModel();                                           // slot 12, 0x800E69CC
    virtual void PreUpdate();                                           // slot 14, 0x800E3E6C
    virtual void PostUpdate();                                           // slot 16, 0x800E5700
    virtual void BeginStep();                               // slot 25, 0x800E45F4
    virtual void EndStep(F32 dt);                               // slot 27, 0x800E5578
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 31, 0x800E83B4
    virtual int HitByWeapon(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b,
                    char* xf, S32* result, int surface);                // slot 35, 0x800E6C98
    virtual void Bump(ActorInterface* other, const Vec3f& point, const Vec3f& dir); // slot 48, 0x800E6AF0, bump
    virtual void Empty();                                               // slot 49, 0x801843A0, nothing calls it
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800E3250
    virtual CActor* GetActor();                               // RigidBodyInterface slot 5, 0x8018439C
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // RigidBodyInterface slot 11, 0x800E6724
    virtual ActorInterface* GetIgnoredInterface();                       // RigidBodyInterface slot 18, 0x80184394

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
OFFSET_CHECK(CCatapult, wasOnGround, 0x2C08);
#ifdef UNIT_COPIES       // see game/unit.h
inline ActorInterface* CCatapult::GetIgnoredInterface() { return 0; }
// Declared with a result, but returns none.
inline CActor* CCatapult::GetActor() {}
inline void CCatapult::Empty() {}
#endif

#endif
