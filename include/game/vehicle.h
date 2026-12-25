#ifndef GAME_VEHICLE_H
#define GAME_VEHICLE_H
// Wheels and axles of the wheeled catapult (CCatapult is the only wheeled vehicle).
#include "port/types.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/surface_pairs.h"
#include "game/surface_types.h"

struct Bone;
class ActorInterface;
class CRigidBody;
class CStageEntity;
struct Emitter;
class TireTrack;
class WheelParticleRecord;
class WheelSurfaceRecord;
class WheelSurfaceTable;

// Friction of a tread on a surface, a cell of tables\WhlSurf.tbd (field names original).
struct WheelSurface {
    F32 latStaticCOF;
    F32 latDynamicCOF;
    F32 longStaticCOF;
    F32 longDynamicCOF;
    F32 rollDamping;
    WheelSurface() {}
    WheelSurface(const WheelSurface& o)
    {
        latStaticCOF = o.latStaticCOF;
        latDynamicCOF = o.latDynamicCOF;
        longStaticCOF = o.longStaticCOF;
        longDynamicCOF = o.longDynamicCOF;
        rollDamping = o.rollDamping;
    }
};
SIZE_CHECK(WheelSurface, 0x14);

// Wheel::state and TireForce::state. The tyre force models set the lower values, for a loaded wheel on the ground.
enum {
    kTireSliding = 1,           // bit that is set in the models in which the tyre slides
    kWheelLoaded = 4,           // the hit point follows the ground
    kTireHolds = 4,             // held by the brake, no sliding
    kTireLockedSlide = 5,       // held by the brake, slides over the ground
    kTireRolls = 6,
    kTireSpinSlide = 7,         // turns and slides
    kWheelInAir = 8,            // the tyre carries nothing; with kWheelLoaded the ground is in reach
    kTireNoSlip = 0x10          // added to kTireSpinSlide when there is no direction to slide in
};

extern "C" const U8 kWheelInAirMask;                 // kWheelInAir

// Result of one of the four tyre force models, in the contact frame of the wheel (descriptive name).
struct TireForce {
    Vec3f grip;         // new offset of the grip point
    Vec3f force;        // 0x0C force on the body, in the frame of the wheel's mount
    Vec3f contactForce; // 0x18 the same force in the contact frame
    F32 spinSpeed;      // 0x24
    U8 state;           // 0x28 kTire values
};
SIZE_CHECK(TireForce, 0x2C);

// One of the last 100 places of a wheel; only the last word is known (descriptive name).
struct WheelHistory {
    char unk_00[0xC];
    S32 unk_0C;
    WheelHistory() {}
};
SIZE_CHECK(WheelHistory, 0x10);

// Suspension, tyre and spin of one wheel (descriptive name).
struct Wheel {
    F32 springRest;             // suspension length without load
    F32 travelTop;              // 0x04
    F32 travelBottom;           // 0x08
    F32 suspStiffnessSq;        // 0x0C along the suspension; the slider values are across it
    F32 stiffnessSqDiff;        // 0x10 slider squared minus suspension squared
    F32 stiffnessProduct;       // 0x14 slider times suspension
    F32 suspDampingSq;          // 0x18
    F32 dampingSqDiff;          // 0x1C
    F32 dampingProduct;         // 0x20
    F32 radius;                 // 0x24
    F32 internalDamping;        // 0x28
    F32 invInertia;             // 0x2C
    S32 tread;                  // 0x30 row of the tyre table
    F32 minStaticBrakeTorque;   // 0x34
    F32 staticBrakeTorqueRange; // 0x38 maximum minus minimum
    F32 dynamicBrakeRatio;      // 0x3C dynamic by static torque
    F32 spinSlideClamp;         // 0x40 highest rim speed of the slide model, none if negative
    U8 state;                   // 0x44 kWheel and kTire values
    GP(CRigidBody) body;        // 0x48
    Vec3f mount;                // 0x4C on the body
    Mat33 mountRot;             // 0x58 on the body
    Vec3f grip;                 // 0x7C point of the ground the tyre holds on to, world space
    Vec3f gripLocal;            // 0x88 the same point in the frame of the ground
    F32 spinSpeed;              // 0x94
    F32 spinAngle;              // 0x98
    F32 staticBrakeTorque;      // 0x9C
    F32 dynamicBrakeTorque;     // 0xA0
    S32 unk_0A4;                // 0xA4 set: the static and locked models accept any engine torque
    S32 unk_0A8;                // 0xA8 set: the rolling model accepts any force
    S32 unk_0AC;                // 0xAC set: both
    Vec3f force;                // 0xB0 force on the body, in the space of the body
    GP(ActorInterface) ground;  // 0xBC what the grip point belongs to
    GP(CStageEntity) groundActor; // 0xC0
    GP(ActorInterface) hitGround;  // 0xC4 what the probe hit
    GP(CStageEntity) hitActor;  // 0xC8
    Vec3f hitVel;               // 0xCC velocity of the ground at hitPos
    Vec3f hitPos;               // 0xD8 world space
    Vec3f hitNormal;            // 0xE4
    Vec3f localPos;             // 0xF0 hitPos on the body
    Vec3f localNormal;          // 0xFC
    Vec3f worldMount;           // 0x108
    Mat33 worldMountRot;        // 0x114
    S32 hitPart;                // 0x138 passed to ActorInterface to find the material, -1 without a hit
    F32 length;                 // 0x13C current length of the suspension
    WheelSurface friction;      // 0x140
    F32 gripLoad;               // 0x154 load plus the spring force of the grip offset along the normal
    F32 load;                   // 0x158 force of the suspension along the normal
    S32 spinning;               // 0x15C the wheel turns by its own torque instead of rolling with the ground
    F32 torque;                 // 0x160
    F32 spinDamping;            // 0x164
    Mat33 contactRot;           // 0x168 across, normal and forward as columns
    Vec3f slipVel;              // 0x18C velocity of the mount over the ground, contact frame
    Vec3f gripOffset;           // 0x198 contact frame
    Vec3f springOffset;         // 0x1A4 contact frame
    Vec3f stiffness;            // 0x1B0 contact frame
    Vec3f damping;              // 0x1BC contact frame
    F32 rollSpeed;              // 0x1C8 spin speed of a wheel that rolls without sliding
    char unk_1CC[0x60];
    GP(TireTrack) track;        // 0x22C
    // Ids of Emitters at the hit point.
    U32 groundEmitter;          // 0x230 runs on any ground; the catapult has none
    U32 dirtDust;               // 0x234
    U32 grassSpray;             // 0x238 also on snow and ice
    S32 unk_23C;                // 0x23C
    WheelHistory history[100];  // 0x240
    S32 material;               // 0x880 surface id under the wheel, -1 in the air
    Mat33 boneRot;              // 0x884 inverse frame of the wheel's bone

