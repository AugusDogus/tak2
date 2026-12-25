#ifndef GAME_TRAMPOLINE_H
#define GAME_TRAMPOLINE_H
// A platform on a spring.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/simple.h"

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
    F32 jumpScale;                  // 0x45C, factor of the two speeds of the tuning, set by a rider and cleared in every frame
    F32 extension;                  // 0x460, along the axis
    F32 extensionSpeed;             // 0x464
    F32 impactSpeed;                // 0x468, extensionSpeed before the stop at extension 0 took it: what the riders leave with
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
    virtual void DebugDraw(Contact* contact);                     // slot 3, 0x800A9800
    virtual const char* GetTypeName();                                  // slot 4, 0x800A98C8
    virtual void AppendInstanceName(char* text);                           // slot 5, 0x800A98D4
    virtual ~CTrampoline();                                             // slot 6, 0x80183E6C
    virtual void PostUpdate();                                           // slot 16, 0x800A94DC
    virtual void AdjustInstanceMatrix();                                           // slot 21, 0x800A9514
    virtual void BeginStep();                               // slot 25, 0x800A8A48
    virtual void Move(F32 dt);                               // slot 26, 0x800A8C2C
    virtual void EndStep(F32 dt);                               // slot 27, 0x800A94A4
    virtual int Setup();                                           // slot 45, 0x800A7154
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800A7F48
    virtual void ProtagonistOnWithMass(CActor* who, F32 mass);                     // slot 48, 0x800A7F84
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800A833C
    virtual Vec3f WorldToLocalPoint(const Vec3f& point);               // ActorInterface slot 6, 0x80183EB4
    virtual Vec3f LocalToWorldPoint(const Vec3f& point);               // ActorInterface slot 7, 0x80183F5C
    virtual Vec3f GetPointVelocity(const Vec3f& point);               // ActorInterface slot 8, 0x801840DC
    virtual Vec3f WorldToLocalDir(const Vec3f& dir);                 // ActorInterface slot 9, 0x80184004
    virtual Vec3f LocalToWorldDir(const Vec3f& dir);                 // ActorInterface slot 10, 0x80184070
};
SIZE_CHECK(CTrampoline, 0x500);
OFFSET_CHECK(CTrampoline, frame, 0x430);
OFFSET_CHECK(CTrampoline, worldFrame, 0x478);
OFFSET_CHECK(CTrampoline, riders, 0x4D8);
#ifdef UNIT_COPIES       // see game/unit.h
inline CTrampoline::~CTrampoline() {}
// World to local.
inline Vec3f CTrampoline::WorldToLocalPoint(const Vec3f& point) { return worldFrame * (point - worldAnchor); }
// Local to world.
inline Vec3f CTrampoline::LocalToWorldPoint(const Vec3f& point) { return worldAnchor + point * worldFrame; }
inline Vec3f CTrampoline::WorldToLocalDir(const Vec3f& dir) { return worldFrame * dir; }
inline Vec3f CTrampoline::LocalToWorldDir(const Vec3f& dir) { return dir * worldFrame; }
// Velocity at a point of the world: that of the platform and of its turning.
inline Vec3f CTrampoline::GetPointVelocity(const Vec3f& point)
{
    return worldVelocity + Cross(worldAnchor - point, angVel * rot);
}
#endif

#endif
