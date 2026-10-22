#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_80365484[], lbl_80365488[], lbl_8036548C[], lbl_80365490[], lbl_80365494[], lbl_80365498[], lbl_8036549C[], lbl_803654A0[], lbl_803654A4[], lbl_803654A8[], lbl_803654AC[], lbl_803654B0[], lbl_803654B4[], lbl_803654B8[], lbl_803654BC[], lbl_803654C0[], lbl_803654C4[], lbl_803654C8[], lbl_803654CC[], lbl_803654D0[], lbl_803654D4[], lbl_803654D8[], lbl_803654DC[], lbl_803654E0[], lbl_803654E4[];
void fn_8011D1C4(char* tbl, char* slot, char* name, int flag, float a, float b, float c);
void fn_8011D220(char* tbl, char* slot, char* name, int a, int b, int c, int flag);   // flag r9 = 0 (PORT proto_asm 2026-10-06)
char* strcpy(char*, const char*);
int fn_80190E70(const char*);   // strlen
char* fn_80190DEC(char*, const char*);   // strcpy
}
#define Cat(s) strcpy(buf + n, s)
#define Reg1(off, flag, a, b, c) fn_8011D1C4(tbl, p + (off), buf, flag, a, b, c)
#define Reg2(off, a, b, c) fn_8011D220(tbl, p + (off), buf, a, b, c, 0)

