#include "port/types.h"
#include "math/vec.h"
struct Settings;
extern "C" {
extern GP(Settings) gConsole;                // settings file reader
char* strcpy(char*, const char*);   // strcpy
char* strcat(char*, const char*);   // strcat
int fn_801C1D78(Settings*, const char* sec);
int fn_801C211C(Settings*, const char* sec, const char* parent);
int VarToggle__Create(Settings*, const char* sec, const char* key, S32* out, int, int);                    // out a4=1
int CConsole_BindFloat(float, Settings*, const char* sec, const char* key, F32* out, int, int, int, int);   // out a4=1
int fn_801C3164(Settings*, const char* sec, const char* key, Vec3f* out, int, int, int, int);        // out a4=3
int fn_801C307C(Settings*, const char* sec, const char* key, char* out, int, int, int, int);         // out a4=5
int CConsole_ExecVarFile(Settings*, const char* sec);
}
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
struct SecName { char c[9]; };
struct ParentName { char c[128]; };
// Reads the catapult's tuning values from the settings file section "<prefix>catapult" into c: first the section name
// is built, the section is opened, then every value is read in field order.
extern "C" void fn_800E88D0(Config* c, const char* prefix)
{
    static const SecName catapult = { "catapult" };
    PORT_TEMP(SecName, secName)(catapult);   // both buffers go to game code by address: guest memory on the host
    PORT_TEMP0(ParentName, parentName);
    if (prefix && prefix[0]) {
        strcpy(parentName.c, prefix);
        strcat(parentName.c, secName.c);
    } else {
        strcpy(parentName.c, secName.c);
    }
    fn_801C1D78(gConsole, secName.c);
    fn_801C211C(gConsole, secName.c, parentName.c);
    VarToggle__Create(gConsole, secName.c, "Set", &c->set, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "CollisionWidth", &c->collisionWidth, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "CollisionFrontLength", &c->collisionFrontLength, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "CollisionRearLength", &c->collisionRearLength, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "CollisionGroundClearance", &c->collisionGroundClearance, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "CollisionHeight", &c->collisionHeight, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MaxExtension", &c->maxExtension, 0, 0, -1, 0);
    fn_801C307C(gConsole, secName.c, "BodySurface", c->bodySurface, 20, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "UndercarriageCOS", &c->undercarriageCOS, 0, 0, -1, 0);
    fn_801C3164(gConsole, secName.c, "CG", &c->cg, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "Mass", &c->mass, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MomentOfInertiaXX", &c->momentOfInertiaXX, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MomentOfInertiaYY", &c->momentOfInertiaYY, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MomentOfInertiaZZ", &c->momentOfInertiaZZ, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MaxSteerAngle", &c->maxSteerAngle, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MaxEngineTorque", &c->maxEngineTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MaxJujuEngineTorque", &c->maxJujuEngineTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "ReverseSpeedThreshold", &c->reverseSpeedThreshold, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "ReverseInputThreshold", &c->reverseInputThreshold, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "DragCoeff", &c->dragCoeff, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "AeroControlDelay", &c->aeroControlDelay, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "AeroRollStiffness", &c->aeroRollStiffness, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "AeroRollDamping", &c->aeroRollDamping, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "AeroYawDamping", &c->aeroYawDamping, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "AeroPitchDamping", &c->aeroPitchDamping, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MaxAeroYawTorque", &c->maxAeroYawTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "MaxAeroPitchTorque", &c->maxAeroPitchTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontSuspStiffness", &c->frontSuspStiffness, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontSuspDamping", &c->frontSuspDamping, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontSliderStiffness", &c->frontSliderStiffness, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontSliderDamping", &c->frontSliderDamping, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontSpinSlideClamp", &c->frontSpinSlideClamp, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "Front Wheels Inertia", &c->frontWheelsInertia, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontInternalDamping", &c->frontInternalDamping, 0, 0, -1, 0);
    fn_801C307C(gConsole, secName.c, "FrontTread", c->frontTread, 20, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontMinStaticBrakeTorque", &c->frontMinStaticBrakeTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontMaxStaticBrakeTorque", &c->frontMaxStaticBrakeTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "FrontMaxDynamicBrakeTorque", &c->frontMaxDynamicBrakeTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearSuspStiffness", &c->rearSuspStiffness, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearSuspDamping", &c->rearSuspDamping, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearSliderStiffness", &c->rearSliderStiffness, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearSliderDamping", &c->rearSliderDamping, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearSpinSlideClamp", &c->rearSpinSlideClamp, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "Rear Wheels Inertia", &c->rearWheelsInertia, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearInternalDamping", &c->rearInternalDamping, 0, 0, -1, 0);
    fn_801C307C(gConsole, secName.c, "RearTread", c->rearTread, 20, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearMinStaticBrakeTorque", &c->rearMinStaticBrakeTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearMaxStaticBrakeTorque", &c->rearMaxStaticBrakeTorque, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "RearMaxDynamicBrakeTorque", &c->rearMaxDynamicBrakeTorque, 0, 0, -1, 0);
    fn_801C3164(gConsole, secName.c, "DriverSeat", &c->driverSeat, 0, 0, -1, 0);
    fn_801C307C(gConsole, secName.c, "TreadTexture", c->treadTexture, 20, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "TreadWidth", &c->treadWidth, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "ShadowRadius", &c->shadowRadius, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "JujuMoveCost", &c->jujuMoveCost, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "JujuFireCost", &c->jujuFireCost, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, secName.c, "JujuFireMultiplier", &c->jujuFireMultiplier, 0, 0, -1, 0);
    CConsole_ExecVarFile(gConsole, secName.c);
}
