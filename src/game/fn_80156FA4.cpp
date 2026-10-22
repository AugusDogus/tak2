#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80364490[];              // "SquirrelUpdraftMaxPitch"
extern char lbl_803644A8[];              // "SquirrelUpdraftUpdraftScale"
extern char lbl_803644C4[];              // "SquirrelUpdraftPitchTimeConstant"
extern char lbl_803644E8[];              // "SquirrelUpdraftMaxTurnRate"
extern char lbl_80364504[];              // "SquirrelUpdraftVerticalTimeConstant"
extern char lbl_80364528[];              // "SquirrelUpdraftMinForwardThrust"
extern char lbl_80364548[];              // "SquirrelUpdraftHorizontalTimeConstant"
extern char lbl_80364570[];              // "SquirrelUpdraftTurnTimeConstant"
extern char lbl_80364590[];              // "SquirrelUpdraftInducedDragCoefficient"
extern char lbl_803645B8[];              // "SquirrelUpdraftParasiticDragCoefficient"
extern char lbl_803645E0[];              // "SquirrelUpdraftLiftCoefficient"
extern char lbl_80364600[];              // "SquirrelUpdraftNeutralPitch"
extern char lbl_8036461C[];              // "SquirrelUpdraftInverseMassKG"
extern char lbl_8036463C[];              // "SquirrelUpdraftMaxAOA"
extern char lbl_80364654[];              // "SquirrelUpdraftLiftCoefficientSlope"
extern char lbl_80364678[];              // "SquirrelUpdraftSRho"
extern char lbl_8036468C[];              // "SquirrelUpdraftGravity"
extern char lbl_803646A4[];              // "SquirrelUpdraftLiftMinimum"
extern char lbl_803646C0[];              // "SquirrelUpdraftOutsideOfEnvelopeFactor"
extern char lbl_803646E8[];              // "SquirrelUpdraftMaxDescent"
extern char lbl_80364704[];              // "SquirrelUpdraftfixAscent"
void fn_8011D1C4(char* tbl, char* slot, char* name, int flag, float a, float b, float c);
}
// Squirrel updraft (glide) state setup: three internal pointers and the state's 21 tuning variables (name, default, range) registered
// in the player's variable table (player + 0x22c); flag 1 marks the ones saved with the state.
extern "C" void fn_80156FA4(char* s)
{
    F(GP(char), s, 0xec) = s + 0x104;
    F(GP(char), s, 0x38) = s + 0x114;
    F(GP(char), s, 0x3c) = s + 0x124;
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x134, lbl_80364490, 0, 45.0f, 0.0f, 90.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x138, lbl_803644A8, 0, 0.1f, 0.0f, 1.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x13c, lbl_803644C4, 0, 0.05f, 0.0f, 1.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x140, lbl_803644E8, 0, 6.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x144, lbl_80364504, 0, 0.0f, 0.0f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x14c, lbl_80364528, 0, 5.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x150, lbl_80364548, 0, 0.0f, 0.0f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x154, lbl_80364570, 0, 0.0f, 0.0f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x15c, lbl_80364590, 1, 3.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x158, lbl_803645B8, 1, 0.5f, 0.0f, 1.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x160, lbl_803645E0, 1, 0.5f, 0.0f, 1.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x164, lbl_80364600, 1, 10.0f, -45.0f, 45.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x168, lbl_8036461C, 1, 1.0f, 0.1f, 100.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x16c, lbl_8036463C, 1, 15.0f, 10.0f, 20.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x170, lbl_80364654, 1, 0.1f, 0.05f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x174, lbl_80364678, 1, 1.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x178, lbl_8036468C, 1, 9.8f, 0.0f, 20.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x17c, lbl_803646A4, 1, 2.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x180, lbl_803646C0, 1, 10.0f, 0.0f, 20.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x184, lbl_803646E8, 1, -6.0f, 0.0f, -20.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x188, lbl_80364704, 1, 1.35f, 1.0f, 2.0f);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000