// Registers the physics-tuning slots of p (+0..): each entry appends its parameter name to the table path (path
// buffer on the stack) and registers the slot with its default/limits.
extern "C" void fn_80168258(char* p, char* tbl, char* path) {
    char buf[0x60];
    fn_80190DEC(buf, path);
    int n = fn_80190E70(buf);
    Cat("GravityStrength");
    Reg1(0, 0, lbl_80365484[0], lbl_80365488[0], lbl_8036548C[0]);
    Cat("HardSurface");
    Reg2(4, 1, 0, 1);
    Cat("CollisionLayer");
    Reg2(8, 0, 0, 32);
    Cat("InverseAvatarMass");
    Reg1(12, 0, lbl_80365490[0], lbl_80365494[0], lbl_80365498[0]);
    Cat("FlowForceScale");
    Reg1(16, 0, lbl_80365490[0], lbl_80365488[0], lbl_8036549C[0]);
    Cat("AvatarHeight");
    Reg1(20, 0, lbl_80365494[0], lbl_80365488[0], lbl_80365490[0]);
    Cat("AvatarWaterLineHeight");
    Reg1(24, 0, lbl_803654A0[0], lbl_803654A4[0], lbl_80365490[0]);
    Cat("WaterDepth");
    Reg1(28, 0, lbl_803654A8[0], lbl_80365488[0], lbl_80365490[0]);
    Cat("AngularInertia");
    Reg1(32, 0, lbl_803654A4[0], lbl_80365488[0], lbl_803654AC[0]);
    Cat("AngularDampening");
    Reg1(36, 0, lbl_803654B0[0], lbl_803654B4[0], lbl_80365494[0]);
    Cat("ForwardTorqueScale");
    Reg1(40, 0, lbl_80365494[0], lbl_80365488[0], lbl_803654B8[0]);
    Cat("UpTorqueScale");
    Reg1(44, 0, lbl_80365494[0], lbl_80365488[0], lbl_803654B8[0]);
    Cat("MaxJumpPressTime");
    Reg1(48, 0, lbl_803654BC[0], lbl_80365488[0], lbl_80365490[0]);
    Cat("MaxDuckPressTime");
    Reg1(52, 0, lbl_8036549C[0], lbl_80365494[0], lbl_8036548C[0]);
    Cat("MinTimeBetweenJumps");
    Reg1(56, 0, lbl_80365488[0], lbl_80365488[0], lbl_80365498[0]);
    Cat("MinTimeBetweenDucks");
    Reg1(60, 0, lbl_803654C0[0], lbl_80365488[0], lbl_80365490[0]);
    Cat("JumpHoldForceScale");
    Reg1(64, 0, lbl_80365488[0], lbl_80365488[0], lbl_803654C4[0]);
    Cat("DuckForceScale");
    Reg1(68, 0, lbl_8036549C[0], lbl_80365494[0], lbl_80365498[0]);
    Cat("MaxCrashDamageSpeed");
    Reg1(72, 0, lbl_80365488[0], lbl_80365498[0], lbl_803654C4[0]);
    Cat("MinCrashForEffect");
    Reg1(76, 0, lbl_803654C8[0], lbl_80365488[0], lbl_80365494[0]);
    Cat("Min2CrashForEffect");
    Reg1(80, 0, lbl_803654CC[0], lbl_80365488[0], lbl_80365494[0]);
    Cat("CrashDamage");
    Reg1(84, 0, lbl_803654CC[0], lbl_80365488[0], lbl_803654D0[0]);
    Cat("JumpReleaseForceScale");
    Reg1(88, 0, lbl_8036548C[0], lbl_803654D4[0], lbl_803654D8[0]);
    Cat("ControlForceOutOfWater");
    Reg1(92, 0, lbl_803654DC[0], lbl_80365488[0], lbl_803654C4[0]);
    Cat("ControlForceInWater");
    Reg1(96, 0, lbl_80365498[0], lbl_8036549C[0], lbl_803654C4[0]);
    Cat("TurningTorqueScale");
    Reg1(100, 0, lbl_80365494[0], lbl_80365488[0], lbl_8036549C[0]);
    Cat("LandHardLimit");
    Reg1(104, 0, lbl_80365488[0], lbl_80365498[0], lbl_803654C4[0]);
    Cat("AccelForceInWater");
    Reg1(108, 0, lbl_80365488[0], lbl_80365488[0], lbl_8036548C[0]);
    Cat("AccelForceOutOfWater");
    Reg1(112, 0, lbl_80365488[0], lbl_80365488[0], lbl_8036548C[0]);
    Cat("BrakeForceInWater");
    Reg1(116, 0, lbl_80365488[0], lbl_80365488[0], lbl_8036548C[0]);
    Cat("BrakeForceOutOfWater");
    Reg1(120, 0, lbl_80365488[0], lbl_80365488[0], lbl_8036548C[0]);
    Cat("WoodCrashDamage");
    Reg1(124, 0, lbl_803654CC[0], lbl_80365488[0], lbl_803654D0[0]);
    Cat("StoneCrashDamage");
    Reg1(128, 0, lbl_803654CC[0], lbl_80365488[0], lbl_803654D0[0]);
    Cat("SandCrashDamage");
    Reg1(132, 0, lbl_803654CC[0], lbl_80365488[0], lbl_803654D0[0]);
    Cat("DirtCrashDamage");
    Reg1(136, 0, lbl_803654CC[0], lbl_80365488[0], lbl_803654D0[0]);
    Cat("WetBeachCrashDamage");
    Reg1(140, 0, lbl_803654CC[0], lbl_80365488[0], lbl_803654D0[0]);
    Cat("SlowCrashDamage");
    Reg1(144, 0, lbl_803654CC[0], lbl_80365488[0], lbl_803654D0[0]);
    Cat("ManaBurnRate");
    Reg1(152, 0, lbl_8036549C[0], lbl_80365488[0], lbl_80365498[0]);
    Cat("JujuAccelStrength");
    Reg1(156, 0, lbl_80365498[0], lbl_80365488[0], lbl_8036548C[0]);
    Cat("MomentumMaintainWeight");
    Reg1(148, 0, lbl_803654CC[0], lbl_80365488[0], lbl_80365494[0]);
    Cat("TurnLeanScale");
    Reg1(160, 0, lbl_80365494[0], lbl_803654E0[0], lbl_80365494[0]);
    Cat("MinTimeBetweenAttacks");
    Reg1(164, 0, lbl_80365488[0], lbl_80365488[0], lbl_80365494[0]);
    Cat("RRWoodySpearDamage");
    Reg1(168, 0, lbl_803654E4[0], lbl_80365488[0], lbl_803654D0[0]);

}