    // At the origin of the body, unit stiffness and damping, brakes released: 0x80184254 as part of WheelSlot. It stands before the setters,
    // which it calls for this reason.
    Wheel()
    {
        body = 0;
        mount.Set(0.0f, 0.0f, 0.0f);
        mountRot.SetIdentity();
        SetSuspension(1.0f, 1.0f, 1.0f, 1.0f, -1.0f);
        SetDrive(1.0f, 1.0f, 0.0f, 0);
        SetBrakeTorques(0, 0.0f, 2.0f, 1.0f);
        SetTravel(-1.0f, 1.0f, -1.0f);
        SetBrake(0.0f);
        SetHoldAnyTorque(0);
        SetRollAnyForce(0);
        SetNeverSlide(0);
        Reset();
        track = 0;
    }
    ~Wheel();                                                   // 0x800EA37C
    // Puts the wheel in the air, at rest and without a surface.
    void Reset()                                                // 0x80187E24
    {
        state = kWheelInAirMask;
        spinSpeed = 0.0f;
        spinAngle = 0.0f;
        spinning = 0;
        ground = 0;
        groundActor = 0;
        hitGround = 0;
        hitActor = 0;
        unk_23C = 0;
        for (int i = 0; i < 100; i++) history[i].unk_0C = 0;
        material = -1;
    }
    // Sets how hard the wheel brakes, from 0 (the least torque) to 1 (the most).
    void SetBrake(float brake)                                  // 0x80187E80
    {
        if (brake < 0.0f) brake = 0.0f;
        if (brake > 1.0f) brake = 1.0f;
        staticBrakeTorque = brake * staticBrakeTorqueRange + minStaticBrakeTorque;
        dynamicBrakeTorque = dynamicBrakeRatio * staticBrakeTorque;
    }
    void SetHoldAnyTorque(int on) { unk_0A4 = on; }             // 0x80187ED0
    void SetRollAnyForce(int on) { unk_0A8 = on; }              // 0x80187ED8
    void SetNeverSlide(int on) { unk_0AC = on; }                // 0x80187EE0
    // The first two values are along the suspension, the next two across it. A negative clamp stands for none.
    void SetSuspension(float stiffness, float damp, float sliderStiffness, float sliderDamp, float clamp)
    {
        suspStiffnessSq = stiffness * stiffness;
        stiffnessSqDiff = sliderStiffness * sliderStiffness - stiffness * stiffness;
        stiffnessProduct = sliderStiffness * stiffness;
        suspDampingSq = damp * damp;
        dampingSqDiff = sliderDamp * sliderDamp - damp * damp;
        dampingProduct = sliderDamp * damp;
        spinSlideClamp = clamp;
    }
    void SetDrive(float r, float inertia, float damp, int treadId)
    {
        tread = treadId;
        radius = r;
        internalDamping = damp;
        invInertia = 1.0f / inertia;
    }
    // Sets the static brake torque without and with full braking, and the dynamic torque at full braking.
    // keepBrake: the wheel goes on braking as hard as before, on the new scale.
    void SetBrakeTorques(int keepBrake, float minStatic, float maxStatic, float maxDynamic)     // 0x80187F40
    {
        float brake;
        if (keepBrake) brake = (staticBrakeTorque - minStaticBrakeTorque) / staticBrakeTorqueRange;
        dynamicBrakeRatio = maxDynamic / maxStatic;
        minStaticBrakeTorque = minStatic;
        staticBrakeTorqueRange = maxStatic - minStatic;
        if (keepBrake) SetBrake(brake);
    }
    // The bottom of the travel is at least the rest length.
    void SetTravel(float rest, float top, float bottom)
    {
        springRest = rest;
        travelTop = top;
        if (bottom >= rest) travelBottom = bottom;
        else travelBottom = rest;
    }
    float Radius() const { return radius; }
    float Length() const { return length; }
    float SpinAngle() const { return spinAngle; }
    const Vec3f& Mount() const { return mount; }
    const Vec3f& Force() const { return force; }
    const Vec3f& LocalPos() const { return localPos; }
    const Vec3f& HitNormal() const { return hitNormal; }
};
SIZE_CHECK(Wheel, 0x8A8);
OFFSET_CHECK(Wheel, state, 0x44);
OFFSET_CHECK(Wheel, spinSpeed, 0x94);
OFFSET_CHECK(Wheel, hitPos, 0xD8);
OFFSET_CHECK(Wheel, friction, 0x140);
OFFSET_CHECK(Wheel, contactRot, 0x168);
OFFSET_CHECK(Wheel, rollSpeed, 0x1C8);
OFFSET_CHECK(Wheel, track, 0x22C);
OFFSET_CHECK(Wheel, material, 0x880);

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

