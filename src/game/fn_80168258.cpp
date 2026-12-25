#include "port/types.h"
extern "C" {
void AvatarConfig__RegisterFloatSetting(char* tbl, char* slot, char* name, float def, float lo, float hi, int flag);
void AvatarConfig__RegisterIntSetting(char* tbl, char* slot, char* name, int def, int lo, int hi, int flag);
char* strcpy(char*, const char*);
int strlen(const char*);   // strlen
char* strcpy(char*, const char*);   // strcpy
}
#define Cat(s) strcpy(buf + n, s)
#define Reg1(off, a, b, c) AvatarConfig__RegisterFloatSetting(tbl, p + (off), buf, a, b, c, 0)
#define Reg2(off, a, b, c) AvatarConfig__RegisterIntSetting(tbl, p + (off), buf, a, b, c, 0)

// Registers the physics-tuning slots of p (+0..): each entry appends its parameter name to the table path (path
// buffer on the stack) and registers the slot with its default/limits.
extern "C" void fn_80168258(char* p, char* tbl, char* path) {
    char buf[100];
    strcpy(buf, path);
    int n = strlen(buf);
    Cat("GravityStrength");
    Reg1(0x0, 14.0f, 0.0f, 20.0f);
    Cat("HardSurface");
    Reg2(0x4, 1, 0, 1);
    Cat("CollisionLayer");
    Reg2(0x8, 0, 0, 32);
    Cat("InverseAvatarMass");
    Reg1(0xc, 2.0f, 1.0f, 10.0f);
    Cat("FlowForceScale");
    Reg1(0x10, 2.0f, 0.0f, 5.0f);
    Cat("AvatarHeight");
    Reg1(0x14, 1.0f, 0.0f, 2.0f);
    Cat("AvatarWaterLineHeight");
    Reg1(0x18, 0.4f, 0.001f, 2.0f);
    Cat("WaterDepth");
    Reg1(0x1c, 0.6f, 0.0f, 2.0f);
    Cat("AngularInertia");
    Reg1(0x20, 0.001f, 0.0f, 0.01f);
    Cat("AngularDampening");
    Reg1(0x24, 0.95f, 0.8f, 1.0f);
    Cat("ForwardTorqueScale");
    Reg1(0x28, 1.0f, 0.0f, 4.0f);
    Cat("UpTorqueScale");
    Reg1(0x2c, 1.0f, 0.0f, 4.0f);
    Cat("MaxJumpPressTime");
    Reg1(0x30, 0.33337f, 0.0f, 2.0f);
    Cat("MaxDuckPressTime");
    Reg1(0x34, 5.0f, 1.0f, 20.0f);
    Cat("MinTimeBetweenJumps");
    Reg1(0x38, 0.0f, 0.0f, 10.0f);
    Cat("MinTimeBetweenDucks");
    Reg1(0x3c, 0.75f, 0.0f, 2.0f);
    Cat("JumpHoldForceScale");
    Reg1(0x40, 0.0f, 0.0f, 50.0f);
    Cat("DuckForceScale");
    Reg1(0x44, 5.0f, 1.0f, 10.0f);
    Cat("MaxCrashDamageSpeed");
    Reg1(0x48, 0.0f, 10.0f, 50.0f);
    Cat("MinCrashForEffect");
    Reg1(0x4c, 0.1f, 0.0f, 1.0f);
    Cat("Min2CrashForEffect");
    Reg1(0x50, 0.2f, 0.0f, 1.0f);
    Cat("CrashDamage");
    Reg1(0x54, 0.2f, 0.0f, 0.5f);
    Cat("JumpReleaseForceScale");
    Reg1(0x58, 20.0f, 100.0f, 400.0f);
    Cat("ControlForceOutOfWater");
    Reg1(0x5c, 3.0f, 0.0f, 50.0f);
    Cat("ControlForceInWater");
    Reg1(0x60, 10.0f, 5.0f, 50.0f);
    Cat("TurningTorqueScale");
    Reg1(0x64, 1.0f, 0.0f, 5.0f);
    Cat("LandHardLimit");
    Reg1(0x68, 0.0f, 10.0f, 50.0f);
    Cat("AccelForceInWater");
    Reg1(0x6c, 0.0f, 0.0f, 20.0f);
    Cat("AccelForceOutOfWater");
    Reg1(0x70, 0.0f, 0.0f, 20.0f);
    Cat("BrakeForceInWater");
    Reg1(0x74, 0.0f, 0.0f, 20.0f);
    Cat("BrakeForceOutOfWater");
    Reg1(0x78, 0.0f, 0.0f, 20.0f);
    Cat("WoodCrashDamage");
    Reg1(0x7c, 0.2f, 0.0f, 0.5f);
    Cat("StoneCrashDamage");
    Reg1(0x80, 0.2f, 0.0f, 0.5f);
    Cat("SandCrashDamage");
    Reg1(0x84, 0.2f, 0.0f, 0.5f);
    Cat("DirtCrashDamage");
    Reg1(0x88, 0.2f, 0.0f, 0.5f);
    Cat("WetBeachCrashDamage");
    Reg1(0x8c, 0.2f, 0.0f, 0.5f);
    Cat("SlowCrashDamage");
    Reg1(0x90, 0.2f, 0.0f, 0.5f);
    Cat("ManaBurnRate");
    Reg1(0x98, 5.0f, 0.0f, 10.0f);
    Cat("JujuAccelStrength");
    Reg1(0x9c, 10.0f, 0.0f, 20.0f);
    Cat("MomentumMaintainWeight");
    Reg1(0x94, 0.2f, 0.0f, 1.0f);
    Cat("TurnLeanScale");
    Reg1(0xa0, 1.0f, -1.0f, 1.0f);
    Cat("MinTimeBetweenAttacks");
    Reg1(0xa4, 0.0f, 0.0f, 1.0f);
    Cat("RRWoodySpearDamage");
    Reg1(0xa8, 0.05f, 0.0f, 0.5f);
}
