#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80360578[];              // "FanUpdraftMaxAscent"
extern char lbl_8036058C[];              // "FanUpdraftMaxDescent"
extern char lbl_803605A4[];              // "FanUpdraftNeutralPitch"
extern char lbl_803605BC[];              // "FanUpdraftBreakpointHorizPitch"
extern char lbl_803605DC[];              // "FanUpdraftBreakpointHorizSpeed"
extern char lbl_803605FC[];              // "FanUpdraftPeakHorizPitch"
extern char lbl_80360618[];              // "FanUpdraftPeakHorizSpeed"
extern char lbl_80360634[];              // "FanUpdraftMaxPitchRate"
extern char lbl_8036064C[];              // "FanUpdraftPitchTimeConstant"
extern char lbl_80360668[];              // "FanUpdraftMaxTurnRate"
extern char lbl_80360680[];              // "FanUpdraftTimeConstant"
extern char lbl_80360698[];              // "FanUpdraftForwardThrust"
extern char lbl_803606B0[];              // "FanUpdraftHorizontalTimeConstant"
extern char lbl_803606D4[];              // "FanUpdraftTurnTimeConstant"
extern char lbl_803606F0[];              // "FanUpdraftBottomSpeed"
extern char lbl_80360708[];              // "FanUpdraftCushionHeight"
void fn_8011D1C4(char* tbl, char* slot, char* name, int flag, float a, float b, float c);
}
// Fan updraft flight state setup (its curves are validated by fn_8017B8B4): internal pointers / cleared links and its 16
// tuning variables (name, default, range) registered in the player's variable table (player + 0x22c).
extern "C" void fn_8017B578(char* s)
{
    F(GP(char), s, 0x8) = s + 0x124;
    F(S32, s, 0x1c) = 0;
    F(GP(char), s, 0xec) = s + 0xf4;
    F(GP(char), s, 0x14) = s + 0x124;
    F(S32, s, 0xc) = 0;
    F(S32, s, 0x18) = 0;
    F(S32, s, 0x10) = 0;
    F(GP(char), s, 0x3c) = s + 0x114;
    F(GP(char), s, 0x38) = s + 0x104;
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x158, lbl_80360578, 1, 5.0f, 0.0f, 20.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x15c, lbl_8036058C, 1, -6.0f, -20.0f, 0.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x160, lbl_803605A4, 1, 0.7850000262260437f, 0.0f, 1.5700000524520874f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x164, lbl_803605BC, 1, 0.3930000066757202f, 0.0f, 1.5700000524520874f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x168, lbl_803605DC, 1, 0.5f, 0.0f, 20.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x16c, lbl_803605FC, 1, 0.7850000262260437f, 0.0f, 1.5700000524520874f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x170, lbl_80360618, 1, 5.0f, 0.0f, 20.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x134, lbl_80360634, 0, 6.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x138, lbl_8036064C, 0, 0.05000000074505806f, 0.0f, 1.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x13c, lbl_80360668, 0, 6.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x140, lbl_80360680, 0, 0.20000000298023224f, 0.0f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x144, lbl_80360698, 0, 20.0f, 0.0f, 100.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x148, lbl_803606B0, 0, 1.0f, 0.0f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x14c, lbl_803606D4, 0, 0.0f, 0.0f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x150, lbl_803606F0, 1, 0.5f, 0.0f, 5.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x154, lbl_80360708, 1, 0.75f, 0.10000000149011612f, 5.0f);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000