// Wheel settings of one axle in CatapultTuning (field names: tunables without "Front" or "Rear").
struct AxleTuning {
    F32 suspStiffness;
    F32 suspDamping;            // 0x04
    F32 sliderStiffness;        // 0x08
    F32 sliderDamping;          // 0x0C
    F32 spinSlideClamp;         // 0x10
    F32 wheelsInertia;          // 0x14
    F32 internalDamping;        // 0x18
    char tread[20];             // 0x1C
    S32 treadId;                // 0x30
    F32 minStaticBrakeTorque;   // 0x34
    F32 maxStaticBrakeTorque;   // 0x38
    F32 maxDynamicBrakeTorque;  // 0x3C
    const char* Tread() const { return tread; }
};
SIZE_CHECK(AxleTuning, 0x40);

// Settings of the catapult, section "catapult" of the settings files (field names original).
struct CatapultTuning {
    S32 set;
    F32 collisionWidth;             // 0x04
    F32 collisionFrontLength;       // 0x08
    F32 collisionRearLength;        // 0x0C
    F32 collisionGroundClearance;   // 0x10
    F32 collisionHeight;            // 0x14
    F32 maxExtension;               // 0x18
    char bodySurface[20];           // 0x1C
    S32 bodySurfaceId;              // 0x30
    S32 undercarriageSurfaceId;     // 0x34
    F32 undercarriageCOS;           // 0x38
    Vec3f cg;                       // 0x3C
    F32 mass;                       // 0x48
    F32 momentOfInertiaXX;          // 0x4C
    F32 momentOfInertiaYY;          // 0x50
    F32 momentOfInertiaZZ;          // 0x54
    F32 maxSteerAngle;              // 0x58
    F32 maxEngineTorque;            // 0x5C
    F32 maxJujuEngineTorque;        // 0x60
    F32 reverseSpeedThreshold;      // 0x64
    F32 reverseInputThreshold;      // 0x68
    F32 dragCoeff;                  // 0x6C
    F32 aeroControlDelay;           // 0x70
    F32 aeroRollStiffness;          // 0x74
    F32 aeroRollDamping;            // 0x78
    F32 aeroYawDamping;             // 0x7C
    F32 aeroPitchDamping;           // 0x80
    F32 maxAeroYawTorque;           // 0x84
    F32 maxAeroPitchTorque;         // 0x88
    AxleTuning axle[2];             // 0x8C front, rear
    Vec3f driverSeat;               // 0x10C
    char treadTexture[20];          // 0x118
    F32 treadWidth;                 // 0x12C
    F32 shadowRadius;               // 0x130
    F32 jujuMoveCost;               // 0x134
    F32 jujuFireCost;               // 0x138
    F32 jujuFireMultiplier;         // 0x13C

    CatapultTuning();       // 0x800E860C, loads the tyre tables for the first one
    ~CatapultTuning();      // frees them with the last one
};
SIZE_CHECK(CatapultTuning, 0x140);
OFFSET_CHECK(CatapultTuning, axle, 0x8C);
OFFSET_CHECK(CatapultTuning, driverSeat, 0x10C);

extern "C" {
extern S32 gCatapultTuningCount;                        // number of catapults that use the tyre tables
extern GP(NameTable) gWheelTreads;              // the treads
extern GP(WheelSurfaceTable) gWheelSurfaceTable;
extern GP(WheelSurfaceRecord) gWheelSurfaceRecord;
extern GP(WheelParticleRecord) gWheelParticleRecord;
extern GP(WheelSurfaceRecord) gWheelFriction;     // the same records again
extern GP(WheelParticleRecord) gWheelSpray;
}

#endif
