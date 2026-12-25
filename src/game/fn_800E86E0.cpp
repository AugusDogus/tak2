// ppcdiff-run: --sane
#include "port/types.h"
#include "math/vec.h"
extern "C" char* strcpy(char*, const char*);
// Tuning values of a catapult.
struct Config {
    S32 set;    // 0x0
    F32 collisionWidth;    // 0x4
    F32 collisionFrontLength;    // 0x8
    F32 collisionRearLength;    // 0xc
    F32 collisionGroundClearance;    // 0x10
    F32 collisionHeight;    // 0x14
    F32 maxExtension;    // 0x18
    char bodySurface[20];    // 0x1c
    S32 f30;    // 0x30
    S32 f34;    // 0x34
    F32 undercarriageCOS;    // 0x38
    Vec3f cg;    // 0x3c
    F32 mass;    // 0x48
    F32 momentOfInertiaXX;    // 0x4c
    F32 momentOfInertiaYY;    // 0x50
    F32 momentOfInertiaZZ;    // 0x54
    F32 maxSteerAngle;    // 0x58
    F32 maxEngineTorque;    // 0x5c
    F32 maxJujuEngineTorque;    // 0x60
    F32 reverseSpeedThreshold;    // 0x64
    F32 reverseInputThreshold;    // 0x68
    F32 dragCoeff;    // 0x6c
    F32 aeroControlDelay;    // 0x70
    F32 aeroRollStiffness;    // 0x74
    F32 aeroRollDamping;    // 0x78
    F32 aeroYawDamping;    // 0x7c
    F32 aeroPitchDamping;    // 0x80
    F32 maxAeroYawTorque;    // 0x84
    F32 maxAeroPitchTorque;    // 0x88
    F32 frontSuspStiffness;    // 0x8c
    F32 frontSuspDamping;    // 0x90
    F32 frontSliderStiffness;    // 0x94
    F32 frontSliderDamping;    // 0x98
    F32 frontSpinSlideClamp;    // 0x9c
    F32 frontWheelsInertia;    // 0xa0
    F32 frontInternalDamping;    // 0xa4
    char frontTread[20];    // 0xa8
    S32 fbc;    // 0xbc
    F32 frontMinStaticBrakeTorque;    // 0xc0
    F32 frontMaxStaticBrakeTorque;    // 0xc4
    F32 frontMaxDynamicBrakeTorque;    // 0xc8
    F32 rearSuspStiffness;    // 0xcc
    F32 rearSuspDamping;    // 0xd0
    F32 rearSliderStiffness;    // 0xd4
    F32 rearSliderDamping;    // 0xd8
    F32 rearSpinSlideClamp;    // 0xdc
    F32 rearWheelsInertia;    // 0xe0
    F32 rearInternalDamping;    // 0xe4
    char rearTread[20];    // 0xe8
    S32 ffc;    // 0xfc
    F32 rearMinStaticBrakeTorque;    // 0x100
    F32 rearMaxStaticBrakeTorque;    // 0x104
    F32 rearMaxDynamicBrakeTorque;    // 0x108
    Vec3f driverSeat;    // 0x10c
    char treadTexture[20];    // 0x118
    F32 treadWidth;    // 0x12c
    F32 shadowRadius;    // 0x130
    F32 jujuMoveCost;    // 0x134
    F32 jujuFireCost;    // 0x138
    F32 jujuFireMultiplier;    // 0x13c
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Default tuning of a catapult: dimensions, suspension and engine tables, front and rear wheels, driver seat and juju
// costs; names empty, ids -1.
extern "C" void fn_800E86E0(Config* c)
{
    c->collisionWidth = 2.8f;
    c->collisionFrontLength = 1.8f;
    c->collisionRearLength = 1.8f;
    c->collisionGroundClearance = 0.3f;
    c->collisionHeight = 1.3f;
    c->maxExtension = 1.0f;
    c->bodySurface[0] = 0;
    c->f30 = -1;
    c->f34 = -1;
    c->undercarriageCOS = 0.5f;
    c->cg.Set(0.0f, 0.8f, 0.0f);
    c->mass = 350.0f;
    c->momentOfInertiaXX = 1200.0f;
    c->momentOfInertiaYY = 740.0f;
    c->momentOfInertiaZZ = 1730.0f;
    c->maxSteerAngle = 0.4f;
    c->maxEngineTorque = 300.0f;
    c->maxJujuEngineTorque = 600.0f;
    c->reverseSpeedThreshold = 0.5f;
    c->reverseInputThreshold = -0.1f;
    c->dragCoeff = 0.0f;
    c->aeroControlDelay = 0.1f;
    c->aeroRollStiffness = 100.0f;
    c->aeroRollDamping = 50.0f;
    c->aeroYawDamping = 50.0f;
    c->aeroPitchDamping = 50.0f;
    c->maxAeroYawTorque = 100.0f;
    c->maxAeroPitchTorque = 100.0f;
    c->frontSuspStiffness = 1500.0f;
    c->frontSuspDamping = 1200.0f;
    c->frontSliderStiffness = 1500.0f;
    c->frontSliderDamping = 1200.0f;
    c->frontSpinSlideClamp = -1.0f;
    c->frontWheelsInertia = 1000.0f;
    c->frontInternalDamping = 0.0f;
    c->frontTread[0] = 0;
    c->fbc = -1;
    c->frontMinStaticBrakeTorque = 10.0f;
    c->frontMaxStaticBrakeTorque = 1500.0f;
    c->frontMaxDynamicBrakeTorque = 1200.0f;
    c->rearSuspStiffness = 1500.0f;
    c->rearSuspDamping = 1200.0f;
    c->rearSliderStiffness = 1500.0f;
    c->rearSliderDamping = 1200.0f;
    c->rearSpinSlideClamp = -1.0f;
    c->rearWheelsInertia = 1000.0f;
    c->rearInternalDamping = 0.0f;
    c->rearTread[0] = 0;
    c->ffc = -1;
    c->rearMinStaticBrakeTorque = 10.0f;
    c->rearMaxStaticBrakeTorque = 1500.0f;
    c->rearMaxDynamicBrakeTorque = 1200.0f;
    Zero(c->driverSeat);
    strcpy(c->treadTexture, "");
    c->treadWidth = 0.3f;
    c->shadowRadius = 1.3f;
    c->jujuMoveCost = 2.0f;
    c->jujuFireCost = 1000.0f;
    c->jujuFireMultiplier = 1.25f;
}
